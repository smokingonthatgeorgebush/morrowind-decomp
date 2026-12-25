// The notify menu's countdown.
#include <game/ui.h>
#include <game/world_controller.h>

void UI_ExpireNotifications(int iA, int iB);              // 0x005f9390
extern UI_ID g_idMenuNotify_timestamp;          // 0x007d4ca4

bool UI_NotifyCountdown(Element* pElement) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuNotify_timestamp;
    float fRemaining = pElement->GetProperty(kKey, 2, 0, 0).m_fFloat - g_pWorldController->m_fDeltaTime;
    if (fRemaining <= 0.0f) {
        PropertyValue kNone;
        kNone.m_iInteger = (short)0x80BE;
        pElement->SetProperty(g_idMenuNotify_timestamp, kNone, 0x10);
        UI_ExpireNotifications(0, 0);
        return true;
    }
    PropertyValue kValue;
    kValue.m_fFloat = fRemaining;
    pElement->SetProperty(g_idMenuNotify_timestamp, kValue, 2);
    return true;
}
