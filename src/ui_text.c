/* The UI language and the Simplified Chinese text (src/ui_text.h). The English text is the key:
 * a string without an entry here shows in English. The setup (setup/) looks its wide strings up
 * here as UTF-8. */
#define _GNU_SOURCE
#include "ui_text.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

static const char *const chinese[][2] = {
    /* The launcher's messages (src/launcher.c). */
    {"Deception IV: The Nightmare Princess", "影牢 ～另一位公主～"},
    {"Cannot find the folder of deception.", "找不到 deception 所在的文件夹。"},
    {"The game is not set up yet.", "游戏尚未设置。"},
    {"This version of the game is not set up yet.", "此版本的游戏尚未设置。"},
    {"Run %s (in the game's folder) to set the game up.", "请运行 %s（位于游戏文件夹中）来设置游戏。"},
    {"The game folder is gone or has no eboot.bin:\n%s", "游戏文件夹不存在，或其中没有 eboot.bin：\n%s"},
    {"The update folder is gone or has no eboot.bin:\n%s", "更新文件夹不存在，或其中没有 eboot.bin：\n%s"},
    {"Cannot create the save folder:\n%s", "无法创建存档文件夹：\n%s"},
    {"The game closed unexpectedly (exit code 0x%08lx%s%s).\n\nIts log was kept as:\n%s\n\n"
     "Please attach that file when you report the problem.",
     "游戏意外关闭（退出代码 0x%08lx%s%s）。\n\n日志已保存为：\n%s\n\n报告问题时请附上该文件。"},
    {"\n\nOpen the log's folder now?", "\n\n现在打开日志所在的文件夹吗？"},
    /* The overlay (gpu/shim/deception_overlay.cpp). */
    {"Keyboard: type, Backspace to erase, Enter = OK, Esc = cancel", "键盘：直接输入，Backspace 删除，Enter 确定，Esc 取消"},
    {"Controller: Cross (A) = OK, Circle (B) = cancel", "手柄：叉键（A）确定，圆键（B）取消"},
    {"Up/Down or D-pad: choose   Enter or Cross (A): OK   Esc or Circle (B): cancel",
     "上下键或十字键：选择　　Enter 或叉键（A）：确定　　Esc 或圆键（B）：取消"},
    {"DISPLAY SETTINGS", "显示设置"},
    {"Window mode", "窗口模式"},
    {"Windowed", "窗口"},
    {"Borderless windowed", "无边框窗口"},
    {"Fullscreen", "全屏"},
    {"Windowed, a borderless window covering the screen, or exclusive fullscreen.", "窗口、覆盖整个屏幕的无边框窗口，或独占全屏。"},
    {" Fullscreen picks its size from the screen, now %d x %d, with black bars when the screen is not 16:9.",
     "全屏时尺寸取自屏幕，当前为 %d x %d；屏幕不是 16:9 时显示黑边。"},
    {"Windowed resolution", "窗口分辨率"},
    {"The window's size, among the 16:9 sizes that fit the screen.", "窗口大小，从适合屏幕的 16:9 尺寸中选择。"},
    {"Monitor", "显示器"},
    {"Primary display", "主显示器"},
    {"The display the game window is on.", "游戏窗口所在的显示器。"},
    {"VSync", "垂直同步"},
    {"On", "开"},
    {"Off", "关"},
    {"Off, tearing allowed", "关（允许画面撕裂）"},
    {"On waits for the monitor: no tearing, slightly more input delay. Off shows the newest frame at each refresh, "
     "still without tearing. Off, tearing allowed shows each frame at once: the least delay.",
     "开：等待显示器刷新，无画面撕裂，输入延迟略高。关：每次刷新时显示最新一帧，仍无撕裂。"
     "关（允许画面撕裂）：每帧立即显示，延迟最低。"},
    {"Sharpening", "锐化"},
    {"AMD FSR 1 RCAS sharpening of the picture at the window's size: crisper edges and detail, without halos. "
     "Costs well under a millisecond a frame. Applies at once; F9 switches it over the game.",
     "以窗口尺寸对画面进行 AMD FSR 1 RCAS 锐化：边缘与细节更清晰，且无光晕。每帧耗时远低于 1 毫秒。"
     "立即生效；游戏中按 F9 可切换。"},
    {"Choose", "选择"},
    {"Change", "更改"},
    {"Back", "返回"},
    {"Confirm", "确定"},
    {"Cancel", "取消"},
    {"Keyboard: arrow keys, Enter, Esc or F10", "键盘：方向键、Enter、Esc 或 F10"},
    {"Keyboard: arrow keys, Enter, Esc", "键盘：方向键、Enter、Esc"},
    {"Exit Deception?", "退出影牢？"},
    {"YES", "是"},
    {"NO", "否"},
    {"Loading shader cache...", "正在加载着色器缓存……"},
    {"Preparing graphics...", "正在准备图形……"},
    {"Loading shader cache %u%%", "正在加载着色器缓存 %u%%"},
    {"Shader cache ready (%u)", "着色器缓存已就绪（%u）"},
    {"Reading shader cache %u%% (%u/%u)", "正在读取着色器缓存 %u%%（%u/%u）"},
    {"Compiling shaders (%u left)", "正在编译着色器（剩余 %u 个）"},
    {"Compiled %u new shader%s", "已编译 %u 个新着色器"},
    {"Waited for %u build%s", "等待编译 %u 次"},
    {"Sharpening: On", "锐化：开"},
    {"Sharpening: Off", "锐化：关"},
    {"Trophy: ", "奖杯："},
    /* The save dialog (src/runtime_services.c). */
    {"Details unavailable", "详情不可用"},
    {"Date unavailable", "日期不可用"},
    {"New save", "新建存档"},
    {"Save game", "保存游戏"},
    {"Load game", "读取游戏"},
    {"Delete save", "删除存档"},
    {"Overwrite this save?", "覆盖此存档？"},
    {"Overwrite", "覆盖"},
    {"Preview unavailable", "预览不可用"},
    /* The setup window (setup/main.cpp). */
    {"Deception setup", "影牢 安装程序"},
    {"DECEPTION SETUP", "影牢 安装程序"},
    {"GAME FOLDER", "游戏文件夹"},
    {"UPDATE FOLDER (OPTIONAL)", "更新文件夹（可选）"},
    {"EXTRA DLC FOLDER (OPTIONAL)", "额外 DLC 文件夹（可选）"},
    {"SAVE FOLDER", "存档文件夹"},
    {"Required: your decrypted dump", "必填：已解密的游戏文件"},
    {"Folder not found", "找不到文件夹"},
    {"Not a Deception dump: no ", "不是影牢的游戏文件：缺少 "},
    {"Deception dump found", "已找到影牢游戏文件"},
    {"Optional: none chosen", "可选：未选择"},
    {"Not an update: no ", "不是更新文件：缺少 "},
    {"Update found", "已找到更新"},
    {"Folder found", "已找到文件夹"},
    {"Required", "必填"},
    {"Created when you install", "安装时创建"},
    {"Cannot start ", "无法启动 "},
    {"Copy your saves to the new save folder?\n\nFrom: ", "要将存档复制到新的存档文件夹吗？\n\n从："},
    {"\nTo: ", "\n到："},
    {"Installing...", "正在安装……"},
    {"Install failed. Check the folders and press Install again.", "安装失败。请检查文件夹后再按“安装”。"},
    {"Done. Press Play Game to start.", "完成。按“开始游戏”启动。"},
    {"Done!\n\nAdd a shortcut to the game on your desktop?", "完成！\n\n要在桌面上添加游戏的快捷方式吗？"},
    {"Done, with a desktop shortcut. Press Play Game to start.", "完成，已添加桌面快捷方式。按“开始游戏”启动。"},
    {"Browse...", "浏览……"},
    {"Skip the intro to the title menu", "跳过片头，直达标题菜单"},
    {"CHINESE TRANSLATION MOD (OPTIONAL)", "中文翻译补丁（可选）"},
    {"Turned off when you install", "安装时将停用已安装的补丁"},
    {"Not a mod: no mod.ini or archive folders", "不是补丁：缺少 mod.ini 或 archive 文件夹"},
    {"Installed: ", "已安装："},
    {"Mod found: ", "已找到补丁："},
    {"Select the translation mod folder (the one with mod.ini)", "选择翻译补丁文件夹（含 mod.ini 的文件夹）"},
    {"This folder isn't a mod (no mod.ini and archive folders):\n", "此文件夹不是补丁（缺少 mod.ini 和 archive 文件夹）：\n"},
    {"Play Game", "开始游戏"},
    {"Install", "安装"},
    {"Exit", "退出"},
    {"The game is set up. Press Play Game, or change the folders and press Install.",
     "游戏已设置完成。按“开始游戏”，或更改文件夹后按“安装”。"},
    {"Found your existing install in ", "已找到现有安装："},
    {": its folders are filled in. Press Install.", "，已填入其文件夹。请按“安装”。"},
    {"This version isn't set up yet. Press Install.", "此版本尚未设置。请按“安装”。"},
    {"Choose your game dump (and its update and a DLC folder if you have them), then press Install.",
     "请选择游戏文件（如有更新和 DLC 文件夹也一并选择），然后按“安装”。"},
    {"Select the game folder (the one with eboot.bin)", "选择游戏文件夹（含 eboot.bin 的文件夹）"},
    {"Select the game's update folder (the patch, with its own eboot.bin)", "选择游戏的更新文件夹（补丁，含自己的 eboot.bin）"},
    {"Select your DLC folder (e.g. shadPS4's addcont)", "选择 DLC 文件夹（例如 shadPS4 的 addcont）"},
    {"Select the save folder", "选择存档文件夹"},
    /* The setup's steps and errors (setup/setup.cpp). */
    {"Setup needs Python 3.10 or newer to prepare the game. Install it from python.org, then run setup again.",
     "安装程序需要 Python 3.10 或更高版本来准备游戏。请从 python.org 安装后重新运行安装程序。"},
    {"Checking your dump", "正在检查游戏文件"},
    {"Choose a save folder outside the game folder. Setup never writes into the game folder.",
     "请选择游戏文件夹以外的存档文件夹。安装程序从不写入游戏文件夹。"},
    {"Keep the game folder and this folder apart (neither inside the other).", "游戏文件夹与本文件夹须分开（互不包含）。"},
    {"The DLC folder does not exist:\n", "DLC 文件夹不存在：\n"},
    {"\n\nChoose another one, or leave it empty.", "\n\n请另选一个，或留空。"},
    {"This folder isn't a decrypted Deception dump:\n", "此文件夹不是已解密的影牢游戏文件：\n"},
    {"This folder isn't a decrypted update:\n", "此文件夹不是已解密的更新：\n"},
    {"\n\nMissing: ", "\n\n缺少："},
    {"Keep the update folder apart from this folder and the save folder.", "更新文件夹须与本文件夹及存档文件夹分开。"},
    {"\n\nThis folder is incomplete: unpack the whole release again.", "\n\n此文件夹不完整：请重新解压整个发布包。"},
    {"Preparing the game from your dump", "正在从游戏文件准备游戏"},
    {"Preparing the game failed (exit code ", "准备游戏失败（退出代码 "},
    {"). The log says why.", "）。原因见日志。"},
    {"Checking this PC's CPU", "正在检查本机 CPU"},
    {"This PC's CPU cannot run the game:\n", "本机 CPU 无法运行游戏：\n"},
    {"The game does not start (exit code ", "游戏无法启动（退出代码 "},
    {").", "）。"},
    {"Writing the settings and folders", "正在写入设置和文件夹"},
    {"Cannot create the save folder ", "无法创建存档文件夹 "},
    {"Ready to play", "可以开始游戏了"},
};

/* DECEPTION_UI_LANGUAGE, else the system's language (see ui_text.h), which is looked up once. */
int ui_chinese(void) {
    const char *ui=getenv("DECEPTION_UI_LANGUAGE");
    if (ui && *ui) return tolower((unsigned char)ui[0])=='z' && tolower((unsigned char)ui[1])=='h';
    static int system=-1;
    if (system<0) {
#ifdef _WIN32
        system=PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_CHINESE;
#else
        const char *names[]={"LC_ALL","LC_MESSAGES","LANG"}, *v=NULL;
        for (int i=0;i<3 && !(v && *v);++i) v=getenv(names[i]);
        system=v && !strncmp(v,"zh",2);
#endif
    }
    return system;
}

const char *ui_text(const char *english) {
    if (!english || !ui_chinese()) return english;
    for (size_t i=0;i<sizeof(chinese)/sizeof(chinese[0]);++i)
        if (!strcmp(chinese[i][0],english)) return chinese[i][1];
    return english;
}

void ui_language_from_ini(const char *path) {
    const char *set=getenv("DECEPTION_UI_LANGUAGE");
    if (set && *set) return;
    FILE *f=fopen(path,"rb");
    if (!f) return;
    char line[256];
    while (fgets(line,sizeof(line),f)) {
        char *key=line;
        if (!memcmp(key,"\xEF\xBB\xBF",3)) key+=3;
        while (*key==' ' || *key=='\t') ++key;
        if (strncmp(key,"ui_language",11)) continue;
        char *value=key+11;
        while (*value==' ' || *value=='\t') ++value;
        if (*value++!='=') continue;
        while (*value==' ' || *value=='\t') ++value;
        size_t n=strcspn(value," \t\r\n#;");
        value[n]=0;
        if (!n || !strcmp(value,"auto")) continue;
#ifdef _WIN32
        _putenv_s("DECEPTION_UI_LANGUAGE",value);
#else
        setenv("DECEPTION_UI_LANGUAGE",value,0);
#endif
        break;
    }
    fclose(f);
}
