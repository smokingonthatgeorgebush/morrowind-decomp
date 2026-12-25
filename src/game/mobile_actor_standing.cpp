// TES3::MobileActor: whether it could swim somewhere, and drifting up and down
// in water and air.
#include <game/actor.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/water_controller.h>

// Whether three quarters of the actor would be under water there; not over land
// that is above the surface.
bool MobileActor::CanSwimAt(const NiPoint3* pPoint) {   // 0x005287d0
    bool bResult = true;
    float fLevel = GetCurrentWaterLevel();
    float fLandHeight = 0.0f;
    float fTop = GetHeight() * 0.75f + pPoint->z;
    if (!g_pDataHandler->m_pCurrentInteriorCell && IsSwimmingDepthAt(this, pPoint)) {
        g_pDataHandler->GetLandHeightAtPosition(pPoint, &fLandHeight);
        if (fLandHeight > fLevel) bResult = false;
    }
    if (bResult && fTop > fLevel) bResult = false;
    return bResult;
}

// Half the time, moves the destination of a creature that only swims up to 63
// units, mostly down.
static inline void DriftInWater(MobileActor* pActor) {
    if (((Actor*)pActor->m_pReference->m_pBaseObject)->CanSwim() && !((Actor*)pActor->m_pReference->m_pBaseObject)->CanWalk()
        && !((Actor*)pActor->m_pReference->m_pBaseObject)->CanFly() && TES3_Rand(0) % 100 <= 50) {
        float fDrift = (float)(TES3_Rand(0) % 64);
        if (TES3_Rand(0) % 100 > 25) fDrift = -fDrift;
        NiPoint3 kPoint;
        kPoint = pActor->m_kActionData.m_kWalkDestination;
        kPoint.z += fDrift;
        if (pActor->CanSwimAt(&kPoint)) pActor->m_kActionData.m_kWalkDestination.z += fDrift;
    }
}

void MobileActor::DriftWhileSwimming() {   // 0x00528870
    DriftInWater(this);
}

// The same for one that flies: down when it is more than 512 units (and a bit)
// above the land, else up. Indoors a quarter of the moves go down.
void MobileActor::DriftWhileFlying() {   // 0x00528c10
    if (((Actor*)m_pReference->m_pBaseObject)->CanFly() && GetMovementBit(13) && TES3_Rand(0) % 100 <= 50) {
        float fDrift = (float)(TES3_Rand(0) % 64);
        int iRoll = TES3_Rand(0) % 100;
        NiPoint3 kPoint;
        kPoint = m_kActionData.m_kWalkDestination;
        if (!g_pDataHandler->m_pCurrentInteriorCell) {
            float fCeiling = 0.0f;
            g_pDataHandler->GetLandHeightAtPosition(&kPoint, &fCeiling);
            fCeiling = (fDrift + 512.0f) + fCeiling;
            if (kPoint.z >= fCeiling) fDrift = -fDrift;
        } else if (iRoll < 25) {
            fDrift = -fDrift;
        }
        kPoint.z += fDrift;
        if (CanFlyAt(&kPoint)) m_kActionData.m_kWalkDestination.z += fDrift;
    }
}

void MobileActor::ChooseRandomDestination() {   // 0x00528d30
    AIPackage* pPackage = m_pAIPlanner->GetActivePackage();
    if (pPackage && pPackage->m_iPackageType != AI_PACKAGE_NONE) {
        pPackage->ChooseRandomTarget();
        return;
    }
    int iOffsetX = TES3_Rand(0) % 512;
    int iOffsetY = TES3_Rand(0) % 512;
    int iRoll = TES3_Rand(0) % 100;
    if (iRoll < 25) {
        iOffsetX = -iOffsetX;
    } else if (iRoll < 50) {
        iOffsetY = -iOffsetY;
    } else if (iRoll < 75) {
        iOffsetX = -iOffsetX;
        iOffsetY = -iOffsetY;
    }
    m_kActionData.m_kWalkDestination.x += iOffsetX;
    m_kActionData.m_kWalkDestination.y += iOffsetY;
    DriftInWater(this);
    DriftWhileFlying();
}

const char* MobileActor::GetBaseObjectName() {
    return m_pReference->m_pBaseObject->GetObjectID();
}
