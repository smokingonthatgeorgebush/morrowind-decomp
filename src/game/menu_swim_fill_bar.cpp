// The swim fill bar, which pulses red when almost no breath is left. Function
// names are working names.
#include <math.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSwimFillBar_pulse;   // 0x007d715c
extern UI_ID g_idMenuSwimFillBar_fillbar;   // 0x007d718c
extern UI_ID g_idMenuSwimFillBar;   // 0x007d71d0
extern UI_ID g_idPartFillbar_blue;   // 0x007d7a6c
extern UI_ID g_idPartFillbar_colorbar_ptr;   // 0x007d7a80
extern UI_ID g_idPartFillbar_green;   // 0x007d7ad4
extern UI_ID g_idPartFillbar_current;   // 0x007d7ad8
extern UI_ID g_idPartFillbar_alpha;   // 0x007d7b30
extern UI_ID g_idPartFillbar_red;   // 0x007d7b44

static inline void UI_SetBarValue(Element* pElement, Property eProperty, float fValue) {
    float fCopy = fValue;
    pElement->SetProperty(eProperty, *(PropertyValue*)&fCopy, 2);
}

void __cdecl UI_UpdateSwimFillBar() {   // 0x00630190
    Element* pMenu = UI_FindHelpLayerMenu(g_idMenuSwimFillBar);
    PropertyKey kBar = *(PropertyKey*)&g_idMenuSwimFillBar_fillbar;
    Element* pBar = (Element*)pMenu->GetProperty(kBar, 8, 0, 0).m_pPointer;
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartFillbar_current;
    if (pBar->GetProperty(kCurrent, 2, 0, 0).m_fFloat < 0.0001f) {
        PropertyKey kPulse = *(PropertyKey*)&g_idMenuSwimFillBar_pulse;
        float fPhase = pMenu->GetProperty(kPulse, 2, 0, 0).m_fFloat;
        fPhase += g_pWorldController->m_fDeltaTime * 8.0f;
        float fAlpha = (float)sin(fPhase) * 0.3333f + 0.6666f;
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_alpha, fAlpha);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_red, 1.0f);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_green, 0.0f);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_blue, 0.0f);
        pBar->Get58(g_idPartFillbar_colorbar_ptr)->m_fUnknown118 = 1.0f;
        UI_SetBarValue(pMenu, (Property)(unsigned short)g_idMenuSwimFillBar_pulse, fPhase);
    } else {
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_red, 0.0f);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_green, 0.8f);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_blue, 0.8f);
        UI_SetBarValue(pBar, (Property)(unsigned short)g_idPartFillbar_alpha, 0.8f);
    }
    if (!pMenu->m_iUpdateReqTimestamp) {
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
}
