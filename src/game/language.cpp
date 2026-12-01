// The game's language, read from Morrowind.ini.
#include <string.h>
#include <game/language.h>
#include <game/string_buffer.h>
#include <game/ui.h>

int LoadLanguageFromINI() {
    char* pcLanguage = g_kThreadSafeStringBuffer.Get();
    if (GetPrivateProfileStringA("General", "Language", g_acEmptyText, pcLanguage, 0x200, ".\\Morrowind.ini")) {
        if (!_stricmp(pcLanguage, "French")) return g_iLanguage = LANGUAGE_FRENCH;
        if (!_stricmp(pcLanguage, "German")) return g_iLanguage = LANGUAGE_GERMAN;
        if (!_stricmp(pcLanguage, "Russian")) return g_iLanguage = LANGUAGE_RUSSIAN;
    }
    return g_iLanguage;
}
