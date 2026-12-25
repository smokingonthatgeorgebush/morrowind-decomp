// TES3::Actor: finding and removing equipped items.
#include <game/actor.h>
#include <game/armor.h>
#include <game/clothing.h>
#include <game/object_type.h>

void Actor::UnequipAllItems(MobileActor* pMobile) {
    if (pMobile) {
        while (m_kEquipment.m_uiCount) {
            EquipmentStack* pStack = (EquipmentStack*)m_kEquipment.GetFirst()->m_pData;
            UnequipItem(pStack->m_pObject, true, pMobile, true, pStack->m_pItemData);
        }
    } else {
        while (m_kEquipment.m_uiCount) {
            EquipmentStack* pStack = (EquipmentStack*)m_kEquipment.GetFirst()->m_pData;
            m_kEquipment.RemoveData(pStack);
            delete pStack;
        }
    }
}

EquipmentStack* Actor::GetEquippedItemExact(BaseObject* pObject, ItemData* pItemData) {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        if (pStack->m_pObject == pObject && pStack->m_pItemData == pItemData) return pStack;
    }
    return 0;
}

bool Actor::IsItemDataEquipped(ItemData* pItemData) {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        if (((EquipmentStack*)p->m_pData)->m_pItemData == pItemData) return true;
    }
    return false;
}

EquipmentStack* Actor::GetEquippedItem(BaseObject* pObject) {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        if (pStack->m_pObject == pObject) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedClothingBySlot(int iSlot) {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_CLOTHING && ((Clothing*)pStack->m_pObject)->m_cSlot == iSlot) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedArmorBySlot(int iSlot) {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_ARMOR && ((Armor*)pStack->m_pObject)->m_iSlot == iSlot) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedWeapon() {
    for (IteratedList::Node* p = m_kEquipment.GetFirst(); p; p = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        unsigned int uiType = pStack->m_pObject->m_kObjectType.Get();
        if (uiType == OBJECT_TYPE_PROBE || uiType == OBJECT_TYPE_LOCKPICK || uiType == OBJECT_TYPE_WEAPON) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedAmmo() {
    for (IteratedList::Node* pNode = m_kEquipment.GetFirst(); pNode; pNode = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == 'OMMA') return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedLight() {
    for (IteratedList::Node* pNode = m_kEquipment.GetFirst(); pNode; pNode = m_kEquipment.GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == 'HGIL') return pStack;
    }
    return 0;
}
