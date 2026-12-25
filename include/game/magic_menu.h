// The magic menu's lists, for the code that steps through them.
#ifndef GAME_MAGIC_MENU_H
#define GAME_MAGIC_MENU_H

#include <game/iterated_list.h>
#include <game/ui.h>

// The menu's entries (Element*) in the order shown. Working names.
extern IteratedList g_kMagicMenuPowers;   // 0x007d4378
extern IteratedList g_kMagicMenuSpells;   // 0x007d4428
extern IteratedList g_kMagicMenuItems;    // 0x007d42a8

// Working names for these three. The entry of the readied spell or item, null
// for none. Entries of one stack look the same: bFirst picks the first of
// them, else the last.
Element* UI_FindReadiedMagicEntry(bool bFirst);   // 0x005e16a0
// The click handlers of the entries; they ready what was clicked.
bool __cdecl UI_MagicMenuSpellClick(Element* pSource, int iEvent, int iData0, int iData1, Element* pWidget);   // 0x005e1910
bool __cdecl UI_MagicMenuItemClick(Element* pSource, int iEvent, int iData0, int iData1, Element* pWidget);    // 0x005e2060

#endif // GAME_MAGIC_MENU_H
