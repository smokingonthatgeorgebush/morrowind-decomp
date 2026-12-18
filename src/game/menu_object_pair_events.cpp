// Handlers that read two object pointers from an element's properties and
// hand them to the input controller.
#include <game/ui.h>
#include <game/world_controller.h>

void UI_SelectDialogueLink(void* pFirst, void* pSecond);   // 0x005c0960

extern UI_ID g_idPartHyperText_actor;           // 0x007d7c78
extern UI_ID g_idPartHyperText_dialog;          // 0x007d7c80
extern UI_ID g_idMenuEnchantment_Item;          // 0x007d358c
extern UI_ID g_idMenuEnchantment_SoulGem;       // 0x007d35a6
extern UI_ID g_idMenuRepair_Object;             // 0x007d5980
extern UI_ID g_idMenuRepair_extra;              // 0x007d5942
extern UI_ID g_idMenuAlchemy_object;            // 0x007d2344
extern UI_ID g_idMenuAlchemy_extra;             // 0x007d2240
extern UI_ID g_idMenuInventorySelect_object;    // 0x007d3b7a
extern UI_ID g_idMenuInventorySelect_extra;     // 0x007d3c48

struct RepairEntry {
    void* m_pUnknown00;
    void* m_pObject;
};

bool UI_EnchantmentItemEvent(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kFirst;
    kFirst.m_id = g_idMenuEnchantment_SoulGem;
    void* pSoulGem = pElement->GetProperty(kFirst, 8, 0, 0).m_pPointer;
    PropertyKey kSecond = *(PropertyKey*)&g_idMenuEnchantment_Item;
    void* pItem = pElement->GetProperty(kSecond, 8, 0, 0).m_pPointer;
    if (pSoulGem) {
        MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
        pInput->DisplayObjectTooltip(pSoulGem, pItem, 0);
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
        pInput->DisplayObjectTooltip(pObject, pExtra, 0);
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
    UI_SelectDialogueLink(pActor, pDialog);
    return true;
}

bool UI_AlchemyObjectEvent(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kFirst = *(PropertyKey*)&g_idMenuAlchemy_object;
    void* pObject = pElement->GetProperty(kFirst, 8, 0, 0).m_pPointer;
    PropertyKey kSecond = *(PropertyKey*)&g_idMenuAlchemy_extra;
    void* pExtra = pElement->GetProperty(kSecond, 8, 0, 0).m_pPointer;
    MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
    pInput->DisplayObjectTooltip(pObject, pExtra, 0);
    return true;
}

bool UI_RepairObjectEvent(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kFirst = *(PropertyKey*)&g_idMenuRepair_Object;
    RepairEntry* pEntry = (RepairEntry*)pElement->GetProperty(kFirst, 8, 0, 0).m_pPointer;
    void* pObject = pEntry->m_pObject;
    PropertyKey kSecond;
    kSecond.m_id = g_idMenuRepair_extra;
    void* pExtra = pElement->GetProperty(kSecond, 8, 0, 0).m_pPointer;
    if (!pObject) return false;
    MenuInputController* pInput = g_pWorldController->m_pMenuController->m_pMenuInputController;
    pInput->DisplayObjectTooltip(pEntry->m_pObject, pExtra, 0);
    return true;
}
