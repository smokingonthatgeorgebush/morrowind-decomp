// The summon effects: bringing the creature in and sending it away. Kept apart
// from TriggerSpellSummonEvent, which calls them without inlining them.
#include <game/actor.h>
#include <game/ai_config.h>
#include <game/ai_planner.h>
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/magic.h>
#include <game/mob_manager.h>
#include <game/mobile_place.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/shadow_manager.h>
#include <game/spell_effects.h>
#include <game/world_controller.h>

// How far from its master a summoned creature appears.
#define SUMMON_DISTANCE 132.6f

// Plays the conjuration sound at a reference, at the effects volume, after
// warning when the object is not a reference.
#define SUMMON_SOUND(pReference, pcInvalid) \
    if ((pReference) && (pReference)->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE) { \
        ReportWarning("SpellEffect adding sound 'conjuration hit' for invalid " pcInvalid "!"); \
    } \
    g_pDataHandler->AddSoundById("conjuration hit", (pReference), 0, \
        g_pWorldController->m_pAudioController->m_ucVolumeEffects * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, 0);

// Sets FirstTime, as the game's node viewer calls it, on the particle nodes of
// a model. Working name.
void SetParticlesFirstTime(NiAVObject* pObject);   // 0x006fb0b0

static inline bool CanShowEffects() {
    return g_pDataHandler && g_pDataHandler->m_pNonDynamicData && !g_pDataHandler->m_pNonDynamicData->IsSavingOrLoading();
}

// The creature appears near the target and follows it.
void SummonCreature(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iEffectIndex, const char* pcCreatureID) {   // 0x004664c0
    Cell* pCell = g_pDataHandler->GetCurrentCell();
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    PhysicalObject* pCreature = (PhysicalObject*)pData->ResolveObject(pcCreatureID);
    if (pCreature) {
        MobileActor* pMaster = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
        BaseObject* pMasterObject = pInstance->m_pTarget->m_pBaseObject;
        bool bPlaced = false;
        Reference* pSummon = new Reference;
        pMaster->GetReferencePosition();   // the result is not used
        NiPoint3 kOrientation;
        kOrientation = pMaster->m_pReference->m_kOrientation;
        pSummon->m_pBaseObject = pCreature;
        pSummon->GetSceneGraphNode();
        PhysicalObject* pBase = pSummon->m_pBaseObject;
        NiPoint3 kPosition;
        GetPlacePositionNear(&kPosition, pMaster, pBase, SUMMON_DISTANCE, 0);
        g_pDataHandler->m_pNonDynamicData->PlaceReference(pBase, &kPosition, &kOrientation, bPlaced, pSummon, pCell);
        pCell->InsertReference(pSummon);
        g_pDataHandler->AttachReferenceToCellRoots(pSummon, 0, pCell->GetOrCreatePickObjectsRoot(), 0);
        g_pWorldController->m_pMobManager->AddMob(pSummon);
        SetParticlesFirstTime(pSummon->m_spSceneNode);
        MobileActor* pMobile = (MobileActor*)pSummon->GetAttachedMobileObject();
        if (pMobile) {
            pMobile->EnterLeaveSimulation(true);
            AIFollowConfig* pFollow = new AIFollowConfig;
            pFollow->m_iType = AI_CONFIG_FOLLOW;
            pFollow->m_kDestination = NiPoint3::ZERO;
            pFollow->m_ucDuration = 0;
            pFollow->m_pCell = 0;
            pFollow->m_bReset = true;
            pFollow->m_pTarget = pMasterObject;
            pMobile->SetAIPackage(pFollow);
            if (pMobile->m_pAIPlanner) {
                pMobile->m_sGreetDuration = 0;
                pMobile->m_pAIPlanner->m_pCurrentPackageConfig = pFollow;
            }
        }
        pInstance->m_apCreatedData[0] = new EquipmentStack;
        pInstance->m_apCreatedData[0]->m_pObject = pSummon;
        pInstance->m_apCreatedData[0]->m_pItemData = 0;
        if (CanShowEffects()) {
            if (g_pVFXSummonStart) PlaySpellVFX(pSource, 1.0f, kPosition, pSummon, 0, g_pVFXSummonStart, iEffectIndex, 0);
            SUMMON_SOUND(pSummon, "creature");
        }
    }
}

// The creature is hidden, taken out of the simulation and deleted.
void UnsummonCreature(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iEffectIndex) {   // 0x00466760
    if (pInstance->m_apCreatedData[0]) {
        if (pInstance->m_apCreatedData[0]->m_pObject) {
            if (CanShowEffects()) {
                if (g_pVFXSummonEnd) {
                    PlaySpellVFX(pSource, 1.0f, ((Reference*)pInstance->m_apCreatedData[0]->m_pObject)->GetPlacement()->m_kPosition, 0, 0,
                                 g_pVFXSummonEnd, iEffectIndex, 0);
                }
                SUMMON_SOUND((Reference*)pInstance->m_apCreatedData[0]->m_pObject, "target");
            }
            Reference* pSummon = (Reference*)pInstance->m_apCreatedData[0]->m_pObject;
            MobileActor* pMobile = (MobileActor*)pSummon->GetAttachedMobileObject();
            pSummon->SetObjectModified(true);
            pSummon->SetDisabled(true);
            pSummon->DetachDynamicLightFromAffectedNodes();
            pMobile->EnterLeaveSimulation(false);
            if (pSummon->m_pBaseObject->GetSound()) g_pDataHandler->RemoveSound(pSummon->m_pBaseObject->GetSound(), pSummon);
            if (pSummon->GetSceneGraphNode() && !pSummon->GetSceneGraphNode()->GetAppCulled()) pSummon->GetSceneGraphNode()->SetAppCulled(true);
            g_pWorldController->m_pMobManager->RemoveMob(pSummon);
            Actor* pActor = (Actor*)pSummon->m_pBaseObject;
            pActor->SetAIPackage(0, 0);
            pActor->SetDeleted(true);
            pSummon->SetDeleted(true);
            ((MobileActor*)pSummon->GetAttachedMobileObject())->SetCorpseHourstamp(0.1f);
        }
        delete pInstance->m_apCreatedData[0];
        pInstance->m_apCreatedData[0] = 0;
    }
    if (g_pWorldController->m_pShadowManager) g_pWorldController->m_pShadowManager->m_bRefresh = true;
}
