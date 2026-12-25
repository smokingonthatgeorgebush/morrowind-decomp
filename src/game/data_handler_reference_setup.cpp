// Getting a reference ready in a loaded cell.
#include <game/animation_data.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/object_type.h>
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>

// The lowest point of the interior references placed so far (their position
// less the bottom of their bounds). Working name.
extern float g_fInteriorLowestZ;   // 0x007b217c

void DataHandler::SetupReferenceInCell(Reference* pReference) {
    if (!pReference->m_spSceneNode) return;
    int iType = pReference->m_pBaseObject->m_kObjectType.Get();
    if (pReference->GetDisabled()) {
        pReference->m_spSceneNode->SetAppCulled(true);
        if (pReference->GetAttachedMobileObject() && (iType == OBJECT_TYPE_NPC || iType == OBJECT_TYPE_CREATURE)) {
            pReference->GetAttachedMobileObject()->EnterLeaveSimulation(false);
        }
    }
    if (iType != OBJECT_TYPE_LEVELED_CREATURE && m_pCurrentInteriorCell) {
        NiPoint3 kMin;
        NiPoint3* pMin = pReference->GetBoundingBoxMin(&kMin);
        if (pMin->x != NiPoint3::ZERO.x || pMin->y != NiPoint3::ZERO.y || pMin->z != NiPoint3::ZERO.z) {
            NiPoint3 kBottom;
            float fZ = pReference->m_kPosition.z - pReference->GetBoundingBoxMin(&kBottom)->z;
            if (fZ < g_fInteriorLowestZ) g_fInteriorLowestZ = fZ;
        }
    }
    if (pReference->GetAttachedAnimationData()) {
        pReference->GetAttachedAnimationData()->UpdateTextKeys(1);
    } else {
        pReference->m_spSceneNode->Update(0.0f, false, true);
    }
}
