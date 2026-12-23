<p align="center">
  <img src="res/deception.png" alt="Deception IV">
</p>

<h1 align="center">影牢 ～另一位公主～ PC 移植版 · 简体中文版<br>Deception IV: The Nightmare Princess Recomp · Simplified Chinese</h1>

《影牢 ～另一位公主～》（PS4 版）重编译为原生 PC 程序的 **简体中文版**，游戏时无需模拟器。游戏文本、字体和界面图片来自 PS3 版的中文汉化，
移植到 PS4 版上运行；安装程序、启动器和游戏内页面也有中文界面。

*The **Simplified Chinese edition** of Deception IV: The Nightmare Princess (PS4), recompiled into a native PC
program, no emulator while you play. The game's text, fonts and menu pictures come from the Chinese fan translation
of the PS3 release, carried over to the PS4 version; the setup, the launcher and the in-game pages are in Chinese
too.*

本项目是 [realbra/Deception-IV-NightmarePrincess-recomp](https://github.com/realbra/Deception-IV-NightmarePrincess-recomp)
的分支。原项目的完整说明（功能、按键、构建方法、技术细节等）见 [README_UPSTREAM.md](README_UPSTREAM.md) 或原项目页面。

*A fork of [realbra/Deception-IV-NightmarePrincess-recomp](https://github.com/realbra/Deception-IV-NightmarePrincess-recomp).
For the full documentation (features, controls, building, how it works), see [README_UPSTREAM.md](README_UPSTREAM.md)
or the upstream page.*

> **发布版尚未提供。** 中文汉化的作者 [斑鳩さつき](https://space.bilibili.com/482522) 已同意授权，并即将推出更新版汉化；发布版将在适配更新版后提供。
>
> ***No release yet.** The translation's author, [斑鳩さつき](https://space.bilibili.com/482522), has given permission
> and is about to publish an updated translation; the release comes once this edition works with it.*
>
> **本程序不含游戏本体。** 需要你自己的游戏文件。
>
> ***No game data is included.** You need your own copy of the game.*

## 内容 · What's in it

- **中文游戏文本：** PS3 版汉化的剧情、菜单、陷阱说明、DLC 文本、字体和界面图片，转换为 PS4 版格式，作为补丁在运行时替换原文件，不修改任何游戏文件。<br>
  *The game in Chinese: the PS3 translation's story, menus, trap descriptions, DLC text, font and menu pictures,
  converted to the PS4 version's formats and laid over the game while it runs, without changing any game file.*
- **中文界面：** 安装程序、启动器提示和游戏内页面（显示设置、退出确认、存档界面等）为简体中文；安装程序中的“中文界面 / English UI”按钮可切换。<br>
  *A Chinese interface: the setup, the launcher's messages and the in-game pages (display settings, exit prompt, save
  screen and more), switched with the setup's "中文界面 / English UI" button.*
- **与原版共存：** 可与已安装的原版并存，安装程序自动填入原有的游戏、更新、DLC 和存档文件夹。<br>
  *Lives beside the original: next to a set-up original release, the setup fills in its game, update, DLC and save
  folders.*

## 需要准备 · What you need

- 美版 PS4 游戏 **CUSA02859** 的解密文件，以及 **1.01 更新**（DLC 可选）<br>
  *A decrypted dump of the US PS4 game **CUSA02859** and its **update 1.01** (DLC optional).*
- Windows 10/11 64 位，支持 AVX 的 CPU，支持 Vulkan 1.3 的显卡（请更新驱动）<br>
  *Windows 10/11 64-bit, a CPU with AVX, a GPU with Vulkan 1.3 and a current driver.*

## 安装 · Install

1. 从 [发布页](../../releases) 下载发布包（发布后提供），解压到任意文件夹，例如 `D:\Games\Deception-CN`。<br>
   *Download the release from the [releases page](../../releases) (once it is out) and unpack it
   anywhere.*
2. 运行 `deception-setup.exe`。<br>
   *Run `deception-setup.exe`.*
3. 选择 **游戏文件夹**、**更新文件夹**、**DLC 文件夹**（可选）和 **存档文件夹**。已装过原版的话，这些会自动填好。<br>
   *Choose the **game**, **update**, **DLC** (optional) and **save** folders. With an existing install nearby they
   are filled in.*
4. 在 **中文翻译补丁** 一栏选择发布包中的补丁文件夹（含 `mod.ini` 的文件夹）。留空则运行原版英文游戏。<br>
   *In the **Chinese translation mod** row, choose the release's mod folder (the one with `mod.ini`). Left empty,
   the original English game runs.*
5. 点“安装”，完成后点“开始游戏”。之后可直接运行 `deception.exe` 或桌面快捷方式。<br>
   *Press **Install**, then **Play Game**. Later, start `deception.exe` or the shortcut.*

游戏文件、更新、DLC 和翻译补丁都只会被读取，不会被修改。随时可以重新运行安装程序更换文件夹或补丁。

*The game, update, DLC and mod folders are only read, never changed. Run the setup again any time to change them.*

**便携：** 与程序文件夹放在同一上级文件夹中的游戏、补丁和存档文件夹，会以相对路径记录，整体移动或复制到其他位置（或其他电脑）后仍可直接运行。

***Portable:** folders kept beside the program's folder (in the same parent folder), such as the game, the mod and
the saves, are recorded as relative paths, so the whole set can be moved or copied elsewhere, even to another PC,
and still runs.*

## 切换语言 · Languages

- **界面语言：** 安装程序中的“中文界面 / English UI”按钮，或 `settings.ini` 中的 `ui_language=`（`auto`、`en`、`zh-CN`）。
  `auto` 时跟随翻译补丁或 Windows 显示语言。<br>
  *The interface: the setup's "中文界面 / English UI" button, or `ui_language=` in `settings.ini` (`auto`, `en`,
  `zh-CN`); `auto` follows the mod, else the Windows display language.*
- **游戏文本：** 由游戏内的“文字语言”选项决定。中文补丁替换的是 **日文**，所以请在游戏选项中把文字语言设为 **“日语”**（选“英语”则显示英文原文）。<br>
  *The game's text: set by the game's own text-language option. The Chinese translation replaces the **Japanese**
  text, so set the text language in the game's options to **"日语" (Japanese)**; "英语" (English) shows the original
  English.*

## 补丁格式 · Mod format

中文补丁以文件夹形式加载，其他翻译也可用同样的格式。补丁是一个文件夹，按游戏存档内的条目名存放替换文件：

*The Chinese translation loads as a folder, and other translations can use the same format. A mod is a folder
holding replacement files named after the game's archive entries:*

```
<补丁 mod>/
  mod.ini
  archive00/LANG_JP/STRING/MES_SYSTEM_JPN.BIN        替换 replaces FILE_PS4/archive00.lnk 中的该条目 · that entry
  archive001/...                                     FILE_PS4/ARCHIVE/archive001.lnk
  archive002/...                                     FILE_PS4/ARCHIVE/archive002.lnk
```

```ini
name=简体中文
; 游戏以该语言运行（0 = 日文栏位，中文翻译替换了它）· the game's language (0: the Japanese slot)
language=0
; 界面语言 · the interface's language
ui_language=zh-CN
enabled=1
```

文件为 PS4 版解包后的格式，路径即条目在 `lfm_order*.bin` 中的名称，不区分大小写。详见 [src/runtime_mods.c](src/runtime_mods.c)。

*Files are entries as the PS4 game reads them once unpacked; their paths are the entries' names in `lfm_order*.bin`,
in any letter case. See [src/runtime_mods.c](src/runtime_mods.c).*

## 按键 · Keys

| 按键 Key | 功能 Action |
|---|---|
| **F10**，或按住 **Select** / **Start** 2 秒 | 显示设置 · display settings |
| **F9** | 锐化开关 · sharpening on or off |
| **F4**，或 **Select**+**Start** | 退出确认 · asks whether to exit |
| **Alt+F4** | 直接关闭游戏 · closes the game at once |

键盘和手柄按键见 [README_UPSTREAM.md](README_UPSTREAM.md#controls)。

*Keyboard and gamepad controls: see [README_UPSTREAM.md](README_UPSTREAM.md#controls).*

## 已知问题 · Known issues

- 中文翻译替换的是游戏的日文，游戏选项中的文字语言仍显示为“日语”；选“日语”即为中文。字体为 PS3 版分辨率。<br>
  *The Chinese translation replaces the game's Japanese text, so the game's text-language option still says
  "日语" (Japanese): that choice is Chinese. The font is at the PS3 release's resolution.*
- 中文界面需要系统中文字体（Windows 自带微软雅黑；Linux 需安装 Noto Sans CJK 或文泉驿）。<br>
  *The Chinese interface uses the system's CJK font (Microsoft YaHei on Windows; Noto Sans CJK or WenQuanYi on Linux).*
- Linux 版安装程序暂为英文。<br>
  *The Linux setup is in English for now.*

遇到问题请 [提交 issue](../../issues)，并附上存档文件夹 `log` 中的 `deception.log`（崩溃时为 `crash-*.log`）。

*Please [open an issue](../../issues) with `deception.log` from your save folder's `log` folder (`crash-*.log`
after a crash).*

## 构建 · Building

见 [docs/building.md](docs/building.md)。本分支可在含空格的路径中构建；MSYS2 不在 `C:\msys64` 时，设置 `MSYS2_ROOT`。

*See [docs/building.md](docs/building.md). This fork builds in paths with spaces; set `MSYS2_ROOT` when MSYS2 is not
in `C:\msys64`.*

## 鸣谢 · Credits

- **原移植项目 · The original port**：[realbra/Deception-IV-NightmarePrincess-recomp](https://github.com/realbra/Deception-IV-NightmarePrincess-recomp)
  （完整名单见 [README_UPSTREAM.md](README_UPSTREAM.md#credits-and-license) · full credits there）。
- **中文汉化 · Chinese translation**（PS3 版 · PS3 release）：**[斑鳩さつき](https://space.bilibili.com/482522)**。
  经作者授权使用 · used with the translator's permission.
- [shadPS4](https://github.com/shadps4-emu/shadPS4)、[theatrhythm-fbl-pc](https://github.com/YAPhoa/theatrhythm-fbl-pc)。

## 许可与声明 · License and legal

代码采用 [GPL-2.0-or-later](LICENSE)。本项目为粉丝作品，供拥有正版游戏的玩家使用，与 KOEI TECMO 及索尼无关。仓库中不含任何游戏数据，请勿分享游戏文件。
《影牢》（Deception）是 KOEI TECMO GAMES 的作品。

*The code is under [GPL-2.0-or-later](LICENSE). A fan project for people who own the game, not affiliated with or
endorsed by KOEI TECMO or Sony. This repository contains no game data; do not share the game's files. Deception IV:
The Nightmare Princess is a game by KOEI TECMO GAMES.*
