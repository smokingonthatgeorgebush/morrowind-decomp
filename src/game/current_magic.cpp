// Choosing and clearing the current magic from an enchanted item, and using
// items.
#include <string.h>
#include <game/alchemy.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile_actor_base.h>
#include <game/object_type.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

// SetCurrentMagicFromSourceCombo, inlined with a plain object.
inline void MobileActor::SetCurrentMagicFromObject(BaseObject* pSource) {
    if (!pSource) {
        memset(&m_kCurrentSpell, 0, sizeof(m_kCurrentSpell));
        return;
    }
    switch (pSource->m_kObjectType.Get()) {
    case OBJECT_TYPE_SPELL:
        m_kCurrentSpell.Set(pSource, MAGIC_SOURCE_SPELL);
        break;
    case OBJECT_TYPE_ENCHANTMENT:
        m_kCurrentSpell.Set(pSource, MAGIC_SOURCE_ENCHANTMENT);
        break;
    case OBJECT_TYPE_ALCHEMY:
        m_kCurrentSpell.Set(pSource, MAGIC_SOURCE_ALCHEMY);
        break;
    }
}

void MobileActor::SetCurrentMagicFromEquipmentStack(EquipmentStack* pStack) {   // 0x0052b2a0
    if (!pStack) {
        m_kCurrentEnchantedItem.m_pObject = 0;
        m_kCurrentEnchantedItem.m_pItemData = 0;
        if (this == g_pWorldController->GetMobilePlayer()) {
            Element* pMenu = UI_FindMenu(g_idMenuMagic);
            if (pMenu) {
                PropertyValue kNone;
                kNone.m_iInteger = 0;
                pMenu->SetProperty((Property)g_idMagicSelectedProperty, kNone, 1);
            }
        }
        return;
    }
    m_kCurrentEnchantedItem.m_pObject = pStack->m_pObject;
    m_kCurrentEnchantedItem.m_pItemData = pStack->m_pItemData;
    SetCurrentMagicFromObject(pStack->m_pObject->GetEnchantment());
}

// Drinks a potion, or equips an enchanted item and readies its magic. The
// potion's effects come from a nameless copy, and it is gone afterwards.
void MobileActor::UseItem(BaseObject* pObject, ItemData* pItemData) {   // 0x0052ccb0
    if (pObject->m_kObjectType.Get() == OBJECT_TYPE_ALCHEMY) {
        EquipmentStack kStack;
        Alchemy* pCopy = new Alchemy;
        pCopy->Copy(pObject, 0);
        pCopy->SetID(g_szEmptyString);
        g_pDataHandler->m_pNonDynamicData->AddNewObject(pCopy);
        kStack.m_pObject = pCopy;
        kStack.m_pItemData = pItemData;
        MagicSourceCombo* pSource = (MagicSourceCombo*)operator new(sizeof(MagicSourceCombo));
        pSource->m_ucSourceType = MAGIC_SOURCE_ALCHEMY;
        pSource->m_pGeneric = kStack.m_pObject;
        g_pWorldController->m_pMagicInstanceController->ActivateSpell(m_pReference, &kStack, pSource);
        GetActorBaseInline()->m_kInventory.RemoveItemCount(this, pObject, pItemData, 1, true);
        if (m_cActorType == 2) UI_UpdateInventoryWindowTitle();
        operator delete(pSource);
    } else if (pObject->m_kObjectType.Get() == OBJECT_TYPE_MISC_ITEM || pObject->m_kObjectType.Get() == OBJECT_TYPE_BOOK
        || pObject->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || pObject->m_kObjectType.Get() == OBJECT_TYPE_ARMOR
        || pObject->m_kObjectType.Get() == OBJECT_TYPE_CLOTHING) {
        if (pObject->GetEnchantment()) {
            EquipmentStack* pStack = GetActorBaseInline()->GetEquippedItem(pObject);
            if (!pStack) {
                GetActorBaseInline()->EquipItem(pObject, pItemData, 0, this);
                pStack = GetActorBaseInline()->GetEquippedItem(pObject);
            }
            SetCurrentMagicFromEquipmentStack(pStack);
        }
    }
}
