// Barter menu: the close handler.
#include <game/inventory_data.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuBarter_Actor;              // 0x007d27ec
extern void* g_pUnknown7D2894;                  // 0x007d2894

void FUN_005c0b60();   // 0x005c0b60

void UI_CloseBarterMenuHandler() {
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        g_pUnknown7D2894 = 0;
        PropertyKey kKey = *(PropertyKey*)&g_idMenuBarter_Actor;
        void* pActor = pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        g_pWorldController->m_pInventoryData->FUN_00633c50(pActor);
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    UI_UpdateEncumbrance();
    g_pWorldController->m_pInventoryData->ClearIcons(8);
    UI_ShowInventoryFor(0, 0xFFFF80C5, 0, 0, 0);
    FUN_005c0b60();
}
