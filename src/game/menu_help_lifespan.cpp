// Help tooltip: extends the lifespan of the open help menu by the frame time.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartHelpMenu_lifespan;         // 0x007d7b8c


void UI_ExtendHelpLifespan() {
    Element* pHelp = UI_FindHelpLayerMenu(0xFFFF8105);
    if (pHelp) {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHelpMenu_lifespan;
        float fLifespan = pHelp->GetProperty(kKey, 2, 0, 0).m_fFloat;
        float fDelta = g_pWorldController->m_fDeltaTime;
        PropertyValue kValue;
        kValue.m_fFloat = fLifespan + fDelta;
        pHelp->SetProperty(g_idPartHelpMenu_lifespan, kValue, 2);
    }
}
