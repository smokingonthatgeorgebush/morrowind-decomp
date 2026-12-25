// TES3::MobileActor: who can be fought.
#include <game/actor.h>
#include <game/combat_session.h>
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/world_controller.h>

// Whether the target can be attacked at all: alive, about, seen (when that is
// asked for) and somewhere this actor can get to or strike at.
bool MobileActor::IsValidCombatTarget(MobileActor* pTarget, bool bMustDetect) {   // 0x005588f0
    if (!pTarget || pTarget->IsDyingOrDeadAnim() || !pTarget->IsActiveInline() || pTarget == this) return false;
    if (bMustDetect
        && (pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_INVISIBILITY] > 0 || pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_CHAMELEON] > 0)
        && !g_pWorldController->m_pMobManager->m_pProcessManager->RollDetection(this, pTarget, 0)) return false;
    NiPoint3 kPosition = *pTarget->GetReferencePosition();
    if (IsPureSwimmer()) {
        if (!pTarget->GetBasePositionIsUnderwater()) return false;
        if (!CanSwimAt(&kPosition)) return false;
    }
    if (CanReachActor(this, pTarget, 0.0f)) return true;
    if (IsPureFlyer() && pTarget->IsUnderwater(64.0f)) return false;
    if (IsPureWalker() && pTarget->GetMovementSwimming()) return false;
    if (!((Actor*)m_pReference->m_pBaseObject)->CanFly() && pTarget->GetMovementBit(13)) {
        float fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
        float fReach = GetAttackReach();
        if (fReach < fCombatDistance) fReach = fReach * fCombatDistance;
        if (GetReferencePosition()->z + fReach < kPosition.z && !g_pDataHandler->m_pCurrentInteriorCell) {
            float fLandHeight = 0.0f;
            g_pDataHandler->GetLandHeightAtPosition(&kPosition, &fLandHeight);
            if (kPosition.z - fLandHeight > fReach) return false;
        }
    }
    if (((Actor*)m_pReference->m_pBaseObject)->CanWalk() && !GetMovementBit(13) && !GetMovementSwimming()) {
        if (!(GetDistanceToActorBounds(this, pTarget, false) > 0.0f)) return false;
        if (!CanWalkAt(&kPosition)) return false;
    }
    return true;
}
