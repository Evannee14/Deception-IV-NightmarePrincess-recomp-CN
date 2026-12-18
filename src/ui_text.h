/* The player-facing text of the launcher, the overlay pages, the save dialog and the setup in the UI
 * language (src/ui_text.c): English, or Simplified Chinese. Log lines stay English. */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif

/* 1 when the UI is in Simplified Chinese: DECEPTION_UI_LANGUAGE (zh..., anything else is not),
 * which the launcher sets from settings.ini's or a mod's ui_language; without it, the system's
 * display language (Windows) or locale (LC_ALL, LC_MESSAGES, LANG). */
int ui_chinese(void);

/* `english` in the UI language: its translation when there is one, else `english` itself.
 * Translations of printf formats keep the conversions in order (they may drop trailing ones). */
const char *ui_text(const char *english) __attribute__((format_arg(1)));

/* The ui_language key of an ini file (settings.ini, a mod's mod.ini) into DECEPTION_UI_LANGUAGE,
 * unless that is set already: the player's own variable, or a file read earlier, wins. */
void ui_language_from_ini(const char *path);

#ifdef __cplusplus
}
#endif
