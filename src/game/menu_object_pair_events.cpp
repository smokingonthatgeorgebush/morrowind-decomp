// Handlers that read two object pointers from an element's properties and
// hand them to the input controller.
#include <game/ui.h>
#include <game/world_controller.h>

void FUN_005c0960(void* pFirst, void* pSecond);   // 0x005c0960

extern UI_ID g_idPartHyperText_actor;           // 0x007d7c78
extern UI_ID g_idPartHyperText_dialog;          // 0x007d7c80
extern UI_ID g_idMenuEnchantment_Item;          // 0x007d358c
extern UI_ID g_idMenuEnchantment_SoulGem;       // 0x007d35a6
extern UI_ID g_idMenuInventorySelect_object;    // 0x007d3b7a
extern UI_ID g_idMenuInventorySelect_extra;     // 0x007d3c48

bool UI_EnchantmentItemEvent(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kFirst;
    kFirst.m_id = g_idMenuEnchantment_SoulGem;
    void* pSoulGem = pElement->GetProperty(kFirst, 8, 0, 0).m_pPointer;
    PropertyKey kSecond = *(PropertyKey*)&g_idMenuEnchantment_Item;
    void* pItem = pElement->GetProperty(kSecond, 8, 0, 0).m_pPointer;
    if (pSoulGem) {
        MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
        pInput->FUN_00590d90(pSoulGem, pItem, 0);
    }
    return true;
}

bool UI_InventorySelectEvent(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kFirst;
    kFirst.m_id = g_idMenuInventorySelect_object;
    void* pObject = pElement->GetProperty(kFirst, 8, 0, 0).m_pPointer;
    PropertyKey kSecond = *(PropertyKey*)&g_idMenuInventorySelect_extra;
    void* pExtra = pElement->GetProperty(kSecond, 8, 0, 0).m_pPointer;
    if (pObject) {
        MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
        pInput->FUN_00590d90(pObject, pExtra, 0);
    }
    return true;
}

bool UI_HyperTextActorEvent(Element* pFirst, int iB, int iC, int iD, Element* pSecond) {
    PropertyKey kActor;
    kActor.m_id = g_idPartHyperText_actor;
    void* pActor = pFirst->GetProperty(kActor, 8, (int)pFirst, 0).m_pPointer;
    PropertyKey kDialog;
    kDialog.m_id = g_idPartHyperText_dialog;
    void* pDialog = pSecond->GetProperty(kDialog, 8, 0, 0).m_pPointer;
    FUN_005c0960(pActor, pDialog);
    return true;
}
