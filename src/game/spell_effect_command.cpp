// Command Creature and Command Humanoid, the detect effects and the bound
// armour effects.
#include <string.h>
#include <typeinfo.h>
#include <game/actor.h>
#include <game/game_setting.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/spell_effects.h>
#include <game/ui.h>
#include <game/world_controller.h>

// The target follows the caster while the magnitude is at least its level.
// The player can't be commanded, nor an actor of the other kind.
void TriggerCommandEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex,
                         int iActorType) {
    MobileActor* pTarget = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    if ((unsigned char)pTarget->m_cActorType != iActorType || pTarget == g_pWorldController->GetMobilePlayer()) {
        pInstance->m_iState = MAGIC_EFFECT_STATE_RETIRED;
        return;
    }
    int iMagnitude = 0;
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, true,
                     (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1,
                     &iMagnitude, typeid(int), NO_RESIST_ATTRIBUTE, 0);
    if (iMagnitude > 0) {
        if (iActorType == 0) {
            MobileCreature* pCreature = (MobileCreature*)pInstance->m_pTarget->GetAttachedMobileObject();
            if (iMagnitude >= pCreature->m_pCreatureInstance->GetLevel()) BeginCommand(pSource, pInstance);
            else pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
        } else {
            MobileNPC* pNPC = (MobileNPC*)pInstance->m_pTarget->GetAttachedMobileObject();
            if (iMagnitude >= pNPC->m_pNPCInstance->GetLevel()) BeginCommand(pSource, pInstance);
            else pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
        }
    } else if (iMagnitude < 0) {
        EndCommand(pSource, pInstance);
    }
}

// A detect effect on the player shows what it finds on the map; on anyone
// else it ends at once. The markers are refreshed every
// fMagicDetectRefreshRate seconds, and right away while the magnitude moves.
void TriggerDetectEvent(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iMagnitude, int iObjectType,
                        int iEffectIndex) {
    MobileActor* pTarget = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
    if (iMagnitude > 0) {
        if (pTarget != g_pWorldController->GetMobilePlayer()) pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
        else pSource->m_afDetectTimers[iEffectIndex] = 0.0f;
    }
    if (iMagnitude && pInstance->m_iState != MAGIC_EFFECT_STATE_ENDING) {
        int iDistance = 0;
        switch (iObjectType) {
        case 'HCNE':
            iDistance = g_pWorldController->GetMobilePlayer()->m_iDetectEnchantmentDistance;
            break;
        case 'KCOL':
            iDistance = g_pWorldController->GetMobilePlayer()->m_iDetectKeyDistance;
            break;
        case 'AERC':
        case '_CPN':
            iDistance = g_pWorldController->GetMobilePlayer()->m_iDetectAnimalDistance;
            break;
        }
        g_pWorldController->GetMobilePlayer()->SetDetectionDistance(iObjectType, iDistance + iMagnitude);
    }
    if (pInstance->m_iState != MAGIC_EFFECT_STATE_ENDING) {
        pSource->m_afDetectTimers[iEffectIndex] += g_pWorldController->m_fDeltaTime;
        if (iMagnitude || g_pWorldController->GetFloatGameSetting(GMST_fMagicDetectRefreshRate) <= pSource->m_afDetectTimers[iEffectIndex]) {
            UI_UpdateMapAndMultiMenus(iObjectType);
            pSource->m_afDetectTimers[iEffectIndex] = 0.0f;
        }
    } else {
        UI_UpdateMapAndMultiMenus(iObjectType);
    }
}

// Arguments go right to left: the target is asked for before the player, which
// a plain comparison does the other way round.
static inline bool Same(MobileObject* pPlayer, MobileObject* pMobile) {
    return pMobile == pPlayer;
}
static inline bool IsPlayer(Reference* pReference) {
    return Same(g_pWorldController->GetMobilePlayer(), pReference->GetAttachedMobileObject());
}

// A beast race can't wear a bound helm or bound boots: the effect ends, and
// the player is told why.
void TriggerSpellBoundArmorEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                                 int iEffectIndex, const char* pcItemID, const char* pcPairedItemID) {
    int iChange = 0;
    SpellEffectEvent(pSource, fDeltaTime, pInstance, iEffectIndex, false,
                     (g_auiEffectFlags[pSource->m_kSourceCombo.GetSourceEffects()[iEffectIndex].m_sEffectID] >> 12) & 1,
                     &iChange, typeid(int), NO_RESIST_ATTRIBUTE, 0);
    if (iChange < 0) {
        MobileActor* pTarget = (MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject();
        if (pTarget
            && ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->GetActorBase()
            && ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->GetActorBase()->GetRace()
            && ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->GetActorBase()->GetRace()->GetBeast()) {
            bool bHelm = strcmp(pcItemID, (const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicBoundHelmID)) == 0;
            bool bBoots = strcmp(pcItemID, (const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicBoundBootsID)) == 0;
            if (bHelm || bBoots) {
                pInstance->m_iState = MAGIC_EFFECT_STATE_ENDING;
                if (IsPlayer(pInstance->m_pTarget)) {
                    if (bHelm) UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage13), 0, true);
                    if (bBoots) UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage14), 0, true);
                }
                return;
            }
        }
        SwapBoundArmor(pInstance, pcItemID, pcPairedItemID);
    } else if (iChange > 0) {
        RemoveBoundArmor(pInstance);
        if (pInstance->m_pTarget->GetAttachedMobileObject()
            && !IsPlayer(pInstance->m_pTarget)
            && ((MobileActor*)pInstance->m_pTarget->GetAttachedMobileObject())->IsDyingOrDeadAnim()) {
            pInstance->m_pTarget->m_pBaseObject->ReloadModel();
        }
    }
}
