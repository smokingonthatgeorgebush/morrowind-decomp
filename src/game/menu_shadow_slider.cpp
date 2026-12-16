// Options menu: the shadows slider.
#include <game/shadow_manager.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartScrollBar_current;         // 0x007d8078

bool UI_ShadowSlider(Element* pElement) {
    if (pElement) {
        PropertyKey kKey;
        kKey.m_id = g_idPartScrollBar_current;
        int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
        ((ShadowManager*)g_pWorldController->m_pShadowManager)->m_sUnknown14 = (short)iValue;
        if ((unsigned int)g_pWorldController->m_bShadows == 0 && iValue > 0) {
            g_pWorldController->m_bShadows = iValue;
            ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(true);
            return true;
        }
        if ((unsigned int)g_pWorldController->m_bShadows > 0 && iValue == 0) {
            g_pWorldController->m_bShadows = iValue;
            ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(iValue != 0);
            return true;
        }
        g_pWorldController->m_bShadows = iValue;
    }
    return true;
}
