// TES3::AIPackage: setting up a package.
#include <float.h>
#include <game/ai_package.h>
#include <game/mobile.h>
#include <game/reference.h>

// MobileActor::IsActive, inlined here by the original.
static inline bool IsActorActive(MobileActor* pMobile) {
    bool bActive = (pMobile->m_uiActorFlags >> 2) & 1;
    if (bActive && pMobile->m_pReference) {
        bool bDisabled = (pMobile->m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

void AIPackage::SetStartPosition(NiPoint3* pPosition) {
    if (!m_pStartPosition) m_pStartPosition = new NiPoint3;
    if (pPosition->x == NiPoint3::ZERO.x && pPosition->y == NiPoint3::ZERO.y
        && pPosition->z == NiPoint3::ZERO.z) {
        pPosition->x = FLT_MAX;
    }
    *m_pStartPosition = *pPosition;
}

void AIPackageWander::SetIdleChance(unsigned char ucIdle, signed char cChance) {
    if (ucIdle >= 1 && ucIdle <= 8) {
        int i = ucIdle - 1;
        m_aIdles[i].m_ucIdle = ucIdle;
        m_aIdles[i].m_iChance = cChance;
    }
}

void AIPackageEscort::SetTargetFromObject(PhysicalObject* pObject) {
    m_pTargetActor = (MobileActor*)pObject->GetMobile();
    if (m_pTargetActor) {
        m_pTargetActor->AddFriendlyActor(m_pOwningActor);
    } else {
        m_bDone = true;
    }
}

// NOT MATCHING YET (0x005356e0): the inlined active test. The original keeps
// the flag in cl and tests it again after the reference check; ours spills it
// and branches early (as in AIPackage::SetTargetActorAsFriendIfActive).
void AIPackageFollow::SetTargetFromObjectIfActive(PhysicalObject* pObject) {
    m_pTargetActor = (MobileActor*)pObject->GetMobile();
    if (m_pTargetActor && IsActorActive(m_pTargetActor)) {
        m_pTargetActor->AddFriendlyActor(m_pOwningActor);
    } else {
        m_bDone = true;
    }
}

void AIPackageFollow::SetStayPoint(const NiPoint3* pPoint) {
    // FLT_MAX in x means no stay point.
    m_kStayPoint = NiPoint3::ZERO;
    m_kStayPoint.x = FLT_MAX;
    if (pPoint && *(const int*)&pPoint->x != 0x7F7FFFFF) m_kStayPoint = *pPoint;
}

void AIPackageFollow::SetDestinationCell(Cell* pCell) {
    if (pCell) m_pDestinationCell = pCell;
}
