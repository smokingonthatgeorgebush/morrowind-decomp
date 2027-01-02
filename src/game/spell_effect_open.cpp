// The Open effect.
#include <game/actor.h>
#include <game/audio_controller.h>
#include <game/crime_event.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/faction.h>
#include <game/game.h>
#include <game/global_variable.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/spell_effects.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// Whether the effect is applied once and not every frame.
#define APPLIED_ONCE ((g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1)

static inline int ObjectType(BaseObject* pObject) { return pObject->m_kObjectType.Get(); }

// Whose something is: an NPC or a faction.
static inline int GetOwnerType(ItemData* pItemData) { return ((BaseObject*)pItemData->m_pOwner)->m_kObjectType.Get(); }

static inline ProcessManager* GetProcessManager(MobManager* pMobManager) { return pMobManager->m_pProcessManager; }

static inline BaseObject* GetBaseNPC(NPCInstance* pInstance) { return (BaseObject*)pInstance->m_pNPC; }

// Unlocks a door or a container up to a level of the magnitude. What
// belongs to someone else and is not the player's to use makes it trespassing.
void SpellEffectOpen(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex) {   // 0x0045fb40
    int iLevel = 0;
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true, APPLIED_ONCE, &iLevel, typeid(int), NO_RESIST_ATTRIBUTE, 0);
    if (iLevel <= 0) return;
    if (ObjectType(pInstance->m_pTarget->m_pBaseObject) != OBJECT_TYPE_DOOR
        && ObjectType(pInstance->m_pTarget->m_pBaseObject) != OBJECT_TYPE_CONTAINER) {
        return;
    }
    if (ObjectType(pInstance->m_pTarget->m_pBaseObject) == OBJECT_TYPE_CONTAINER
        && ((Actor*)pInstance->m_pTarget->m_pBaseObject)->IsOrganic()) {
        return;
    }
    LockData* pLock = (LockData*)pInstance->m_pTarget->GetAttachedLockData();
    if (!pLock) return;
    ItemData* pItemData = pInstance->m_pTarget->GetAttachedItemData();
    if (pItemData && pItemData->m_pOwner) {
        NPCInstance* pPlayerBase = (NPCInstance*)g_pWorldController->GetMobilePlayer()->GetActorBase();
        bool bTrespass = false;
        if (GetOwnerType(pItemData) == OBJECT_TYPE_NPC
            && pItemData->m_pOwner != GetBaseNPC(pPlayerBase)) {
            GlobalVariable* pPermission = (GlobalVariable*)pItemData->m_pRequirement;
            if (!pPermission || pPermission->m_fValue == 0.0f) bTrespass = true;
        } else if (GetOwnerType(pItemData) == OBJECT_TYPE_FACTION) {
            Faction* pFaction = (Faction*)pItemData->m_pOwner;
            if (!pFaction || !pFaction->GetPlayerJoined() || (int)pItemData->m_pRequirement > pFaction->GetEffectivePlayerRank()) {
                bTrespass = true;
            }
        }
        if (bTrespass) {
            MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
            CrimeEvent kCrime;
            kCrime.m_pCriminal = pPlayer;
            kCrime.m_fTimestamp = (float)timeGetTime();
            kCrime.m_iType = CRIME_TYPE_TRESPASS;
            *(NiPoint3*)kCrime.m_afPosition = *pPlayer->GetReferencePosition();
            kCrime.m_strBountyKey = "trespass";
            kCrime.m_pVictim = pPlayer;
            if (GetOwnerType(pItemData) == OBJECT_TYPE_FACTION) {
                kCrime.m_pVictimFaction = (Faction*)pItemData->m_pOwner;
            } else if (pItemData->m_pOwner) {
                kCrime.m_pVictimFaction = ((Object*)pItemData->m_pOwner)->GetFaction();
            }
            if (GetProcessManager(g_pWorldController->m_pMobManager)->DetectPresence(kCrime.m_pCriminal, true)) {
                GetProcessManager(g_pWorldController->m_pMobManager)->CheckAlarmRadius(kCrime.m_pVictim, kCrime.m_pWitnesses);
            }
            if (kCrime.m_pWitnesses->m_uiCount) AsStdList(pPlayer->m_kCommittedCrimes).push_back(kCrime);
        }
    }
    if ((pLock->m_iLocked & 1) && iLevel >= pLock->m_iLevel) {
        pLock->m_iLocked &= ~1;
        pInstance->m_pTarget->SetObjectModified(true);
        if (pInstance->m_pTarget && ObjectType(pInstance->m_pTarget) != OBJECT_TYPE_REFERENCE) {
            ReportWarning("SpellEffect adding sound 'Open Lock' for invalid target!");
        }
        g_pDataHandler->AddSoundById("Open Lock", pInstance->m_pTarget, 0,
            g_pWorldController->m_pAudioController->m_ucVolumeEffects * g_pWorldController->m_pAudioController->m_ucVolumeMaster / 250, 1.0f, 0);
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicOpenSuccess), 0, true);
        g_pGame->ClearTarget();
    }
}
