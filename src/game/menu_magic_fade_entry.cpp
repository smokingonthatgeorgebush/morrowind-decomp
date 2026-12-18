// Fading the cost and percent columns of a matching magic menu entry. Function
// names are working names.
#include <math.h>
#include <game/iterated_list.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern IteratedList g_kBirthSignList;               // 0x007d4398
extern UI_ID g_idMenuMagic;                         // 0x007d431e

// One entry of the list the magic menu keeps. Working names.
struct UI_MagicRow {
    int m_iSource;                                  // +0x00
    char m_acUnknown04[0x14];
    int m_iIndex;                                   // +0x18
    Element* m_pCost;                               // +0x1C
    Element* m_pPercent;                            // +0x20
};

void __cdecl UI_FadeMagicEntry(int iSource, int iIndex, float fCharge) {   // 0x005e5f60
    float fMaximum = (float)floor(g_pWorldController->GetFloatGameSetting(0x5AF));
    bool bFound = false;
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    for (IteratedList::Node* p = g_kBirthSignList.GetFirst(); p && !bFound; p = g_kBirthSignList.GetNext()) {
        UI_MagicRow* pRow = (UI_MagicRow*)p->m_pData;
        if (pRow->m_iSource == iSource && pRow->m_iIndex == iIndex) {
            Element* pCost = pRow->m_pCost;
            Element* pPercent = pRow->m_pPercent;
            pMenu->TimingUpdate();
            if (pCost) {
                pCost->m_bFlagColourChanged = true;
                pCost->m_fAlpha = fCharge / fMaximum;
            }
            if (pPercent) {
                pPercent->m_bFlagColourChanged = true;
                pPercent->m_fAlpha = fCharge / fMaximum;
            }
            pMenu->PerformLayout(1);
            bFound = true;
        }
    }
}
