// Building, destroying and trimming the base actor. Kept apart from actor.cpp
// because these call functions defined there.
#include <game/actor.h>
#include <game/item_data.h>
#include <game/reference.h>
#include <game/tes3_file.h>

Actor::Actor() {
    g_pcAnimGroupListName = "npc objectsWorn List";
    m_uiActorFlags = 8;
    m_iCloneCount = 0;
}

Actor::~Actor() {
    UnequipAllItems(0);
    m_kEquipment.Clear();
    m_kInventory.Clear();
}

// The same search as GetEquippedItem, inlined here.
static inline EquipmentStack* FindEquipped(IteratedList& kEquipment, BaseObject* pObject) {
    for (IteratedList::Node* pNode = kEquipment.GetFirst(); pNode; pNode = kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
        if (pStack->m_pObject == pObject) return pStack;
    }
    return 0;
}

// NOT MATCHING YET (0x004965d0): 165 of 168 bytes. The original places the
// found-item path after the inventory removal and jumps back into the call.
// Tried: a ternary, nested and inverted ifs, one call or two, and the search as
// an inline helper or as GetEquippedItem.
// Also tried a goto into the found test and the two calls the other way round.
// Retried with a goto out of the search (165) and the item data taken inside
// the loop (167, in other registers).
// Retried with the found path out of line and jumped to by goto (161 bytes).
void Actor::RemoveOneItem(BaseObject* pObject) {
    if (IsActorInstance()) {
        EquipmentStack* pStack = 0;
        if (((Reference*)m_pReferenceToThis)->GetAttachedMobileObject()) pStack = FindEquipped(m_kEquipment, pObject);
        if (pStack) {
            UnequipItem(pObject, true, (MobileActor*)((Reference*)m_pReferenceToThis)->GetAttachedMobileObject(), true,
                        pStack->m_pItemData);
        } else {
            UnequipItem(pObject, true, (MobileActor*)((Reference*)m_pReferenceToThis)->GetAttachedMobileObject(), true, 0);
        }
    }
    ItemData* pItemData;
    if (IsActorInstance()) {
        if (!m_pReferenceToThis) return;
        pItemData = m_kInventory.RemoveItem(
            (MobileActor*)((Reference*)m_pReferenceToThis)->GetAttachedMobileObject(), pObject, 0);
    } else {
        pItemData = m_kInventory.RemoveItem(0, pObject, 0);
    }
    if (pItemData) delete pItemData;
}
