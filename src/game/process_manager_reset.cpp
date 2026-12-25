// TES3::ProcessManager: an actor back where its plugin places it.
#include <float.h>
#include <game/actor_animation_controller.h>
#include <game/cell.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/reference.h>

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

// The position is read from the plugin into a reference made for that.
void ProcessManager::ResetActor(MobileActor* pActor) {   // 0x00570f40
    Reference* pOriginal = 0;
    if (!pActor || !pActor->IsActiveInline()) return;
    pOriginal = new Reference;
    NiPoint3 kPosition = NiPoint3::ZERO;
    Reference* pReference = pActor->m_pReference;
    pOriginal->SetFlag100((pReference->m_uiObjectFlags >> 8) & 1);
    pOriginal->m_uiSourceID = pReference->m_uiSourceID;
    pOriginal->m_uiTargetID = pReference->m_uiTargetID;
    Cell* pCell = pReference->GetCell();
    unsigned int uiReferenceID = pReference->m_uiTargetID;
    if (!pCell->ReadOriginalReference(pReference->GetSourceMod(), pOriginal, uiReferenceID)) kPosition = NiPoint3::ZERO;
    else kPosition = pOriginal->m_kPosition;
    if (!IsSamePoint(kPosition, NiPoint3::ZERO) && kPosition.x != FLT_MAX) {
        pActor->GetAnimationController()->StopTurning();
        pActor->m_kActionData.m_kHomePosition = kPosition;
        if (!pActor->GetActorBit(9)) pActor->SetInstantVelocity(NiPoint3::ZERO);
        pActor->ClearMovementFlags();
        pActor->SetPosition((float*)&kPosition);
    }
    delete pOriginal;
}
