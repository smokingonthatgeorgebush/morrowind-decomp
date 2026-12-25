// Putting a bound armour piece on an actor. Kept apart from the bound-item
// helpers it calls and from the Bound effects that call it.
#include <game/actor.h>
#include <game/anim_group.h>
#include <game/armor.h>
#include <game/data_handler.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/weapon.h>
#include <game/object_type.h>

static inline NonDynamicData* GetRecords(DataHandler* pHandler) { return pHandler->m_pNonDynamicData; }

// Puts the new piece on. The effect instance keeps copies of what it replaces,
// for RemoveBoundArmor to put back. False if the target is not an actor.
static inline bool SwapArmor(MagicEffectInstance* pInstance, MobileActor* pMobile, Armor* pArmor, Armor* pPaired) {
    Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
    int iType = pActor->m_kObjectType.Get();
    if (iType != OBJECT_TYPE_CREATURE && iType != OBJECT_TYPE_NPC) return false;
    int iSlot = pArmor->m_iSlot;
    if (iSlot != ARMOR_SLOT_LEFT_GAUNTLET) {
        EquipmentStack* pReplaced = pActor->GetEquippedArmorBySlot(iSlot);
        if (pReplaced) {
            pInstance->m_pLastUsedArmor = EquipmentStack::CanonicalCopy(pReplaced);
            EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
            if (pEnchanted && pReplaced->m_pObject == pEnchanted->m_pObject) {
                pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
            }
        }
        // A shield takes the hand of a two-handed weapon and of a light.
        if (iSlot == ARMOR_SLOT_SHIELD) {
            EquipmentStack* pWeapon = pActor->GetEquippedWeapon();
            EquipmentStack* pLight = pActor->GetEquippedLight();
            if (pWeapon) {
                unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[((Weapon*)pWeapon->m_pObject)->m_cWeaponType];
                if (ucGroup == ANIM_GROUP_WEAPON_TWO_HAND || ucGroup == ANIM_GROUP_WEAPON_TWO_WIDE
                    || ucGroup == ANIM_GROUP_BOW_AND_ARROW) {
                    pInstance->m_pLastUsedWeapon = EquipmentStack::CanonicalCopy(pWeapon);
                    EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
                    if (pEnchanted && pWeapon->m_pObject == pEnchanted->m_pObject) {
                        pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
                    }
                }
            }
            if (pLight) pInstance->m_pLastUsedLight = EquipmentStack::CanonicalCopy(pLight);
        }
        ItemData* pItemData = CreateItemData(pArmor);
        EquipmentStack* pStack = pMobile->AddAndEquipItem(pArmor, pItemData, 1);
        pMobile->WearItem(pArmor, pItemData, false, false);
        pInstance->m_apCreatedData[0] = EquipmentStack::CanonicalCopy(pStack);
        return true;
    }
    // Gloves and gauntlets come as a pair.
    EquipBoundArmor(pInstance, pArmor, pPaired);
    return true;
}

bool SwapBoundArmor(MagicEffectInstance* pInstance, const char* pcItemID, const char* pcPairedItemID) {
    bool bResult = false;
    Armor* pArmor = (Armor*)GetRecords(g_pDataHandler)->ResolveObject(pcItemID);
    Armor* pPaired = 0;
    MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    if (pcPairedItemID) pPaired = (Armor*)GetRecords(g_pDataHandler)->ResolveObject(pcPairedItemID);
    if (pArmor && pArmor->m_kObjectType.Get() == OBJECT_TYPE_ARMOR
        && SwapArmor(pInstance, pMobile, pArmor, pPaired)) {
        bResult = true;
    }
    return bResult;
}
