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

static inline Reference* GetReference(Actor* pActor) { return (Reference*)pActor->m_pReferenceToThis; }

// An instance takes off what is equipped first.
void Actor::RemoveOneItem(BaseObject* pObject) {   // 0x004965d0
    if (IsActorInstance()) {
        EquipmentStack* pStack = 0;
        if (GetReference(this)->GetAttachedMobileObject()) pStack = FindEquipped(m_kEquipment, pObject);
        if (pStack) {
            UnequipItem(pObject, true, (MobileActor*)GetReference(this)->GetAttachedMobileObject(), true, pStack->m_pItemData);
        } else {
            UnequipItem(pObject, true, (MobileActor*)GetReference(this)->GetAttachedMobileObject(), true, 0);
        }
    }
    ItemData* pItemData;
    if (IsActorInstance()) {
        if (!GetReference(this)) return;
        pItemData = m_kInventory.RemoveItem((MobileActor*)GetReference(this)->GetAttachedMobileObject(), pObject, 0);
    } else {
        pItemData = m_kInventory.RemoveItem(0, pObject, 0);
    }
    if (pItemData) delete pItemData;
}
