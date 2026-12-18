// Opening the barter menu on a merchant. Function names are working names.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBarter;                        // 0x007d2704
extern UI_ID g_idMenuBarter_ObjectContainer;        // 0x007d2710
extern UI_ID g_idMenuBarter_Actor;                  // 0x007d27ec
extern UI_ID g_idMenuBarter_Container;              // 0x007d2822
extern int g_iUnknown7D2878;                        // 0x007d2878
extern int g_iBarterPrice;                          // 0x007d287c
extern void* g_pUnknown7D2894;                      // 0x007d2894

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400: creates a menu; working name
void UI_SetupBarterMenu(Element* pMenu);            // 0x005a2de0
bool UI_RequestMenuModeOn(UI_ID id);                // 0x00595230
void __cdecl LoadMenuPosition(Element* pMenu, int iArg);   // 0x005972c0
bool __cdecl UI_BarterUseDefaultKeys(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50: working name
void UI_UpdateBarterTotals();                       // 0x005a5620: working name
void UI_RefreshInventoryMenu();                     // 0x005ca900
void UI_UpdateEncumbrance();                        // 0x005cd1b0

class UI_CloneHolder {
public:
    void Restock();                                 // 0x004957e0: working name
};

class UI_TileBuilder {
public:
    void AddEquippedTiles(Actor* pActor, int iTileType);   // 0x006337c0: working name
};

// NOT MATCHING YET (0x005a3c00): 472 bytes against 471; the original computes
// the container inventory before loading the id in the third branch only.
// Inline setters and locals for the pointer did not change it.
void UI_OpenBarterMenu(Actor* pMerchant) {   // 0x005a3c00
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuBarter);
        UI_SetupBarterMenu(pMenu);
    }
    UI_RequestMenuModeOn(g_idMenuBarter);
    LoadMenuPosition(pMenu, 0);
    g_iUnknown7D2878 = 0;
    g_iBarterPrice = 0;
    g_pUnknown7D2894 = 0;
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_ObjectContainer, (int)pMerchant, 8);
    if (pMerchant->m_kObjectType.Get() == 0x41455243) {
        ((UI_CloneHolder*)pMerchant)->Restock();
        pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_Container, (int)&pMerchant->m_kInventory, 8);
    } else if (pMerchant->m_kObjectType.Get() == 0x5F43504E) {
        ((UI_CloneHolder*)pMerchant)->Restock();
        pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_Container, (int)&pMerchant->m_kInventory, 8);
    } else if (pMerchant->m_kObjectType.Get() == 0x544E4F43) {
        ((UI_CloneHolder*)pMerchant)->Restock();
        pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_Container, (int)&pMerchant->m_kInventory, 8);
    }
    pMenu->SetText(pMerchant->GetName());
    pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_Actor, (int)pMerchant, 8);
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&UI_BarterUseDefaultKeys, 0x20);
    g_pWorldController->m_pInventoryData->ClearIcons(8);
    PropertyKey kActor;
    kActor = *(PropertyKey*)&g_idMenuBarter_Actor;
    ((UI_TileBuilder*)g_pWorldController->m_pInventoryData)->AddEquippedTiles(
        (Actor*)pMenu->GetProperty(kActor, 8, 0, 0).m_pPointer, 8);
    PropertyKey kActorAgain = *(PropertyKey*)&g_idMenuBarter_Actor;
    g_pWorldController->m_pInventoryData->RemoveEquippedTiles(
        (Actor*)pMenu->GetProperty(kActorAgain, 8, 0, 0).m_pPointer, 8);
    UI_UpdateBarterTotals();
    UI_ScrollPane_UpdateScrollBars(pMenu);
    pMenu->PerformLayout(1);
    UI_RefreshInventoryMenu();
    UI_UpdateEncumbrance();
}
