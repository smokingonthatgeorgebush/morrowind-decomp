// TES3::MobileObject: the exterior cell it is in, resetting its state and moving
// it between cells. Function names are working names.
#include <float.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

void MobileObject::GetCellCoordinates(int* piX, int* piY) {
    *piX = m_sCellX;
    *piY = m_sCellY;
}

void MobileObject::SetCell(Cell* pCell) {   // 0x0055ff20
    if (g_pDataHandler->m_pCurrentInteriorCell) {
        if (!pCell) {
            return;
        }
    } else if (!pCell) {
        pCell = g_pDataHandler->m_pNonDynamicData->GetCellByGrid(m_sCellX, m_sCellY);
    }
    if (pCell) {
        if (m_pReference && m_pReference->m_spSceneNode) {
            if (g_pDataHandler->IsCellInMemory(pCell, false)) {
                NiNode* pNode = m_pReference->m_spSceneNode;
                pCell->GetOrCreatePickObjectsRoot()->AttachChild(pNode, true);
            } else {
                m_pReference->ResetVisualNode(false);
            }
        }
        pCell->AddReference(m_pReference);
    }
    SetActorFlag40(true);
}

void MobileObject::Initialize() {   // 0x0055e690
    m_pReference = 0;
    m_pCollisionGroup = 0;
    m_pCollisions = 0;
    *(NiPoint3*)m_afVelocity = NiPoint3::ZERO;
    *(NiPoint3*)m_afImpulseVelocity = NiPoint3::ZERO;
    *(NiPoint3*)m_afPositionAtLastLightUpdate = NiPoint3::ZERO;
    m_sCollisionSubCellX = 0x7FFF;
    m_sCollisionSubCellY = 0x7FFF;
    m_sCellX = 0x7FFF;
    m_sCellY = 0x7FFF;
    m_ucCountCollisionResults = 0;
    m_sUnknown24 = 0;
    m_fHeight = -1.0f;
    m_fCollisionDeltaTime = -1.0f;
    m_afBoundSize[0] = 0.0f;
    m_afBoundSize[1] = 0.0f;
    m_fThisFrameDistanceMoved = 0.0f;
    m_fLastCollidePointZ = -FLT_MAX;
    m_usMovementFlags = 0;
    m_usPrevMovementFlags = 0;
    m_pLightMagicEffectData = 0;
    m_uiActorFlags = 0x40;
}
