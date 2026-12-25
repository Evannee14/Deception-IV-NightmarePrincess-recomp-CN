// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
// The install itself, in the release folder the setup exe sits in (tools/package.py): prepares the game
// image from the player's dump with prepare/run.py, and writes paths.ini (the dump, its optional update,
// the save folder and an optional extra DLC folder, read by src/launcher.c). The dump is only ever read. Windows (main.cpp) and Linux (main_linux.cpp)
// share it.

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace setup {

// Why an install stopped; the text is meant for the user.
struct Error {
    std::wstring message;
};

struct Options {
    std::filesystem::path root; // the release folder: the game exe, prepare/, and what the setup adds
    std::filesystem::path game; // the dump folder or its eboot.bin
    std::filesystem::path update; // optional: the decrypted update (patch) laid over it; empty for none
    std::filesystem::path save; // saves and the launch log (run.py's --user)
    std::optional<std::filesystem::path> copy_saves_from; // the old save folder, whose saves go to `save`
    std::optional<bool> skip_intro; // settings.ini skip_intro to write; unset keeps what is there
    std::filesystem::path dlc; // optional: one more folder of DLC (e.g. shadPS4's addcont); empty for none
    // deception: optional, a mod folder (mod_name, e.g. the Chinese translation) laid over the game's
    // archives, which paths.ini names as it names the game; only ever read. Empty for none.
    std::filesystem::path mod;
    std::optional<std::wstring> ui_language; // settings.ini ui_language to write; unset keeps what is there
    // optional: told each step as it starts (0 to 1, and what it does); RecompLauncher's progress lines
    std::function<void(double, const std::wstring&)> progress;
};

// The folders a release folder's paths.ini names.
struct Paths {
    std::filesystem::path game, save;
    std::filesystem::path update; // empty when paths.ini names none
    std::filesystem::path dlc; // empty when paths.ini names none
    std::filesystem::path mod; // deception: empty when paths.ini names none
};

// Save data in a save folder (what the runtime keeps there apart from the log).
constexpr const wchar_t* kSaveFolders[] = {L"savedata"};

using Log = std::function<void(const std::wstring&)>;

#ifdef _WIN32
constexpr wchar_t kGameExe[] = L"deception.exe";
constexpr wchar_t kShortcutName[] = L"Deception.lnk";
#else
constexpr wchar_t kGameExe[] = L"deception";
// A desktop entry (freedesktop.org), in the application menu or on the Desktop.
constexpr wchar_t kShortcutName[] = L"deception.desktop";
#endif

// A path as text for the user and paths.ini, and text back as a path. Linux paths are UTF-8 bytes,
// which these convert without depending on the locale.
std::wstring text(const std::filesystem::path& p);
std::filesystem::path path_of(const std::wstring& s);
// UTF-8 to and from the wide text this setup uses.
std::wstring widen(std::string_view s);
std::string narrow(std::wstring_view s);
// `english` in the UI language (src/ui_text.h): English, or Simplified Chinese.
std::wstring tr(const wchar_t* english);
// deception: the UI language for this release folder, unless DECEPTION_UI_LANGUAGE is set: the
// ui_language of `root`'s settings.ini, else of an enabled mod's mod.ini (mods/*/mod.ini), as the
// launcher reads them (src/launcher.c).
void pick_ui_language(const std::filesystem::path& root);
// Sets the UI language now (DECEPTION_UI_LANGUAGE) and in the settings.ini files that exist, `root`'s
// and the save folder's, as Install writes skip_intro: en or zh-CN.
void set_ui_language(const std::filesystem::path& root, const std::filesystem::path& save, const std::wstring& value);
// A mod folder's name (its mod.ini's name=, else the folder's name): a mod.ini and an archive folder
// (archive00, archive001...: src/runtime_mods.c). Empty when `folder` is no mod.
std::wstring mod_name(const std::filesystem::path& folder);
// The name of the first enabled mod in `root`'s mods folder, which the launcher loads by itself (a
// release can ship one there); empty when there is none.
std::wstring bundled_mod_name(const std::filesystem::path& root);

// The folder this exe is in.
std::filesystem::path exe_folder();
// The dump folder for a path to it or to its eboot.bin (absolute, normalized).
std::filesystem::path game_folder(const std::filesystem::path& path);
// The files a Deception dump needs that `game` (a path game_folder() accepts) lacks; empty for a dump.
std::vector<std::wstring> missing_game_files(const std::filesystem::path& game);
// The files an update needs that `update` lacks; empty for an update.
std::vector<std::wstring> missing_update_files(const std::filesystem::path& update);
// shadPS4's place for a game's update: the folder next to it named <game>-patch; empty when there is none.
std::filesystem::path update_beside(const std::filesystem::path& game);
// What `root`/paths.ini names, if it names both folders.
std::optional<Paths> read_paths(const std::filesystem::path& root);
// read_paths(root), else those of another set-up release nearby (existing_install): the folders to
// start from in a release just unpacked.
std::optional<Paths> remembered_paths(const std::filesystem::path& root);
// Another release folder near `root` with a paths.ini naming a game and a save folder, and the game
// exe: the folder above root, the other folders in it, and theirs one level down (a second release,
// such as a translated one, unpacked next to the first). The most recently set up one; empty for none.
std::filesystem::path existing_install(const std::filesystem::path& root);
// save/ in the release folder: a release is never zipped with one, so unpacking a newer release over
// the folder keeps the saves.
std::filesystem::path default_save();
// True when `root` is set up for its release: paths.ini names both folders and game/ was prepared
// for this release.txt (what src/launcher.c checks before it starts the game).
bool ready(const std::filesystem::path& root);
// True when `save` holds game saves (a savedata folder with something in it).
bool has_saves(const std::filesystem::path& save);
// settings.ini skip_intro as the game reads it: from the save folder's file when there is one,
// else the release folder's; false when unset.
bool skip_intro(const std::filesystem::path& root, const std::filesystem::path& save);
bool same_path(const std::filesystem::path& a, const std::filesystem::path& b);

// "progress 0.40 <what>": a step as RecompLauncher's setup screen reads it (--progress).
std::wstring progress_line(double done, const std::wstring& what);

// Sets up opt.root, reporting each step through `log`. Throws Error. Returns the game exe's path.
std::filesystem::path install(const Options& opt, const Log& log);

// Writes a shortcut at `lnk` that starts `target` in its own folder. Throws Error.
void create_shortcut(const std::filesystem::path& target, const std::filesystem::path& lnk);
// The user's Desktop folder. Throws Error.
std::filesystem::path desktop_folder();
#ifndef _WIN32
// Where desktop entries go to show up in the application menu (and Steam's "Add a Non-Steam Game").
std::filesystem::path applications_folder();
#endif

} // namespace setup
