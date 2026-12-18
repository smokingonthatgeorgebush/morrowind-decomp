// Opening the enchantment menu, clicking the map's active door and the key
// handling of the options menu, and the player's miscellaneous skills. Function
// names are working names.
#include <string.h>
#include <game/class.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern int g_iUnknown7D3620;                    // 0x007d3620
extern int g_iUnknown7D35CC;                    // 0x007d35cc
extern int g_iUnknown7D3664;                    // 0x007d3664
extern int g_iUnknown7D35F4;                    // 0x007d35f4
extern Enchantment* g_pUnknown7D363C;           // 0x007d363c: the enchantment being made
void __cdecl FUN_005c19b0(Element* pMenu);      // 0x005c19b0
bool UI_ScrollStepEvent(Element*, int, int, int);// 0x00649bb0
void __cdecl FUN_005c2a30();                    // 0x005c2a30
bool UI_IsNotEnchantmentOrIsInventory(Element*, int, int, int, Element*);// 0x005c6240
bool __cdecl UI_EnchantmentFocusSpellName();   // 0x005c72a0

void UI_InitEnchantmentMenu(Element* pMenu) {   // 0x005c18d0
    g_iUnknown7D3620 = 0;
    g_iUnknown7D35CC = 0;
    g_iUnknown7D3664 = 0;
    g_iUnknown7D35F4 = 0;
    g_pUnknown7D363C = new Enchantment;
    FUN_005c19b0(pMenu);
    pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8044, (int)FUN_005c2a30, 0x20);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_IsNotEnchantmentOrIsInventory, 0x20);
    pMenu->SetProperty((Property)0xFFFF80AE, (int)UI_EnchantmentFocusSpellName, 0x20);
}

extern UI_ID g_idMenuMap_active_door;           // 0x007d46f4
extern UI_ID g_idMenuMap_note_marker;           // 0x007d469c
extern UI_ID g_idMenuMap_object;                // 0x007d45dc
extern UI_ID g_idMenuMap_cell;                  // 0x007d46d8
extern UI_ID g_idMenuMap_uncovered;             // 0x007d45c0
bool __cdecl FUN_005edec0(float fX, float fY, void* pCell, int iA, int iB);   // 0x005edec0

static inline bool IsDisabled(const Reference* pReference) {
    return (pReference->m_uiObjectFlags >> 11) & 1;
}

void UI_UncoverMapDoor(Element* pElement) {     // 0x005eddd0
    if (pElement && pElement->m_id == g_idMenuMap_active_door) {
        PropertyKey kMarker = *(PropertyKey*)&g_idMenuMap_note_marker;
        if ((unsigned short)pElement->GetProperty(kMarker, 0x10, 0, 0).m_iInteger != 0x80BD) {
            PropertyKey kObject = *(PropertyKey*)&g_idMenuMap_object;
            Reference* pDoor = (Reference*)pElement->GetProperty(kObject, 8, 0, 0).m_pPointer;
            NiPoint3 kPosition;
            kPosition.x = pDoor->m_kPosition.x;
            kPosition.y = pDoor->m_kPosition.y;
            PropertyKey kCell = *(PropertyKey*)&g_idMenuMap_cell;
            void* pCell = pElement->GetProperty(kCell, 8, 0, 0).m_pPointer;
            if (!pDoor->GetDeleted() && !IsDisabled(pDoor)) {
                if (FUN_005edec0(kPosition.x, kPosition.y, pCell, -1, -1)) {
                    pElement->SetFlag57F2(1);
                    PropertyValue kYes;
                    kYes.m_iInteger = 0xFFFF80BD;
                    pElement->SetProperty((Property)(unsigned short)g_idMenuMap_uncovered, kYes, 0x10);
                }
            }
        }
    }
}

extern UI_ID g_idMenuOptions;                   // 0x007d4f10
int __cdecl UI_GetMessageBoxButton();                     // 0x005f2160
void __cdecl FUN_005fe7b0(int iA, int iB, int iC, int iD, int iE);   // 0x005fe7b0
void __cdecl FUN_005fe0d0(int iA, int iB, int iC, int iD, int iE);   // 0x005fe0d0
void __cdecl UI_DetachOptionsBackground(Element* pMenu);      // 0x005fcb30
void __cdecl UI_OpenNameMenu();                    // 0x005f8490

bool UI_DispatchOptionsKey(int iA, int iB, int iC, int iD, int iE) {   // 0x005fe6a0
    Element* pMenu;
    int iState = UI_GetMessageBoxButton();
    if (iState == 0) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[3] = true;
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[4] = true;
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[1] = true;
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[2] = true;
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[0] = true;
        FUN_005fe7b0(iA, iB, iC, iD, iE);
        pMenu = UI_FindMenu(g_idMenuOptions);
        if (pMenu) {
            pMenu->RemoveProperty((short)0xFFFF8047);
            UI_DetachOptionsBackground(pMenu);
            delete pMenu;
        }
        UI_OpenNameMenu();
        return true;
    }
    if (iState == 1) {
        FUN_005fe0d0(iA, iB, iC, iD, iE);
    }
    return true;
}

extern int g_aiMiscSkills[27];                  // 0x007d6a08

struct SkillPair {
    int m_iMinor;
    int m_iMajor;
};

void UI_CollectMiscSkills() {                   // 0x006265c0
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    Class* pClass = pPlayer->m_pNPCInstance->GetClass();
    SkillPair* pPairs = (SkillPair*)pClass->m_aiSkills;
    bool abMisc[27];
    memset(abMisc, 1, sizeof(abMisc));
    for (int i = 0; i < 5; i++) {
        abMisc[pPairs[i].m_iMinor] = false;
        abMisc[pPairs[i].m_iMajor] = false;
    }
    int iCount = 0;
    for (int iSkill = 0; iSkill < 27; iSkill++) {
        if (abMisc[iSkill]) g_aiMiscSkills[iCount++] = iSkill;
    }
}
