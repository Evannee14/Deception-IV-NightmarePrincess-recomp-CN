/* Mods: loose files that replace entries of the game's archives, without touching the dump.
 * A mod is a folder (--mod <dir>, the launcher passes each folder of mods/ next to the exe):
 *     <mod>/archive00/LANG_JP/STRING/MES_SYSTEM_JPN.BIN      replaces that entry of FILE_PS4/archive00.lnk
 *     <mod>/archive001/...                                   FILE_PS4/ARCHIVE/archive001.lnk, and so on
 * Each file is an entry as the PS4 game reads it once unpacked; its path is the entry's name in the
 * archive's lfm_order*.bin, in any letter case. Later mods win over earlier ones for one entry.
 *
 * The archive the game opens becomes a view: the original file from the dump (or its update),
 * with the entry table pointing the replaced entries at their new data, which is packed (KOEI's
 * 16 KiB zlib chunks) and placed after the original end. The game sizes each entry's read from
 * load_img*.bin rather than from the archive's table, so that file's records of the replaced
 * entries are patched in the view as well. Nothing is written anywhere.
 *
 * Formats (PS4, little-endian):
 *   archive (K300): "K300" u32 0, u64 count, u64 file_size, u64 0x800; then count x {u64 offset,
 *     u64 unpacked_size, u64 packed_size, u64 packed(1)} at 0x20; entries at 0x800 boundaries.
 *   lfm_order (LFMO): u32 "LFMO", u32 1, u32 count, ..., u32 names_end at 0x14; records of
 *     {u32 index, u32 name_offset, u32 0} from 0x20, the first naming the archive's .cpp.
 *   load_img: u32 0x20, u32 0, u32 count, ...; count x {u16 id, u8 group, u8 kind,
 *     u32 unpacked_size, u32 flags} from 0x20: the archive's entries in entry order, among loose
 *     files and placeholders (size 0xffffffff). */
#define _GNU_SOURCE
#include "runtime.h"
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <zlib.h>
#ifdef _WIN32
typedef struct _stat64 HostStat; /* archives pass 2 GiB */
#define host_stat(path,s) _stat64(path,s)
#else
typedef struct stat HostStat;
#define host_stat(path,s) stat(path,s)
#endif

typedef struct { uint64_t offset; size_t size; unsigned char *data; } Patch;
struct ModView {
    char guest[128];
    uint64_t base_size, tail_offset, size;   /* original file, where the added data starts, view */
    unsigned char *tail; size_t tail_size;
    Patch patches[3]; int patch_count;
};
#define MAX_MODS 16
#define MAX_VIEWS 16
static char mods[MAX_MODS][512];
static int mod_count;
static ModView views[MAX_VIEWS];
static int view_count;

void runtime_mods_add(const char *dir) {
    if (mod_count<MAX_MODS && strlen(dir)<sizeof(mods[0])) snprintf(mods[mod_count++],sizeof(mods[0]),"%s",dir);
    else fprintf(stderr,"Mods: too many mods or path too long: %s\n",dir);
}

static unsigned char *read_file(const char *path,size_t *size) {
    FILE *f=fopen(path,"rb");
    if (!f) return NULL;
    unsigned char *data=NULL;
    if (!fseek(f,0,SEEK_END)) {
        long n=ftell(f);
        if (n>=0 && !fseek(f,0,SEEK_SET) && (data=malloc((size_t)n+1)) && fread(data,1,(size_t)n,f)!=(size_t)n) { free(data); data=NULL; }
        if (data) *size=(size_t)n;
    }
    fclose(f);
    return data;
}
static uint32_t u32(const unsigned char *p) { return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24; }
static uint64_t u64(const unsigned char *p) { return u32(p)|(uint64_t)u32(p+4)<<32; }
static void put32(unsigned char *p,uint32_t v) { for (int i=0;i<4;++i) p[i]=(unsigned char)(v>>(8*i)); }
static void put64(unsigned char *p,uint64_t v) { put32(p,(uint32_t)v); put32(p+4,(uint32_t)(v>>32)); }

/* Entry names of an lfm_order file, upper case without the /FILE_PS4 prefix ("/LANG_JP/..."). */
static char **entry_names(const char *guest,uint64_t count) {
    char host[1024]; size_t size=0;
    unsigned char *d=runtime_file_host_path(guest,host,sizeof(host)) ? NULL : read_file(host,&size);
    if (!d || size<0x20 || memcmp(d,"LFMO",4)) { free(d); return NULL; }
    char **names=calloc(count,sizeof(*names));
    const uint32_t end=u32(d+0x14);
    for (size_t o=0x20+12; names && o+12<=end && o+12<=size; o+=12) {
        uint32_t index=u32(d+o), at=u32(d+o+4);
        if (index>=count || names[index] || at>=size) continue;
        const char *name=(const char *)d+at;
        size_t n=strnlen(name,size-at);
        if (!strncmp(name,"/FILE_PS4",9)) { name+=9; n-=9; }
        if ((names[index]=malloc(n+1))) { for (size_t i=0;i<n;++i) names[index][i]=(char)toupper((unsigned char)name[i]); names[index][n]=0; }
    }
    free(d);
    return names;
}

/* KOEI's packing: 16 KiB pieces, each u32 (0x8000 | zlib size) and the zlib stream, 16-aligned. */
static unsigned char *pack(const unsigned char *data,size_t size,size_t *out_size) {
    size_t cap=size+size/8+64*(size/0x4000+1), n=0;
    unsigned char *out=malloc(cap);
    for (size_t at=0; out && at<size; at+=0x4000) {
        uLongf z=compressBound(0x4000);
        const size_t piece=size-at<0x4000 ? size-at : 0x4000;
        if (n+4+z+16>cap) { unsigned char *bigger=realloc(out,cap*=2); if (!bigger) { free(out); return NULL; } out=bigger; }
        if (compress2(out+n+4,&z,data+at,piece,6)!=Z_OK || z>=0x8000) { free(out); return NULL; }
        put32(out+n,0x8000u|(uint32_t)z);
        n+=4+z;
        while (n&15) out[n++]=0;
    }
    *out_size=n;
    return out;
}

/* Mod files under dir whose path (relative to root, upper case) names an entry: index -> path. */
static void scan(const char *root,const char *dir,char **names,uint64_t count,char **found) {
    DIR *d=opendir(dir);
    if (!d) return;
    struct dirent *e;
    while ((e=readdir(d))) {
        if (e->d_name[0]=='.') continue;
        char path[1024]; HostStat s;
        if ((size_t)snprintf(path,sizeof(path),"%s/%s",dir,e->d_name)>=sizeof(path) || host_stat(path,&s)) continue;
        if (S_ISDIR(s.st_mode)) { scan(root,path,names,count,found); continue; }
        char key[1024]; size_t n=0;
        for (const char *p=path+strlen(root); *p && n+1<sizeof(key); ++p) key[n++]=*p=='\\' ? '/' : (char)toupper((unsigned char)*p);
        key[n]=0;
        uint64_t i=0;
        while (i<count && (!names[i] || strcmp(names[i],key))) ++i;
        if (i==count) { printf("Mods: %s names no entry of the archive; ignored\n",path); continue; }
        free(found[i]);
        found[i]=strdup(path);
    }
    closedir(d);
}

/* The load_img record index of each archive entry (see the top), or NULL when they do not line up. */
static size_t *load_img_records(const unsigned char *d,size_t size,const unsigned char *table,uint64_t count) {
    if (size<0x20) return NULL;
    const size_t records=u32(d+8);
    if (0x20+records*12>size) return NULL;
    size_t *at=malloc(count*sizeof(*at)), r=0;
    for (uint64_t i=0; at && i<count; ++i) {
        const uint64_t unpacked=u64(table+i*32+8);
        while (r<records && u32(d+0x20+r*12+4)!=unpacked) ++r;
        if (r==records) { free(at); return NULL; }
        at[i]=r++;
    }
    return at;
}

static ModView *new_view(const char *guest) {
    if (view_count==MAX_VIEWS) return NULL;
    ModView *v=&views[view_count++];
    memset(v,0,sizeof(*v));
    snprintf(v->guest,sizeof(v->guest),"%s",guest);
    return v;
}

/* One archive (stem "archive00" or "archive001"...): the view of it and of its load_img. */
static void prepare_archive(const char *stem) {
    char lnk[128], lfm[128], img[128], host[1024];
    if (!strcmp(stem,"archive00")) {
        snprintf(lnk,sizeof(lnk),"/app0/FILE_PS4/archive00.lnk");
        snprintf(lfm,sizeof(lfm),"/app0/FILE_PS4/lfm_order.bin");
        snprintf(img,sizeof(img),"/app0/FILE_PS4/load_img.bin");
    } else {
        snprintf(lnk,sizeof(lnk),"/app0/FILE_PS4/ARCHIVE/%s.lnk",stem);
        snprintf(lfm,sizeof(lfm),"/app0/FILE_PS4/ARCHIVE/lfm_order_%s.bin",stem+7);
        snprintf(img,sizeof(img),"/app0/FILE_PS4/ARCHIVE/load_img%s.bin",stem+7);
    }
    FILE *f=runtime_file_host_path(lnk,host,sizeof(host)) ? NULL : fopen(host,"rb");
    unsigned char head[0x20];
    if (!f || fread(head,1,sizeof(head),f)!=sizeof(head) || memcmp(head,"K300",4)) {
        printf("Mods: %s is not a K300 archive; its mod files are ignored\n",lnk);
        if (f) fclose(f);
        return;
    }
    const uint64_t count=u64(head+8);
    unsigned char *table=malloc(count*32);
    HostStat s;
    if (!table || fread(table,1,count*32,f)!=count*32 || host_stat(host,&s)) { fclose(f); free(table); return; }
    fclose(f);
    char **names=entry_names(lfm,count), **found=calloc(count,sizeof(*found));
    if (!names || !found) { printf("Mods: cannot read the entry names of %s\n",lfm); goto done; }
    for (int m=0;m<mod_count;++m) {
        char root[1024];
        snprintf(root,sizeof(root),"%s/%s",mods[m],stem);
        scan(root,root,names,count,found);
    }
    size_t img_size=0;
    unsigned char *load_img=runtime_file_host_path(img,host,sizeof(host)) ? NULL : read_file(host,&img_size);
    size_t *records=load_img ? load_img_records(load_img,img_size,table,count) : NULL;
    if (!records) { printf("Mods: %s does not match %s; the mod files for it are ignored\n",img,lnk); free(load_img); goto done; }
    ModView *v=new_view(lnk), *iv=new_view(img);
    if (!v || !iv) { free(load_img); free(records); goto done; }
    v->base_size=(uint64_t)s.st_size;
    v->tail_offset=(v->base_size+0x7ff)&~(uint64_t)0x7ff;
    int replaced=0;
    for (uint64_t i=0;i<count;++i) {
        if (!found[i]) continue;
        size_t size=0, packed_size=0;
        unsigned char *data=read_file(found[i],&size), *packed=data ? pack(data,size,&packed_size) : NULL;
        free(data);
        unsigned char *tail=packed ? realloc(v->tail,((v->tail_size+0x7ff)&~(size_t)0x7ff)+packed_size) : NULL;
        if (!tail || size>UINT32_MAX) { printf("Mods: cannot use %s\n",found[i]); free(packed); continue; }
        v->tail=tail;
        const size_t at=(v->tail_size+0x7ff)&~(size_t)0x7ff;
        memset(v->tail+v->tail_size,0,at-v->tail_size);
        memcpy(v->tail+at,packed,packed_size);
        v->tail_size=at+packed_size;
        free(packed);
        put64(table+i*32,v->tail_offset+at); put64(table+i*32+8,size); put64(table+i*32+16,packed_size); put64(table+i*32+24,1);
        put32(load_img+0x20+records[i]*12+4,(uint32_t)size);
        ++replaced;
    }
    free(records);
    v->size=v->tail_offset+((v->tail_size+0x7ff)&~(size_t)0x7ff);
    unsigned char *size_field=malloc(8);
    if (size_field) { put64(size_field,v->size); v->patches[v->patch_count++]=(Patch){0x10,8,size_field}; }
    v->patches[v->patch_count++]=(Patch){0x20,count*32,table};
    table=NULL;
    iv->base_size=iv->tail_offset=iv->size=img_size;
    iv->patches[iv->patch_count++]=(Patch){0,img_size,load_img};
    printf("Mods: %s: %d entries replaced\n",lnk,replaced);
done:
    for (uint64_t i=0; i<count; ++i) { if (names) free(names[i]); if (found) free(found[i]); }
    free(names); free(found); free(table);
}

/* After the game folder, its update and the mounts are set: builds the views of every archive a
 * mod has a folder for. */
void runtime_mods_prepare(void) {
    char stems[32][16]; int stem_count=0;
    for (int m=0;m<mod_count;++m) {
        printf("Mods: %s\n",mods[m]);
        DIR *d=opendir(mods[m]);
        if (!d) { printf("Mods: cannot open %s\n",mods[m]); continue; }
        struct dirent *e;
        while ((e=readdir(d))) {
            const char *n=e->d_name; size_t len=strlen(n);
            if (strncasecmp(n,"archive",7) || !(len==9 || len==10)) continue;
            int digits=1;
            for (size_t i=7;i<len;++i) digits&=isdigit((unsigned char)n[i])!=0;
            if (!digits || (len==9 && strcmp(n+7,"00"))) continue;
            char stem[16];
            for (size_t i=0;i<=len;++i) stem[i]=(char)tolower((unsigned char)n[i]);
            int seen=0;
            for (int i=0;i<stem_count;++i) seen|=!strcmp(stems[i],stem);
            if (!seen && stem_count<32) snprintf(stems[stem_count++],16,"%s",stem);
        }
        closedir(d);
    }
    for (int i=0;i<stem_count;++i) prepare_archive(stems[i]);
}

const ModView *runtime_mods_view(const char *guest) {
    for (int i=0;i<view_count;++i) if (!strcmp(views[i].guest,guest)) return &views[i];
    return NULL;
}
uint64_t runtime_mods_size(const ModView *v) { return v->size; }

/* pread of the view: the original file below its end, zeros to the added data, the added data,
 * and the patched ranges over all of it. Copies go through a host buffer, as a guest buffer
 * may hold pages the GPU tracker protects (see finish_short_read in runtime_file.c). */
int64_t runtime_mods_pread(const ModView *v,int host,void *buffer,uint64_t size,int64_t offset) {
    if (offset<0) return -EINVAL;
    const uint64_t start=(uint64_t)offset;
    if (start>=v->size) return 0;
    if (size>v->size-start) size=v->size-start;
    unsigned char *out=buffer, *bounce=NULL;
    uint64_t done=0;
    while (done<size && start+done<v->base_size) {
        if (!bounce && !(bounce=malloc(1<<20))) return -ENOMEM;
        uint64_t want=size-done, left=v->base_size-start-done;
        if (want>left) want=left;
        if (want>(1u<<20)) want=1u<<20;
        ssize_t got=pread(host,bounce,(size_t)want,(off_t)(start+done));
        if (got<=0) { free(bounce); return done ? (int64_t)done : got<0 ? -errno : 0; }
        memcpy(out+done,bounce,(size_t)got);
        done+=(uint64_t)got;
    }
    free(bounce);
    for (; done<size; ) {
        const uint64_t at=start+done;
        if (at<v->tail_offset) { uint64_t n=v->tail_offset-at; if (n>size-done) n=size-done; memset(out+done,0,(size_t)n); done+=n; }
        else {
            const uint64_t rel=at-v->tail_offset;
            uint64_t n=size-done;
            if (rel<v->tail_size) { if (n>v->tail_size-rel) n=v->tail_size-rel; memcpy(out+done,v->tail+rel,(size_t)n); }
            else memset(out+done,0,(size_t)n);
            done+=n;
        }
    }
    for (int i=0;i<v->patch_count;++i) {
        const Patch *p=&v->patches[i];
        const uint64_t a=start>p->offset ? start : p->offset, b=start+size<p->offset+p->size ? start+size : p->offset+p->size;
        if (a<b) memcpy(out+(a-start),p->data+(a-p->offset),(size_t)(b-a));
    }
    return (int64_t)size;
}
