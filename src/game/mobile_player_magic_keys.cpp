// TES3::MobilePlayer: the "next spell" and "previous spell" keys. They step
// through the magic menu's powers, spells and items as if clicking on them.
#include <game/magic_menu.h>
#include <game/mobile.h>
#include <game/ui.h>

enum MagicMenuList {
    MAGIC_MENU_NONE = 0,
    MAGIC_MENU_POWERS = 1,
    MAGIC_MENU_SPELLS = 2,
    MAGIC_MENU_ITEMS = 3
};

typedef IteratedList::Node Node;

// The original clicks the first power twice when the readied entry is in none
// of the lists: once where it is found, and once at the end.
void MobilePlayer::ReadyNextMagic() {   // 0x0056c4e0
    if (UI_FindMenu(g_idMenuMagic)) {
        Element* pReadied = UI_FindReadiedMagicEntry(false);
        Node* pNode;
        int iList = MAGIC_MENU_NONE;
        if (!pReadied) {
            if ((pNode = g_kMagicMenuPowers.GetFirst()) != 0) {
                UI_MagicMenuSpellClick((Element*)pNode->m_pData, 0, 0, 0, (Element*)pNode->m_pData);
            } else if ((pNode = g_kMagicMenuSpells.GetFirst()) != 0) {
                UI_MagicMenuSpellClick((Element*)pNode->m_pData, 0, 0, 0, (Element*)pNode->m_pData);
            } else if ((pNode = g_kMagicMenuItems.GetFirst()) != 0) {
                UI_MagicMenuItemClick((Element*)pNode->m_pData, 0, 0, 0, (Element*)pNode->m_pData);
            }
        } else {
            if (g_kMagicMenuPowers.FindData(pReadied)) {
                pNode = g_kMagicMenuPowers.FindData(pReadied)->m_pNext;
                if (!pNode) {
                    pNode = g_kMagicMenuSpells.GetFirst();
                    iList = MAGIC_MENU_SPELLS;
                    if (!pNode) {
                        pNode = g_kMagicMenuItems.GetFirst();
                        iList = MAGIC_MENU_ITEMS;
                    }
                } else {
                    iList = MAGIC_MENU_POWERS;
                }
            } else if (g_kMagicMenuSpells.FindData(pReadied)) {
                pNode = g_kMagicMenuSpells.FindData(pReadied)->m_pNext;
                if (!pNode) {
                    pNode = g_kMagicMenuItems.GetFirst();
                    iList = MAGIC_MENU_ITEMS;
                    if (!pNode) {
                        pNode = g_kMagicMenuPowers.GetFirst();
                        iList = MAGIC_MENU_POWERS;
                        if (!pNode) {
                            pNode = g_kMagicMenuSpells.GetFirst();
                            iList = MAGIC_MENU_SPELLS;
                            if (!pNode) {
                                pNode = g_kMagicMenuItems.GetFirst();
                                iList = MAGIC_MENU_ITEMS;
                            }
                        }
                    }
                } else {
                    iList = MAGIC_MENU_SPELLS;
                }
            } else if (g_kMagicMenuItems.FindData(pReadied)) {
                pNode = g_kMagicMenuItems.FindData(pReadied)->m_pNext;
                if (!pNode) {
                    pNode = g_kMagicMenuPowers.GetFirst();
                    iList = MAGIC_MENU_POWERS;
                    if (!pNode) {
                        pNode = g_kMagicMenuSpells.GetFirst();
                        iList = MAGIC_MENU_SPELLS;
                        if (!pNode) {
                            pNode = g_kMagicMenuItems.GetFirst();
                            iList = MAGIC_MENU_ITEMS;
                        }
                    }
                } else {
                    iList = MAGIC_MENU_ITEMS;
                }
            } else {
                pNode = g_kMagicMenuPowers.GetFirst();
                if (pNode) {
                    UI_MagicMenuSpellClick((Element*)pNode->m_pData, 0, 0, 0, (Element*)pNode->m_pData);
                } else {
                    pNode = g_kMagicMenuSpells.GetFirst();
                    iList = MAGIC_MENU_SPELLS;
                }
            }
            if (pNode) {
                Element* pEntry = (Element*)pNode->m_pData;
                if (iList == MAGIC_MENU_ITEMS) UI_MagicMenuItemClick(pEntry, 0, 0, 0, pEntry);
                else UI_MagicMenuSpellClick(pEntry, 0, 0, 0, pEntry);
            }
        }
    }
}

// Clicks a spell or power and remembers it as the menu's selected entry.
#define SELECT_SPELL(pMenu, pEntry) \
    UI_MagicMenuSpellClick(pEntry, 0, 0, 0, pEntry); \
    (pMenu)->SetProperty((Property)(unsigned short)g_idMagicSelectedProperty, (int)(pEntry), 8)
#define SELECT_ITEM(pMenu, pEntry) \
    UI_MagicMenuItemClick(pEntry, 0, 0, 0, pEntry); \
    (pMenu)->SetProperty((Property)(unsigned short)g_idMagicSelectedProperty, (int)(pEntry), 8)

// Unlike the "next" key it stops at the start: from the first spell, say, it
// tries the powers and the items, but not the spells again.
void MobilePlayer::ReadyPreviousMagic() {   // 0x0056c690
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        Element* pReadied = UI_FindReadiedMagicEntry(true);
        Node* pNode;
        int iList = MAGIC_MENU_NONE;
        if (!pReadied) {
            if ((pNode = g_kMagicMenuPowers.GetFirst()) != 0) {
                Element* pEntry = (Element*)pNode->m_pData;
                SELECT_SPELL(pMenu, pEntry);
            } else if ((pNode = g_kMagicMenuSpells.GetFirst()) != 0) {
                Element* pEntry = (Element*)pNode->m_pData;
                SELECT_SPELL(pMenu, pEntry);
            } else if ((pNode = g_kMagicMenuItems.GetFirst()) != 0) {
                Element* pEntry = (Element*)pNode->m_pData;
                SELECT_ITEM(pMenu, pEntry);
            }
        } else {
            Node* pLastSpell = 0;
            Node* p = g_kMagicMenuSpells.GetFirst();   // fetched again below
            Node* pLastPower = 0;
            Node* pLastItem = 0;
            for (p = g_kMagicMenuSpells.GetFirst(); p; p = p->m_pNext) pLastSpell = p;
            for (p = g_kMagicMenuPowers.GetFirst(); p; p = p->m_pNext) pLastPower = p;
            for (p = g_kMagicMenuItems.GetFirst(); p; p = p->m_pNext) pLastItem = p;
            if (g_kMagicMenuPowers.FindData(pReadied)) {
                pNode = g_kMagicMenuPowers.FindData(pReadied)->m_pPrev;
                if (!pNode) {
                    pNode = pLastItem;
                    iList = MAGIC_MENU_ITEMS;
                    if (!pNode) {
                        pNode = pLastSpell;
                        iList = MAGIC_MENU_SPELLS;
                    }
                } else {
                    iList = MAGIC_MENU_POWERS;
                }
            } else if (g_kMagicMenuSpells.FindData(pReadied)) {
                pNode = g_kMagicMenuSpells.FindData(pReadied)->m_pPrev;
                if (!pNode) {
                    pNode = pLastPower;
                    iList = MAGIC_MENU_POWERS;
                    if (!pNode) {
                        pNode = pLastItem;
                        iList = MAGIC_MENU_ITEMS;
                    }
                } else {
                    iList = MAGIC_MENU_SPELLS;
                }
            } else if (g_kMagicMenuItems.FindData(pReadied)) {
                pNode = g_kMagicMenuItems.FindData(pReadied)->m_pPrev;
                if (!pNode) {
                    pNode = pLastSpell;
                    iList = MAGIC_MENU_SPELLS;
                    if (!pNode) {
                        pNode = pLastPower;
                        iList = MAGIC_MENU_POWERS;
                    }
                } else {
                    iList = MAGIC_MENU_ITEMS;
                }
            } else {
                pNode = g_kMagicMenuPowers.GetFirst();
                if (pNode) {
                    Element* pEntry = (Element*)pNode->m_pData;
                    SELECT_SPELL(pMenu, pEntry);
                }
            }
            if (pNode) {
                Element* pEntry = (Element*)pNode->m_pData;
                if (iList == MAGIC_MENU_ITEMS) {
                    SELECT_ITEM(pMenu, pEntry);
                } else {
                    SELECT_SPELL(pMenu, pEntry);
                }
            }
        }
    }
}
