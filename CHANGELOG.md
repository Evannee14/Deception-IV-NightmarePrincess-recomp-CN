# Changelog

Each release's section becomes the text of its GitHub release (`tools/release_notes.py`, run by
`.github/workflows/build.yml` when a `vN.N` tag such as `v0.1` is pushed). Add the section before
tagging: a tag without one does not publish. Keep each entry on one line: GitHub shows a line break
in release text as a break.

## v0.1-2

- 中文汉化改为单独下载的补丁：`Deception-IV-zh-CN-mod.zip`，在安装程序的“中文翻译补丁”一栏选择，或放进 `mods` 文件夹自动加载。程序包不再内含汉化。
- The Chinese translation is now a mod with a download of its own, `Deception-IV-zh-CN-mod.zip`: choose it in the setup's translation row, or put it in the `mods` folder, where it loads by itself. The program's zip no longer contains it.

## v0.1-1

- 简体中文版首次发布：内置斑鳩さつき的中文汉化（2026 年 12 月更新版），剧情、菜单、陷阱说明、DLC 文本、界面图片和标题画面均为中文。
- First release of the Simplified Chinese edition: 斑鳩さつき's Chinese translation (December 2026 update) is included, with the story, menus, trap descriptions, DLC text, menu pictures and title logo in Chinese.
- 安装程序、启动器提示和游戏内页面有中文界面。 · The setup, the launcher's messages and the in-game pages are in Chinese too.
- 仅支持 Windows。 · Windows only.

## v0.1

- First release: Deception IV: The Nightmare Princess (PS4, CUSA02859 v1.01) running natively on Windows and Linux.
