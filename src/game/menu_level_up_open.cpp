// Opening the level up menu: the class icons light up by how many attributes
// are still below the cap. Function names are working names.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuLevelUp;                       // 0x007d4010
extern UI_ID g_idMenuLevelUp_IconOne;               // 0x007d3fb4
extern UI_ID g_idMenuLevelUp_IconTwo;               // 0x007d3e3e
extern UI_ID g_idMenuLevelUp_IconThree;             // 0x007d3fd4
extern int g_iLevelUpPicked;                        // 0x007d4000: working name

struct LevelStatistic {
    float GetRatio();                               // 0x00401030
};

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
void __cdecl FUN_005d90a0(Element* pMenu);          // 0x005d90a0
void FUN_005db2b0();                                // 0x005db2b0
void FUN_005dbb00();                                // 0x005dbb00
bool UI_RequestMenuModeOn(UI_ID id);                // 0x00595230
void UI_LevelUpKey();                               // 0x00727b50: working name

static inline float GetAttributeRatio(MobilePlayer* pPlayer, int i) {
    return ((LevelStatistic*)&pPlayer->m_akAttributes[i])->GetRatio();
}

void UI_OpenLevelUpMenu() {   // 0x005da050
    UI_RequestMenuModeOn(g_idMenuLevelUp);
    Element* pMenu = UI_FindMenu(g_idMenuLevelUp);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuLevelUp);
        FUN_005d90a0(pMenu);
        g_iLevelUpPicked = 0;
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)UI_LevelUpKey, 0x20);
    FUN_005db2b0();
    FUN_005dbb00();
    Element* pOne = pMenu->Get58(g_idMenuLevelUp_IconOne);
    Element* pTwo = pMenu->Get58(g_idMenuLevelUp_IconTwo);
    Element* pThree = pMenu->Get58(g_idMenuLevelUp_IconThree);
    int iOpen = 0;
    for (int i = 0; i < 8; i++) {
        if ((int)GetAttributeRatio(g_pWorldController->GetMobilePlayer(), i) < 100) iOpen++;
        if (iOpen > 2) break;
    }
    if (iOpen > 2) {
        pOne->ShowWithEvent(true);
        pTwo->ShowWithEvent(true);
        pThree->ShowWithEvent(true);
    } else if (iOpen > 1) {
        pOne->ShowWithEvent(true);
        pTwo->ShowWithEvent(true);
    } else if (iOpen > 0) {
        pOne->ShowWithEvent(true);
    }
    pMenu->PerformLayout(1);
    pMenu->PerformLayout(1);
}
