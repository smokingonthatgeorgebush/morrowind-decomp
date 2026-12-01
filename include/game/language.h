// The game's language, read from Morrowind.ini.
#ifndef GAME_LANGUAGE_H
#define GAME_LANGUAGE_H

enum Language {
    LANGUAGE_ENGLISH = 0,
    LANGUAGE_FRENCH = 1,
    LANGUAGE_GERMAN = 2,
    LANGUAGE_RUSSIAN = 3
};

extern int g_iLanguage;          // 0x007c8420 (a Language)

// Sets g_iLanguage from [General] Language= in Morrowind.ini (French, German
// or Russian; anything else leaves it) and returns it. A this-call in the
// original that never touches its object (MWSE).
int LoadLanguageFromINI();       // 0x00467850

#endif // GAME_LANGUAGE_H
