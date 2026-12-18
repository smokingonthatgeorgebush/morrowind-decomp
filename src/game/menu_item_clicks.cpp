// The enchanting menu's soul gem click, saving over a game and the window
// hiding pass. Function names are working names.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuEnchantment;                   // 0x007d36bc
extern UI_ID g_idMenuEnchantment_SoulGem;           // 0x007d35a6
extern UI_ID g_idMenuSave;                          // 0x007d5c20
extern UI_ID g_idMenuSave_savegame;                 // 0x007d5d94
extern UI_ID g_idMenuSave_file;                     // 0x007d5bd2
extern UI_ID g_idMenuStat;                          // 0x007d6b9c
extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuMagic;                         // 0x007d431e
extern UI_ID g_idMenuMap;                           // 0x007d45f2
extern bool g_bUnknown7D5DD4;                       // 0x007d5dd4
extern void (*g_pfnSelectFilter)();                 // 0x007d3ca0

struct SelectPlayer {
    char m_pad000[0x560];
    void* m_pInventory;                             // +0x560
};
struct SelectGame {
    SelectPlayer* GetPlayer();                      // 0x0040ff20
    const char* GetSettingText(int iID);            // 0x0040f930
};
extern SelectGame* g_pSelectGame;                   // 0x007c67dc

void SoulGemFilter();                               // 0x005c6b00: working name
void SoulGemPicked();                               // 0x005c6c40: working name
void __cdecl TES3_UI_showInventorySelectMenu(void* pInventory, void (*pfnPicked)(), const char* pcTitle);   // 0x005d35b0
void UI_UpdateEnchantmentMenu(int iA, int iB, int iC, int iD, int iE);   // 0x005c5bc0
void FUN_005c6050(int iA, int iB, int iC, int iD, int iE);   // 0x005c6050
void __cdecl UI_SetPartSelectState1(Element*, bool);   // 0x0064caa0
void __cdecl UI_SetPartSelectState4(Element*, bool);   // 0x0064cb20
void __cdecl TES3_ui_updateTextSelectColorForState(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x0064cb60
void __cdecl FUN_0064ce30(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x0064ce30
void UI_RequestClearHelpMenu();                     // 0x00595e20
void UI_OpenInputSaveMenu(Element* pEntry);         // 0x005c8c60

// NOT MATCHING YET (0x005c3160): 7 bytes; the original keeps the first argument in
// ebp, ours the second. Tried a local copy, pointer parameter and early return.
bool __cdecl UI_EnchantSoulGemClick(int iA, int iB, int iC, int iD, int iE) {   // 0x005c3160
    Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
    if (pMenu) {
        Element* pSlot = pMenu->Get58(g_idMenuEnchantment_SoulGem);
        if (pSlot) {
            PropertyKey kKey;
            kKey.m_id = g_idMenuEnchantment_SoulGem;
            if (pSlot->GetProperty(kKey, 8, 0, 0).m_pPointer) {
                UI_UpdateEnchantmentMenu(iA, iB, iC, iD, (int)pMenu->Get58(g_idMenuEnchantment_SoulGem));
            } else {
                g_pfnSelectFilter = SoulGemFilter;
                void* pInventory = g_pSelectGame->GetPlayer()->m_pInventory;
                TES3_UI_showInventorySelectMenu(pInventory, SoulGemPicked, g_pSelectGame->GetSettingText(0x324));
            }
        }
        FUN_005c6050(iA, iB, iC, iD, iE);
    }
    return true;
}

bool __cdecl UI_SaveOverClick(int iA, int iB, int iC, int iD, Element* pEntry) {   // 0x00611770
    Element* pMenu = UI_FindMenu(g_idMenuSave);
    if (pMenu) {
        PropertyKey kSave = *(PropertyKey*)&g_idMenuSave_savegame;
        Element* pSave = (Element*)pMenu->GetProperty(kSave, 8, 0, 0).m_pPointer;
        PropertyKey kFile;
        kFile.m_id = g_idMenuSave_file;
        if (!pSave->GetProperty(kFile, 8, 0, 0).m_pPointer) {
            Element* pList = UI_FindMenu(g_idMenuSave);
            if (pList) {
                pList->TimingUpdate();
                g_bUnknown7D5DD4 = true;
                UI_RequestClearHelpMenu();
                kSave = *(PropertyKey*)&g_idMenuSave_savegame;
                Element* pOld = (Element*)pList->GetProperty(kSave, 8, 0, 0).m_pPointer;
                if (pOld) {
                    UI_SetPartSelectState1(pOld, 0);
                    TES3_ui_updateTextSelectColorForState(pOld, 0xFFFF8032, 0, 0, pOld);
                }
                UI_SetPartSelectState4(pEntry, 0);
                FUN_0064ce30(pEntry, 0, 0, 0, pEntry);
                pList->SetProperty((Property)(unsigned short)g_idMenuSave_savegame, (int)pEntry, 8);
                UI_RequestClearHelpMenu();
                UI_OpenInputSaveMenu(pEntry);
                pList->PerformLayout(1);
            }
            return true;
        }
    }
    return false;
}

// Hides the four windows that are showing.
inline void UI_HideWindow(const UI_ID& idMenu) {
    if (g_pWorldController && g_pWorldController->m_pMenuController) {
        Element* pMenu = 0;
        for (Element** it = g_pUIMainRoot->m_vChildren.begin(); it != g_pUIMainRoot->m_vChildren.end(); ++it) {
            if ((*it)->m_id == idMenu) {
                pMenu = *it;
                break;
            }
        }
        if (pMenu && pMenu->m_bVisibleAtLastUpdate) pMenu->HideWithEvent(true);
    }
}

void UI_HideWindows() {   // 0x005964b0
    UI_HideWindow(g_idMenuStat);
    UI_HideWindow(g_idMenuInventory);
    UI_HideWindow(g_idMenuMagic);
    UI_HideWindow(g_idMenuMap);
}
