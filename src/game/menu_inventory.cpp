// The inventory menu.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_UpdateInventoryWindowTitle() {
    g_bMenuInventoryUpdateRequested = true;
    MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), UI_EVENT_UPDATE, 0, 0, UI_FindMenu(g_idMenuInventory));
    UI_UpdateEncumbrance();
    const char* pcTitle;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (pPlayer->m_pReadiedWeapon) pcTitle = pPlayer->m_pReadiedWeapon->m_pObject->GetName();
    else pcTitle = (const char*)g_pWorldController->GetGameSettingValue(GMST_sSkillHandtohand);
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetText(pcTitle);
        pMenu->PerformLayout(1);
    }
}
