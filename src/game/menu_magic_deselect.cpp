// UI_DeselectMagic.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_DeselectMagic() {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (!pMenu) return;
    pMenu->TimingUpdate();
    pMenu->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sNone));
    if (UI_FindMenu(g_idMenuMulti)) {
        UI_SetHudMagicText("", (const char*)g_pWorldController->GetGameSettingValue(GMST_sNone), 0);
        UI_UpdateCurrentMagicFillBar(0, 1, -1.0f, -1.0f, -1.0f);
    }
    g_pWorldController->GetMobilePlayer()->SetCurrentMagicFromSourceCombo((void*)0, 0);
    g_pWorldController->GetMobilePlayer()->SetCurrentMagicFromEquipmentStack(0);
}
