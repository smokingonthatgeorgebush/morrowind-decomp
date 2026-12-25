// Barter menu: the close handler.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBarter_Actor;              // 0x007d27ec
extern void* g_pUnknown7D2894;                  // 0x007d2894

void UI_CloseBarterMenuHandler() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        g_pUnknown7D2894 = 0;
        PropertyKey kKey = *(PropertyKey*)&g_idMenuBarter_Actor;
        void* pActor = pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        g_pWorldController->m_pInventoryData->ClearCellOwnership(pActor);
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    UI_UpdateEncumbrance();
    g_pWorldController->m_pInventoryData->ClearIcons(8);
    UI_ShowInventoryFor(0, UI_PROPERTY_VISIBILITY_HIDE, 0, 0, 0);
    UI_ReenableMenuDialog();
}
