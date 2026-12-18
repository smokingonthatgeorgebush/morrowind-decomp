// Highlighting the selected entry in the magic menu. Function names are
// working names.
#include <game/ui.h>

extern UI_ID g_idMenuMagic;                         // 0x007d4330
extern UI_ID g_idMenuMagic_spell_names;             // 0x007d4358
extern UI_ID g_idMenuMagic_spell_costs;             // 0x007d4360
extern UI_ID g_idMenuMagic_spell_percents;          // 0x007d4362
extern UI_ID g_idUnknown7D4318;             // 0x007d4318
extern UI_ID g_idUnknown7D4446;              // 0x007d4446

void __cdecl UI_SetPartSelectState1(Element*, bool);   // 0x0064caa0
void __cdecl UI_SetPartSelectState4(Element*, bool);   // 0x0064cb20
void __cdecl TES3_ui_updateTextSelectColorForState(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x0064cb60

void __cdecl UI_HighlightMagicEntry(Element* pSelected) {   // 0x005e1ab0
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    Element* pPowers = pMenu->FindChild(g_idUnknown7D4318);
    pMenu->FindChild(g_idUnknown7D4446);
    for (Element** ppPower = pPowers->m_vChildren.begin(); ppPower != pPowers->m_vChildren.end(); ++ppPower) {
        Element* pPower = *ppPower;
        if (pPower == pSelected) {
            UI_SetPartSelectState4(pPower, 0);
            TES3_ui_updateTextSelectColorForState(pPower, 0xFFFF8032, 0, 0, pPower);
        } else {
            UI_SetPartSelectState1(pPower, 0);
            TES3_ui_updateTextSelectColorForState(pPower, 0xFFFF8032, 0, 0, pPower);
        }
        TES3_ui_updateTextSelectColorForState(pPower, 0xFFFF8032, 0, 0, pPower);
    }
    Element* pNames = pMenu->FindChild(g_idMenuMagic_spell_names);
    Element* pCosts = pMenu->FindChild(g_idMenuMagic_spell_costs);
    Element* pPercents = pMenu->FindChild(g_idMenuMagic_spell_percents);
    Element** ppName = pNames->m_vChildren.begin();
    Element** ppCost = pCosts->m_vChildren.begin();
    Element** ppPercent = pPercents->m_vChildren.begin();
    for (; ppName != pNames->m_vChildren.end(); ++ppName, ++ppCost, ++ppPercent) {
        Element* pName = *ppName;
        Element* pCost = *ppCost;
        Element* pPercent = *ppPercent;
        if (pName != pSelected && pCost != pSelected && pPercent != pSelected) {
            UI_SetPartSelectState1(pName, 0);
            TES3_ui_updateTextSelectColorForState(pName, 0xFFFF8032, 0, 0, pName);
            UI_SetPartSelectState1(pCost, 0);
            TES3_ui_updateTextSelectColorForState(pCost, 0xFFFF8032, 0, 0, pCost);
            UI_SetPartSelectState1(pPercent, 0);
            TES3_ui_updateTextSelectColorForState(pPercent, 0xFFFF8032, 0, 0, pPercent);
        } else {
            UI_SetPartSelectState4(pName, 0);
            TES3_ui_updateTextSelectColorForState(pName, 0xFFFF8032, 0, 0, pName);
            UI_SetPartSelectState4(pCost, 0);
            TES3_ui_updateTextSelectColorForState(pCost, 0xFFFF8032, 0, 0, pCost);
            UI_SetPartSelectState4(pPercent, 0);
            TES3_ui_updateTextSelectColorForState(pPercent, 0xFFFF8032, 0, 0, pPercent);
        }
    }
}
