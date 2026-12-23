// Enchantment menu: an event that forwards the picked values.
#include <game/ui.h>

extern UI_ID g_idMenuEnchantment;               // 0x007d36bc
extern UI_ID g_idUnknown7D36BA;                 // 0x007d36ba
extern UI_ID g_idUnknown7D3602;                 // 0x007d3602
extern UI_ID g_idUnknown7D36B8;                 // 0x007d36b8


bool UI_EnchantmentForward(Element* pElement) {
    if (pElement && UI_FindMenu(g_idMenuEnchantment)) {
        PropertyKey kA;
        kA.m_id = g_idUnknown7D36BA;
        void* pA = pElement->GetProperty(kA, 8, 0, 0).m_pPointer;
        PropertyKey kB;
        kB.m_id = g_idUnknown7D3602;
        int iB = pElement->GetProperty(kB, 1, 0, 0).m_iInteger;
        PropertyKey kC = *(PropertyKey*)&g_idUnknown7D36B8;
        int iC = pElement->GetProperty(kC, 1, 0, 0).m_iInteger;
        UI_ShowSetValuesMenu(pA, pElement, iB, iC, 1);
    }
    return true;
}
