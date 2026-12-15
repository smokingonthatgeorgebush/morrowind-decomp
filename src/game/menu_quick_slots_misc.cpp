// Quick key slot housekeeping.
#include <game/ui.h>

extern int g_iQuickSlotPending;                 // 0x007b9ce8

bool UI_QuickSlotSetItemData(void* pItemData) {
    if (g_iQuickSlotPending != -1) g_akQuickKeys[g_iQuickSlotPending + 1].m_pItemData = pItemData;
    return true;
}

void UI_ClearQuickSlotsA() {
    QuickKeySlot* pSlot = &g_akQuickKeys[1];
    for (int i = 10; i > 0; i--) {
        pSlot->m_iType = 0;
        pSlot->m_pSpell = 0;
        pSlot->m_pObject = 0;
        pSlot->m_pItemData = 0;
        pSlot++;
    }
}

void UI_ClearQuickSlotsB() {
    for (int i = 1; i < 11; i++) {
        g_akQuickKeys[i].m_pItemData = 0;
        g_akQuickKeys[i].m_pObject = 0;
        g_akQuickKeys[i].m_pSpell = 0;
        g_akQuickKeys[i].m_iType = 0;
    }
}
