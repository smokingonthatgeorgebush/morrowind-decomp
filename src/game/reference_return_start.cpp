// Sending an actor back to the cell it started in. Working names.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mob_manager.h>
#include <game/reference.h>
#include <game/stl_list.h>
#include <game/vector3.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

extern const char g_szReturningToStartCell[];   // 0x007a89ec: "Returning '%s' to start cell..."
extern const char g_szReturnDone[];             // 0x007a89e4: "...Done"

// A copy of a point, made by the out-of-line copy the linker kept.
class PointArgument {
public:
    PointArgument(const NiPoint3& kPoint);   // 0x0040a7e0
    const NiPoint3& AsPoint() const { return *(const NiPoint3*)this; }
    float x, y, z;
};

static inline Attachment* FindAttachment(Reference* pReference, int iType) {
    for (Attachment* p = pReference->m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

static inline NewOrientationAttachment* GetNewOrientation(Reference* pReference) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)FindAttachment(pReference, ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = pReference->GetOrAddNewOrientationAttachment();
    return p;
}

static inline Cell* GetOwningCell(Reference* pReference) {
    if (pReference->m_pOwningCollection && pReference->m_pOwningCollection->m_pCell) return pReference->m_pOwningCollection->m_pCell;
    return 0;
}

// Moves an NPC or creature back to its starting position and orientation. A
// moved reference goes back to whichever cell still lists it as moved there:
// the exterior cell under the start position first, then every cell.
void ReturnToStartCell(Reference* pReference) {   // 0x004ebb00
    if (!pReference) return;
    if (pReference->m_pBaseObject->m_kObjectType.Get() != '_CPN' && pReference->m_pBaseObject->m_kObjectType.Get() != 'AERC') return;
    DebugTrace(g_szReturningToStartCell, pReference->GetObjectID());
    Cell* pOwner = GetOwningCell(pReference);
    PointArgument kStart(GetNewOrientation(pReference)->m_kPosition);
    Cell* pCell = pOwner;
    if (pReference->GetMovedReference()) {
        pCell = 0;
        if (!pOwner || !pOwner->IsInterior()) {
            int iGridX = (int)kStart.x >> 13;
            int iGridY = (int)kStart.y >> 13;
            pCell = g_pDataHandler->m_pNonDynamicData->GetCellByGrid(iGridX, iGridY);
            if (pCell && pCell->FindMovedReference(pReference)) goto found;
        }
        StlList::Node* pNode = g_pDataHandler->m_pNonDynamicData->m_pCells->GetHead();
        if (pNode) {
            for (;;) {
                Cell* pOther = (Cell*)pNode->m_pData;
                pNode = pNode->m_pNext;
                if (pOther && pOther->FindMovedReference(pReference)) {
                    pCell = pOther;
                    break;
                }
                if (!pNode) break;
            }
        }
    }
found:
    if (pCell) {
        pCell->ProcessMovedReferenceFor(pReference);
        pReference->m_kPosition = kStart.AsPoint();
        Vector3 kOrientation(GetNewOrientation(pReference)->m_kOrientation);
        pReference->m_kOrientation.x = kOrientation.x;
        pReference->m_kOrientation.y = kOrientation.y;
        pReference->m_kOrientation.z = kOrientation.z;
        if (g_pDataHandler->IsCellInMemory(pCell, false)) {
            g_pDataHandler->AttachReferenceToCellRoots(pReference, pCell->GetOrCreateStaticObjectsRoot(), pCell->GetOrCreatePickObjectsRoot(), 0);
            g_pWorldController->m_pMobManager->AddMob(pReference);
            g_pDataHandler->SetupReferenceInCell(pReference);
        }
    }
    DebugTrace(g_szReturnDone);
}
