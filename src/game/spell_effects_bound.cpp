// Ending the items a magic effect created, such as a bound weapon. Kept apart
// from the spell effect handlers, which call it without inlining it.
#include <game/actor.h>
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
