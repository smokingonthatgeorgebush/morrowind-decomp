// Loading screen: moves the fill bar when the whole-number value changes.
#include <game/ui.h>

extern UI_ID g_idMenuLoading;                   // 0x007d4238
extern UI_ID g_idMenuLoading_fill;              // 0x007d41ea
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8

bool UI_SetLoadingFill(float fValue) {
    Element* pMenu = UI_FindMenu(g_idMenuLoading);
    if (pMenu) {
        Element* pBar = pMenu->Get58(g_idMenuLoading_fill);
        PropertyKey kKey;
        kKey.m_id = g_idPartFillbar_current;
        float fOld = pBar->GetProperty(kKey, 2, 0, 0).m_fFloat;
        if ((int)fValue != (int)fOld) {
            PropertyValue kValue;
            kValue.m_fFloat = fValue;
            pBar->SetProperty(g_idPartFillbar_current, kValue, 2);
            pMenu->TimingUpdate();
            pMenu->PerformLayout(1);
            return true;
        }
    }
    return false;
}
