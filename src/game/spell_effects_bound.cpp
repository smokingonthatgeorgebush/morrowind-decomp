// Ending the items a magic effect created, such as a bound weapon. Kept apart
// from the spell effect handlers, which call it without inlining it.
#include <game/actor.h>
#include <game/armor.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/weapon.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/ui.h>
#include <game/world_controller.h>

void RemoveCreatedItem(MagicEffectInstance* pInstance, int iIndex) {
    MobileObject* pMobile = pInstance->m_pTarget->GetAttachedMobileObject();
    if (pInstance->m_apCreatedData[iIndex]) {
        if (pInstance->m_apCreatedData[iIndex]->m_pObject) {
            if (pMobile == g_pWorldController->GetMobilePlayer()) {
                UI_ShowItemRemovedMessage(pInstance->m_apCreatedData[iIndex]->m_pObject, pInstance->m_apCreatedData[iIndex]->m_pItemData, 1);
            }
            RemoveItemFromReference(pInstance->m_pTarget, pInstance->m_apCreatedData[iIndex]->m_pObject,
                                    pInstance->m_apCreatedData[iIndex]->m_pItemData, true);
        }
        delete pInstance->m_apCreatedData[iIndex];
        pInstance->m_apCreatedData[iIndex] = 0;
    }
}

bool EquipBoundWeapon(MagicEffectInstance* pInstance, const char* pcWeaponID) {
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    Weapon* pWeapon = (Weapon*)pData->ResolveObject(pcWeaponID);
    if (pWeapon && pWeapon->m_kObjectType.Get() == 0x50414557) {   // WEAP
        Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
        MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
        int iType = pInstance->m_pTarget->m_pBaseObject->m_kObjectType.Get();
        if (iType == 0x41455243 || iType == 0x5F43504E) {   // CREA, NPC_
            EquipmentStack* pReadied = pMobile->m_pReadiedWeapon;
            if (pReadied && pReadied->m_pObject) {
                pInstance->m_pLastUsedWeapon = EquipmentStack::CanonicalCopy(pReadied);
                EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
                if (pEnchanted && pReadied->m_pObject == pEnchanted->m_pObject) {
                    pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
                }
            }
            // A two-handed weapon takes the shield's and the light's hand.
            unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[pWeapon->m_cWeaponType];
            if (ucGroup == 0x8E || ucGroup == 0x8F || ucGroup == 0x8B) {
                EquipmentStack* pShield = pActor->GetEquippedArmorBySlot(8);
                if (pShield) pInstance->m_pLastUsedShield = EquipmentStack::CanonicalCopy(pShield);
                EquipmentStack* pLight = pActor->GetEquippedLight();
                if (pLight) pInstance->m_pLastUsedLight = EquipmentStack::CanonicalCopy(pLight);
            }
            ItemData* pItemData = CreateItemData(pWeapon);
            EquipmentStack* pStack = pMobile->AddAndEquipItem(pWeapon, pItemData, 1);
            pMobile->WearItem(pWeapon, pItemData, false, false);
            pInstance->m_apCreatedData[0] = EquipmentStack::CanonicalCopy(pStack);
            if (pMobile == g_pWorldController->GetMobilePlayer()) {
                ((MobilePlayer*)pMobile)->SetWeaponReady();
            }
        }
    }
    return false;
}

// NOT MATCHING YET (0x00464fb0): two bytes short. The original updates the
// actor flags in edx (ours eax, whose `and` is shorter) and reloads the created
// stack into ecx (ours edx). Tried: the flags in two statements and through a
// local, the followed actor with and without a local, and the reference stored
// without a cast.
void BeginCommand(MagicSourceInstance* pSource, MagicEffectInstance* pInstance) {
    MobileActor* pCaster = (MobileActor*)pSource->m_pCaster->GetAttachedMobileObject();
    MobileActor* pTarget = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    AIPackage* pActive = pTarget->m_pAIPlanner->GetActivePackage();
    MobileActor* pFollowed;
    if (pActive && pActive->m_iPackageType == 3 && (pFollowed = pActive->m_pTargetActor) != 0) {
        pInstance->m_apCreatedData[0] = new EquipmentStack;
        pInstance->m_apCreatedData[0]->m_pObject = (BaseObject*)pFollowed->m_pReference;
        pInstance->m_apCreatedData[0]->m_pItemData = 0;
    } else {
        pInstance->m_apCreatedData[0] = 0;
    }
    pTarget->ResetFriendlyActors();
    pTarget->m_uiActorFlags = (pTarget->m_uiActorFlags & ~MOBILE_FLAG_IN_COMBAT) | MOBILE_FLAG_COMMANDED;
    pTarget->m_sGreetDuration = 0;
    AIPackageFollow* pFollow = new AIPackageFollow;
    pFollow->SetOwningActor(pTarget);
    pFollow->SetTargetActorAsFriendIfActive(pCaster);
    pFollow->SetDestinationCell(0);
    pTarget->m_pAIPlanner->AddPackage(pFollow);
}

// The target is no longer commanded. If it was following someone before the
// spell (BeginCommand kept that actor), and that actor is not dying, it
// follows them again.
void EndCommand(MagicSourceInstance* pSource, MagicEffectInstance* pInstance) {
    MobileActor* pTarget = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    pTarget->m_uiActorFlags &= ~MOBILE_FLAG_COMMANDED;
    if (pTarget->m_pAIPlanner) pTarget->m_pAIPlanner->RemoveCurrentPackage();
    pTarget->ResetFriendlyActors();
    if (pInstance->m_apCreatedData[0]) {
        MobileActor* pFollowed = (MobileActor*)((Reference*)pInstance->m_apCreatedData[0]->m_pObject)->GetAttachedMobileObject();
        if (pFollowed && !pFollowed->IsDyingOrDeadAnim()) {
            pFollowed->GetReferencePosition();   // the result is not used
            AIPackageFollow* pFollow = new AIPackageFollow;
            pFollow->SetOwningActor(pTarget);
            pFollow->m_pTargetActor = pFollowed;
            pFollow->SetDestinationCell(0);
            pTarget->m_pAIPlanner->AddPackageAtEnd(pFollow);
        }
        delete pInstance->m_apCreatedData[0];
        pInstance->m_apCreatedData[0] = 0;
    }
}

void EquipBoundArmor(MagicEffectInstance* pInstance, Armor* pFirst, Armor* pSecond) {
    MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
    int iFirstSlot = pFirst->m_iSlot;
    int iFirstReplaced = iFirstSlot == 6 ? 2 : 3;
    int iFirstCreated = iFirstSlot == 6 ? 0 : 1;
    int iSecondSlot = pSecond ? pSecond->m_iSlot : -1;
    int iSecondReplaced = iSecondSlot == 6 ? 2 : 3;
    int iSecondCreated = iSecondSlot == 6 ? 0 : 1;
    EquipmentStack* pReplaced = pActor->GetEquippedArmorBySlot(iFirstSlot);
    if (pReplaced) {
        pInstance->m_apStacks[iFirstReplaced] = EquipmentStack::CanonicalCopy(pReplaced);
        EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
        if (pEnchanted && pReplaced->m_pObject == pEnchanted->m_pObject) {
            pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
        }
    }
    ItemData* pItemData = CreateItemData(pFirst);
    EquipmentStack* pStack = pMobile->AddAndEquipItem(pFirst, pItemData, 1);
    pMobile->WearItem(pFirst, pItemData, false, false);
    pInstance->m_apStacks[iFirstCreated] = EquipmentStack::CanonicalCopy(pStack);
    if (pSecond && pSecond->m_iSlot == iSecondSlot) {
        pReplaced = pActor->GetEquippedArmorBySlot(iSecondSlot);
        if (pReplaced) {
            pInstance->m_apStacks[iSecondReplaced] = EquipmentStack::CanonicalCopy(pReplaced);
            EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
            if (pEnchanted && pReplaced->m_pObject == pEnchanted->m_pObject) {
                pInstance->m_pLastUsedEnchItem = EquipmentStack::CanonicalCopy(pEnchanted);
            }
        }
        ItemData* pSecondData = CreateItemData(pSecond);
        EquipmentStack* pSecondStack = pMobile->AddAndEquipItem(pSecond, pSecondData, 1);
        pMobile->WearItem(pSecond, pSecondData, false, false);
        pInstance->m_apStacks[iSecondCreated] = EquipmentStack::CanonicalCopy(pSecondStack);
    }
}

// Puts a remembered stack back on, if the actor can wear things now, makes the
// remembered enchanted item current again when this is it and nothing else has
// taken its place, and frees the stack.
inline void RestoreStack(MagicEffectInstance* pInstance, MobileActor* pMobile, EquipmentStack*& rpStack) {
    if (rpStack) {
        if (!pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()) {
            pMobile->WearItem(rpStack->m_pObject, rpStack->m_pItemData, false, true);
            if (pInstance->m_pLastUsedEnchItem && rpStack->m_pObject == pInstance->m_pLastUsedEnchItem->m_pObject) {
                EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
                if (!pEnchanted || !pEnchanted->m_pObject) {
                    MagicSourceCombo* pSpell = &pMobile->m_kCurrentSpell;
                    if (!pSpell || (pSpell->m_ucSourceType == 2
                                    && pSpell->m_pGeneric == (BaseObject*)((Object*)pInstance->m_pLastUsedEnchItem->m_pObject)->GetEnchantment())) {
                        pMobile->SetCurrentMagicFromEquipmentStack(pInstance->m_pLastUsedEnchItem);
                    }
                }
            }
        }
        delete rpStack;
        rpStack = 0;
    }
}

// NOT MATCHING YET (0x00465f80): one byte short. In the last-used armour block
// the original tests the stack field in memory and reads it again for the
// compare; ours keeps it in edx. Tried: the block through an inline taking the
// field by reference, both compare orders, a nested if, and the test through
// m_apStacks[3]. The third RestoreStack is written out because the inline
// budget runs out there (its delete becomes a call).
void RemoveBoundArmor(MagicEffectInstance* pInstance) {
    MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    if (!pInstance->m_apCreatedData[0]) return;
    pInstance->m_apCreatedData[0]->m_pObject->m_kObjectType.Get();
    int iType = pInstance->m_pTarget->m_pBaseObject->m_kObjectType.Get();
    if (iType != 0x41455243 && iType != 0x5F43504E) return;   // CREA, NPC_
    RemoveCreatedItem(pInstance, 0);
    RemoveCreatedItem(pInstance, 1);
    RestoreStack(pInstance, pMobile, pInstance->m_apStacks[2]);
    RestoreStack(pInstance, pMobile, pInstance->m_apStacks[3]);
    if (pInstance->m_pLastUsedWeapon) {
        if (!pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()) {
            pMobile->WearItem(pInstance->m_pLastUsedWeapon->m_pObject, pInstance->m_pLastUsedWeapon->m_pItemData, false, true);
            if (pInstance->m_pLastUsedEnchItem && pInstance->m_pLastUsedWeapon->m_pObject == pInstance->m_pLastUsedEnchItem->m_pObject) {
                EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
                if (!pEnchanted || !pEnchanted->m_pObject) {
                    MagicSourceCombo* pSpell = &pMobile->m_kCurrentSpell;
                    if (!pSpell || (pSpell->m_ucSourceType == 2
                                    && pSpell->m_pGeneric == (BaseObject*)((Object*)pInstance->m_pLastUsedEnchItem->m_pObject)->GetEnchantment())) {
                        pMobile->SetCurrentMagicFromEquipmentStack(pInstance->m_pLastUsedEnchItem);
                    }
                }
            }
        }
        delete pInstance->m_pLastUsedWeapon;
        pInstance->m_pLastUsedWeapon = 0;
    }
    if (pInstance->m_pLastUsedLight) {
        if (!pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()) {
            pMobile->WearItem(pInstance->m_pLastUsedLight->m_pObject, pInstance->m_pLastUsedLight->m_pItemData, false, true);
        }
        delete pInstance->m_pLastUsedLight;
        pInstance->m_pLastUsedLight = 0;
    }
    if (pInstance->m_pLastUsedArmor) {
        if (pInstance->m_pLastUsedEnchItem && pInstance->m_pLastUsedArmor->m_pObject == pInstance->m_pLastUsedEnchItem->m_pObject) {
            EquipmentStack* pEnchanted = &pMobile->m_kCurrentEnchantedItem;
            if (!pEnchanted || !pEnchanted->m_pObject) {
                MagicSourceCombo* pSpell = &pMobile->m_kCurrentSpell;
                if (!pSpell || (pSpell->m_ucSourceType == 2
                                && pSpell->m_pGeneric == (BaseObject*)((Object*)pInstance->m_pLastUsedEnchItem->m_pObject)->GetEnchantment())) {
                    pMobile->SetCurrentMagicFromEquipmentStack(pInstance->m_pLastUsedEnchItem);
                }
            }
        }
        delete pInstance->m_pLastUsedArmor;
        pInstance->m_pLastUsedArmor = 0;
    }
    if (pInstance->m_pLastUsedEnchItem) {
        delete pInstance->m_pLastUsedEnchItem;
        pInstance->m_pLastUsedEnchItem = 0;
    }
}
