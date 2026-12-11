// TES3::MobileActor: whether it could stand somewhere.
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/water_controller.h>

// NOT MATCHING YET (0x005287d0): the original keeps the true result in bl; ours
// returns constants (150 bytes against 156). Tried conditional expressions and
// assigning the result before each return.
bool MobileActor::CanStandAt(const NiPoint3* pPoint) {
    bool bResult = true;
    float fLevel = GetCurrentWaterLevel();
    float fLandHeight = 0.0f;
    float fTop = m_fHeight * 0.75f + pPoint->z;
    if (!g_pDataHandler->m_pCurrentInteriorCell && IsSwimmingDepthAt(this, pPoint)) {
        g_pDataHandler->GetLandHeightAtPosition(pPoint, &fLandHeight);
        if (fLandHeight > fLevel) return false;
    }
    if (fTop > fLevel) return false;
    return bResult;
}

const char* MobileActor::GetBaseObjectName() {
    return m_pReference->m_pBaseObject->GetObjectID();
}
