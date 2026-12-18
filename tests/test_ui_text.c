/* SPDX-License-Identifier: GPL-2.0-or-later */
/* The UI text (src/ui_text.c): the language switch, ui_language from an ini file, and the table,
 * whose Chinese printf formats must take their English key's conversions in order. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/ui_text.c"

static void set_language(const char *value) {
#ifdef _WIN32
    _putenv_s("DECEPTION_UI_LANGUAGE", value);
#else
    if (value[0]) setenv("DECEPTION_UI_LANGUAGE", value, 1); else unsetenv("DECEPTION_UI_LANGUAGE");
#endif
}

/* The conversions of a printf format, as one letter each ("%%" is none). */
static void conversions(const char *format, char *out, size_t size) {
    size_t n = 0;
    for (const char *p = format; *p; ++p) {
        if (*p != '%') continue;
        if (*++p == '%') continue;
        while (*p && !strchr("diouxXeEfgGcsp", *p)) ++p;
        assert(*p && n + 1 < size);
        out[n++] = *p;
    }
    out[n] = 0;
}

int main(void) {
    set_language("en");
    assert(!ui_chinese());
    assert(!strcmp(ui_text("Exit Deception?"), "Exit Deception?"));
    set_language("zh-CN");
    assert(ui_chinese());
    assert(!strcmp(ui_text("Exit Deception?"), "退出影牢？"));
    assert(!strcmp(ui_text("No entry for this"), "No entry for this"));

    /* Each translation keeps its key's conversions; it may drop trailing ones (a plural "s"). */
    for (size_t i = 0; i < sizeof(chinese) / sizeof(chinese[0]); ++i) {
        char english[16], translated[16];
        conversions(chinese[i][0], english, sizeof english);
        conversions(chinese[i][1], translated, sizeof translated);
        if (strncmp(english, translated, strlen(translated)) || (strlen(translated) < strlen(english) &&
                                                                  strspn(english + strlen(translated), "s") !=
                                                                      strlen(english + strlen(translated)))) {
            fprintf(stderr, "conversions differ: \"%s\"\n", chinese[i][0]);
            return 1;
        }
        for (size_t j = 0; j < i; ++j) assert(strcmp(chinese[i][0], chinese[j][0]));
    }

    /* ui_language: the first file that sets it wins; "auto" and empty values set nothing. */
    set_language("");
    FILE *f = fopen("ui-text-test.ini", "wb");
    assert(f);
    fputs("\xEF\xBB\xBF# a mod\nname=x\nui_language = auto\n", f);
    fclose(f);
    ui_language_from_ini("ui-text-test.ini");
    assert(!getenv("DECEPTION_UI_LANGUAGE") || !getenv("DECEPTION_UI_LANGUAGE")[0]);
    f = fopen("ui-text-test.ini", "wb");
    fputs("ui_language=zh-CN\r\n", f);
    fclose(f);
    ui_language_from_ini("ui-text-test.ini");
    assert(ui_chinese());
    f = fopen("ui-text-test.ini", "wb");
    fputs("ui_language=en\n", f);
    fclose(f);
    ui_language_from_ini("ui-text-test.ini");
    assert(ui_chinese());
    remove("ui-text-test.ini");
    puts("ui-text-test: ok");
    return 0;
}
