// Ending a bound weapon. Kept apart from RemoveCreatedItem, which it calls
// rather than inlining.
#include <game/actor.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/object_type.h>

void UI_SetMultiFillBar(int i1, int i2, float f1, float f2, float f3);   // 0x005f5410

// Takes the bound weapon away. The weapon held before comes back only if the
// actor still holds the bound one (or nothing); the shield and the light come
// back if nothing took their place.
void RemoveBoundWeapon(MagicEffectInstance* pInstance) {
    MobileActor* pMobile = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    int iType = pInstance->m_pTarget->m_pBaseObject->m_kObjectType.Get();
    if (iType != OBJECT_TYPE_CREATURE && iType != OBJECT_TYPE_NPC) return;
    Actor* pActor = (Actor*)pInstance->m_pTarget->m_pBaseObject;
    EquipmentStack* pReadied = pMobile->m_pReadiedWeapon;
    bool bHoldsBound = false;
    if (pInstance->m_apCreatedData[0]) {
        if (pReadied && pReadied->m_pObject == pInstance->m_apCreatedData[0]->m_pObject)
            bHoldsBound = true;
        else
            bHoldsBound = false;
    }
    RemoveCreatedItem(pInstance, 0);
    if (pInstance->m_pLastUsedWeapon) {
        if (!pReadied || bHoldsBound) {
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
            if (pInstance->m_pLastUsedEnchItem) {
                delete pInstance->m_pLastUsedEnchItem;
                pInstance->m_pLastUsedEnchItem = 0;
            }
            if (pMobile == g_pWorldController->GetMobilePlayer() && !g_pWorldController->GetMobilePlayer()->IsDyingOrDeadAnim()
                && g_pWorldController->GetMobilePlayer()->IsNotKnockedDownOrOut()) {
                ((MobilePlayer*)pMobile)->SetWeaponReady();
            }
        }
        delete pInstance->m_pLastUsedWeapon;
        pInstance->m_pLastUsedWeapon = 0;
    }
    if (pInstance->m_pLastUsedShield) {
        if (!pActor->GetEquippedArmorBySlot(8) && !pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()) {
            pMobile->WearItem(pInstance->m_pLastUsedShield->m_pObject, pInstance->m_pLastUsedShield->m_pItemData, false, true);
        }
        delete pInstance->m_pLastUsedShield;
        pInstance->m_pLastUsedShield = 0;
    }
    if (pInstance->m_pLastUsedLight) {
        if (!pActor->GetEquippedLight() && !pMobile->IsDyingOrDeadAnim() && pMobile->IsNotKnockedDownOrOut()) {
            pMobile->WearItem(pInstance->m_pLastUsedLight->m_pObject, pInstance->m_pLastUsedLight->m_pItemData, false, true);
        }
        delete pInstance->m_pLastUsedLight;
        pInstance->m_pLastUsedLight = 0;
    }
    if (!pMobile->m_pReadiedWeapon && pMobile == g_pWorldController->GetMobilePlayer()) {
        UI_SetCurrentMagicIcon(0);
        UI_SetMultiFillBar(1, 1, 1.0f, 0.5f, 0.5f);
    }
}
