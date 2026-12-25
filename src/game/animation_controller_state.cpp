// ActorAnimationController: resetting, facing and playback speed.
#include <game/actor_animation_controller.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiRefObject.h>

static inline void Release(void*& pObject) {
    if (pObject) {
        ((NiRefObject*)pObject)->DecRefCount();
        pObject = 0;
    }
}

void ActorAnimationController::Reset() {
    m_pMobileActor = 0;
    m_kRotation = g_kIdentityMatrix;
    m_kUnknown70 = g_kIdentityMatrix;
    m_ucUseAnimationDelta = 1;
    Release(m_pVertexColorProperty);
    Release(m_pAlphaProperty);
    Release(*(void**)&m_pMaterialProperty);
    m_iUnknownA0 = 0;
    m_iPlaybackType = 0;
    m_fAttachTiming = 0.0f;
    m_bTurning = false;
    m_iUnknown9C = 0;
    m_ucUnknown98 = 0xFF;
    m_ucUnknown99 = 0xFF;
    *(unsigned char*)&m_cAnimGroupUnknown = 0xFF;
    m_fAttackFollowTiming = -1.0f;
}

void ActorAnimationController::RefreshAnimationData() {
    m_pAnimationData = m_pMobileActor->GetAnimationAttachment();
}

void ActorAnimationController::StopTurning() {
    if (m_bTurning && m_pMobileActor && m_pMobileActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READY
        && m_pMobileActor->m_kActionData.m_ucAnimGroupCurrentAction <= 8) {
        m_pMobileActor->m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_IDLE;
        m_pMobileActor->m_kActionData.m_ucAnimGroupCurrentAction = 0xFF;
    }
    m_bTurning = false;
    m_ucUnknown99 = -1;
}

// NOT MATCHING YET (0x0053e160): the inlined active-actor test keeps its bool
// in al; ours spills it to the stack. Helper functions with early returns and
// a conditional expression were tried (54 to 57 bytes against 55).
void ActorAnimationController::UpdateSounds() {
    m_pAnimationData->UpdateTextKeys(0);
    bool bActive = m_pMobileActor->GetActorBit(2);
    if (bActive && m_pMobileActor->m_pReference) {
        bool bDisabled = (m_pMobileActor->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    if (bActive) m_pMobileActor->UpdateLighting();
}

void ActorAnimationController::SetApproachSpeed(float fDistance) {
    if (m_pMobileActor->GetMovementBit(9)) return;
    if (m_fSpeedMultiplier < 1.0f) m_fSpeedMultiplier = 1.0f;
    float fScale = 1.0f;
    if (m_fSpeedMultiplier > 2.0f) fScale = 0.5f;
    if (fDistance > 64.0f && fDistance < 512.0f) {
        m_fSpeedMultiplier = (fDistance * 0.015625f + 2.0f) * fScale * 0.1f;
        if (m_fSpeedMultiplier > 1.0f) m_fSpeedMultiplier = 1.0f;
        if (m_fSpeedMultiplier < 0.7f) m_fSpeedMultiplier = 0.7f;
    }
}

NiPoint3* ActorAnimationController::GetMovementDelta(NiPoint3* pResult) {
    if (!m_ucUseAnimationDelta) {
        *pResult = NiPoint3::ZERO;
        return pResult;
    }
    return m_pAnimationData->FUN_00470400(pResult, 1, 1);
}

void ActorAnimationController::FaceActor(MobileActor* pTarget, bool bAway) {
    if (pTarget) {
        float fFacing = GetFacingTo(pTarget->GetReferencePosition());
        if (bAway) fFacing = -fFacing;
        if (m_pMobileActor) m_pMobileActor->MobileActor::SetFacing(fFacing);
    }
}

void ActorAnimationController::FacePoint(NiPoint3* pPoint, bool bAway) {
    float fFacing = GetFacingTo(pPoint);
    if (bAway) fFacing = -fFacing;
    if (m_pMobileActor) m_pMobileActor->MobileActor::SetFacing(fFacing);
}
