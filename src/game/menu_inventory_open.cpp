// Building the inventory menu and filling it from the player. Function names
// are working names.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuInventory_Container;           // 0x007d398a
extern UI_ID g_idMenuInventory_ObjectContainer;     // 0x007d3ab4
extern bool g_bUnknown7D3B6C;                       // 0x007d3b6c

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400: creates a menu; working name
void UI_SetUpInventoryMenu(Element* pMenu);         // 0x005c9ca0
void __cdecl LoadMenuPosition(Element* pMenu, int iArg);   // 0x005972c0
void UI_UpdateEncumbrance();                        // 0x005cd1b0
void UI_UpdateArmorRating();                        // 0x005cdc30
void UpdateInventoryCharacterImage(int iArg);       // 0x005cd2a0
void UI_UpdateInventoryPaperDoll();                 // 0x005cab40: working name

class UI_MenuState {
public:
    bool IsInventoryMenuUsable();                   // 0x00596810
};

class UI_CloneHolder {
public:
    void Restock();                                 // 0x004957e0: working name
};

void UI_RefreshInventoryMenu() {   // 0x005ca900
    if (((UI_MenuState*)g_pWorldController->m_pMenuController)->IsInventoryMenuUsable()) {
        Actor* pPlayer = g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
        Element* pMenu = UI_FindMenu(g_idMenuInventory);
        if (!pMenu) {
            pMenu = CreateSkillsMenu(g_idMenuInventory);
            UI_SetUpInventoryMenu(pMenu);
            pMenu->TimingUpdate();
        }
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
        LoadMenuPosition(pMenu, 0);
        pMenu->SetProperty((Property)(unsigned short)g_idMenuInventory_ObjectContainer, (int)pPlayer, 8);
        if (pPlayer->m_kObjectType.Get() == 0x41455243) {
            ((UI_CloneHolder*)pPlayer)->Restock();
            pMenu->SetProperty((Property)(unsigned short)g_idMenuInventory_Container, (int)&pPlayer->m_kInventory, 8);
        } else if (pPlayer->m_kObjectType.Get() == 0x5F43504E) {
            ((UI_CloneHolder*)pPlayer)->Restock();
            pMenu->SetProperty((Property)(unsigned short)g_idMenuInventory_Container, (int)&pPlayer->m_kInventory, 8);
        } else if (pPlayer->m_kObjectType.Get() == 0x544E4F43) {
            ((UI_CloneHolder*)pPlayer)->Restock();
            pMenu->SetProperty((Property)(unsigned short)g_idMenuInventory_Container, (int)&pPlayer->m_kInventory, 8);
        }
        UI_UpdateEncumbrance();
        UI_UpdateArmorRating();
        g_pWorldController->m_pInventoryData->ClearIcons(2);
        MobilePlayer* pMobile = g_pWorldController->GetMobilePlayer();
        g_pWorldController->m_pInventoryData->AddInventoryItems(&pMobile->m_pNPCInstance->m_kInventory, 2);
        UI_UpdateInventoryTiles();
        pMenu->SetFlag57F2(1);
        if (g_bUnknown7D3B6C) UpdateInventoryCharacterImage(0);
        pMenu->SetVisible(((UI_MenuState*)g_pWorldController->m_pMenuController)->IsInventoryMenuUsable());
        pMenu->PerformLayout(1);
        UI_UpdateInventoryPaperDoll();
    }
}
