// Putting a bound armour piece on an actor. Kept apart from the bound-item
// helpers it calls and from the Bound effects that call it.
#include <game/actor.h>
#include <game/armor.h>
#include <game/data_handler.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/weapon.h>
#include <game/object_type.h>

// NOT MATCHING YET (0x00465de0): 7 bytes short. The original zeroes a bool in bl
// at the top and returns it on the not-armour path, while both success paths
// return a literal true; VC6 folds our bResult into a constant, so pArmor takes
// ebx and every register after it shifts. Setting bResult = true and returning
// it once keeps it in bl but merges the success returns. Tried: early returns,
// nested ifs, the declaration after the lookup, unsigned char and int types,
// dead `bResult = true` stores, `return bResult = false`, a NonDynamicData local.
bool SwapBoundArmor(MagicEffectInstance* pInstance, const char* pcItemID, const char* pcPairedItemID) {
    bool bResult = false;
    Armor* pArmor = (Armor*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcItemID);
    MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    Armor* pPaired = 0;
    if (pcPairedItemID) pPaired = (Armor*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcPairedItemID);
    if (pArmor && pArmor->m_kObjectType.Get() == OBJECT_TYPE_ARMOR) {
        Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != OBJECT_TYPE_CREATURE && iType != OBJECT_TYPE_NPC) return false;
        int iSlot = pArmor->m_iSlot;
        if (iSlot != 6) {
            EquipmentStack* pReplaced = pActor->GetEquippedArmorBySlot(iSlot);
            if (pReplaced) {
                pInstance->m_pLastUsedArmor = EquipmentStack::CanonicalCopy(pReplaced);
                EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
                if (pEnchanted && pReplaced->m_pObject == pEnchanted->m_pObject) {
                    pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
                }
            }
            // A shield takes the hand of a two-handed weapon and of a light.
            if (iSlot == 8) {
                EquipmentStack* pWeapon = pActor->GetEquippedWeapon();
                EquipmentStack* pLight = pActor->GetEquippedLight();
                if (pWeapon) {
                    unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[((Weapon*)pWeapon->m_pObject)->m_cWeaponType];
                    if (ucGroup == 0x8E || ucGroup == 0x8F || ucGroup == 0x8B) {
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
    return bResult;
}
