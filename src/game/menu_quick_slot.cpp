// UI_QuickMenuSetSlot.
#include <game/ui.h>

// NOT MATCHING YET (0x006084e0): the second property id is loaded through ecx
// where the original uses eax (221 bytes against 220).
bool UI_QuickMenuSetSlot(int iType, void* pObject, void* pItemData, void* pSpell) {
    Element* pMenu = UI_FindMenu(g_idMenuQuick);
    PropertyKey kKey;
    kKey.m_id = g_idMenuQuick_selectedquickkey;
    Element* pIcon = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    if (pIcon) {
        pMenu->TimingUpdate();
        int iSlot = pIcon->GetProperty(*(PropertyKey*)&g_idMenuQuick_quickobject, 1, 0, 0).m_iInteger;
        g_akQuickKeys[iSlot].m_pItemData = pItemData;
        g_akQuickKeys[iSlot].m_pObject = pObject;
        g_akQuickKeys[iSlot].m_iType = iType;
        g_akQuickKeys[iSlot].m_pSpell = pSpell;
        if (iType == 1) UI_QuickMenuShowItem(pIcon, pObject, pItemData, 1);
        else if (pSpell) UI_QuickMenuShowSpell(pIcon, pSpell);
        else UI_QuickMenuShowItem(pIcon, pObject, pItemData, 2);
        pMenu->PerformLayout(1);
    }
    return true;
}
