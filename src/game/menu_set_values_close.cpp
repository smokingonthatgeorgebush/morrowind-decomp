// Closing the effect values menu. Function names are working names unless
// MWSE's.
#include <game/ui.h>

extern UI_ID g_idMenuSetValues;                     // 0x007d6474
extern UI_ID g_idMenuSetValues_effectBrick;         // 0x007d64ec
extern UI_ID g_idMenuSpellmaking;                   // 0x007d698c
extern UI_ID g_idMenuEnchantment;                   // 0x007d36bc
extern bool g_bUnknown7BA890;                       // 0x007ba890: starts set

void __cdecl FUN_00622020();                        // 0x00622020: MWSE's TES3_UI_UpdateSpellmakingMenu
void __cdecl FUN_005c3840();                        // 0x005c3840: MWSE's TES3_UI_UpdateEnchantingMenu

bool __cdecl TES3_UI_closeMenuSetValues(Element* pSource) {   // 0x0061b870
    if (pSource) {
        Element* pValues = UI_FindMenu(g_idMenuSetValues);
        if (pValues) {
            PropertyKey kKey = *(PropertyKey*)&g_idMenuSetValues_effectBrick;
            Element* pBrick = (Element*)pValues->GetProperty(kKey, 8, 0, 0).m_pPointer;
            if (!g_bUnknown7BA890 && pBrick->m_vChildren.begin() == pBrick->m_vChildren.end()) {
                Element* pMenu = UI_FindMenu(g_idMenuSetValues);
                Element* pSpellmaking = UI_FindMenu(g_idMenuSpellmaking);
                Element* pEnchanting = UI_FindMenu(g_idMenuEnchantment);
                if (pMenu) {
                    if (pSpellmaking) pSpellmaking->TimingUpdate();
                    else pEnchanting->TimingUpdate();
                    kKey = *(PropertyKey*)&g_idMenuSetValues_effectBrick;
                    Element* pOld = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
                    if (pOld) delete pOld;
                    FUN_00622020();
                    FUN_005c3840();
                    if (pSpellmaking) pSpellmaking->PerformLayout(1);
                    else pEnchanting->PerformLayout(1);
                    Element* pClose = UI_FindMenu(g_idMenuSetValues);
                    if (pClose) {
                        UI_SaveMenuPosition(pClose, 0);
                        delete pClose;
                    }
                }
                return true;
            }
        }
        Element* pClose = UI_FindMenu(g_idMenuSetValues);
        if (pClose) {
            UI_SaveMenuPosition(pClose, 0);
            delete pClose;
        }
    }
    return true;
}
