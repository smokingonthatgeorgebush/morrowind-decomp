// The Vampirism effect.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <typeinfo.h>
#include <game/animation_data.h>
#include <game/body_part_manager.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/spell_effects.h>
#include <game/world_controller.h>

void UpdateInventoryCharacterImage(int iForce);   // 0x005cd2a0

// Gives the actor the vampire head of its race and sex, and its own head back
// when the effect ends.
void SpellEffectVampirism(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex) {   // 0x00464280
    int iChange = 0;
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true,
                     (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1,
                     &iChange, typeid(int), EFFECT_ATTRIBUTE_RESIST_COMMON_DISEASE, 0);
    if (iChange) {
        if (pInstance->m_pTarget->GetAttachedMobileObject()
            && ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->IsDyingOrDeadAnim()) return;
        Actor* pActor = ((Actor*)pInstance->m_pTarget->m_pBaseObject)->GetBaseActor();
        const char* pcRaceID = pActor->GetRace()->m_szID;
        bool bMale = !pActor->IsFemale();
        char acHeadID[128] = {0};
        if (iChange > 0) {
            // The head's ID ends in its number, which is kept for later.
            MobileNPC* pMobile = (MobileNPC*)pInstance->m_pTarget->GetAttachedMobileObject();
            NPCInstance* pNPC = (NPCInstance*)pMobile->m_pNPCInstance;
            const char* pcHeadID = pNPC->m_pNPC->GetHeadID();
            pInstance->m_iHeadNumber = atoi(pcHeadID + strlen(pcHeadID) - 2);
            ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->SetVampire(true);
        } else {
            ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->SetVampire(false);
        }
        sprintf(acHeadID, "B_%c_%s_%c_Head_%02d", iChange > 0 ? 'V' : 'N', pcRaceID, bMale ? 'M' : 'F', iChange > 0 ? 1 : pInstance->m_iHeadNumber);
        BodyPartManager* pBodyParts = (BodyPartManager*)pInstance->m_pTarget->GetAttachedBodyPartManager();
        if (pBodyParts) {
            bool bFirstPerson = _stricmp(pInstance->m_pTarget->GetObjectID(), "Player1stPerson") == 0;
            pBodyParts->SetBodyPartByIdForItem(pInstance->m_pTarget->m_pBaseObject, BODY_PART_HEAD, acHeadID, bFirstPerson);
            pBodyParts->UpdateForReference(pInstance->m_pTarget);
            pInstance->m_pTarget->GetAttachedAnimationData()->SetHeadNode(pBodyParts->GetActiveBodyPartBaseNode(BODY_LAYER_BASE, BODY_PART_HEAD));
        }
        if (pInstance->m_pTarget == g_pWorldController->GetMobilePlayer()->m_pReference) UpdateInventoryCharacterImage(0);
    }
}
