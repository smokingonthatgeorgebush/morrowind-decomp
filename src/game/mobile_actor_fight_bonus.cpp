// TES3::MobileActor: what makes it readier to fight someone.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/world_controller.h>

float __cdecl GetDistance(const NiPoint3* pFrom, const NiPoint3* pTo);   // 0x0053ad70

// For someone who reports crimes: its alarm plus a tenth of the player's
// bounty, from the crime threshold on and when it comes to 100 or more. It has
// to be able to see the player.
float MobileActor::GetFightBonusForBounty(MobileActor* pTarget) {   // 0x00531870
    if (m_cActorType && IsNotKnockedDownOrOut() && !GetFlagWerewolf()) {
        float fAlarm = (float)m_iAlarm;
        if (fAlarm != 0.0f && GetBaseSlot164() && pTarget == g_pWorldController->GetMobilePlayer()
            && pTarget->IsNotKnockedDownOrOut() && !pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY]
            && pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON] < 75) {
            int iBounty = g_pWorldController->GetMobilePlayer()->m_pBounty->GetValueByName("bounty");
            if (iBounty && !g_pWorldController->GetMobilePlayer()->m_bBountySuspended
                && iBounty >= g_pWorldController->GetGameSettingValue(GMST_iCrimeThreshold)) {
                float fBonus = (float)iBounty * 0.1f + fAlarm;
                if (fBonus >= 100.0f) return fBonus;
            }
        }
    }
    return 0.0f;
}

// 100 against a stranger fighting close by, for an actor who has nothing better
// to do than wander.
float MobileActor::GetFightBonusForNearbyFight(MobileActor* pTarget) {   // 0x00531d70
    float fBonus = 0.0f;
    if (GetFlagInCombat() || m_cReturnStage || pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY]
        || pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON] >= 75) {
        return 0.0f;
    }
    if (m_pAIPlanner) {
        AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
        if (pPackage && !pPackage->m_bDone) {
            if (pPackage->m_iPackageType != AI_PACKAGE_WANDER) return 0.0f;
            if (!pPackage->m_iDistance && (short)m_pAIPlanner->m_iNextOpenPackageIndex == 1) return 0.0f;
        }
        if (pTarget->GetFlagInCombat() && GetDistance(GetReferencePosition(), pTarget->GetReferencePosition()) < 640.0f
            && !pTarget->GetFriendlyActorList()->Contains(this) && !pTarget->GetTargetActorList()->Contains(this)) {
            fBonus = 100.0f;
        }
    }
    return fBonus;
}
