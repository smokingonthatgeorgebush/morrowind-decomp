// The points of a cell's path grid, as the AI looks for them. A grid's points
// are relative to its cell, and an exterior cell is 8192 units wide.
#include <float.h>
#include <math.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/path_search.h>
#include <game/vector3.h>

static inline bool IsSamePoint(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    return kFirst.x == kSecond.x && kFirst.y == kSecond.y && kFirst.z == kSecond.z;
}

static inline PathGridNode* GetNode(IteratedList::Node* pNode) { return (PathGridNode*)pNode->GetData(); }

// The point of the grid in the actor's cell that is closest to pPoint, along
// the axes. FLT_MAX in x for none.
Vector3 FindClosestPathPoint(MobileActor* pActor, const NiPoint3* pPoint) {   // 0x0053be60
    NiPoint3 kResult;
    kResult = NiPoint3::ZERO;
    kResult.x = FLT_MAX;
    Cell* pCell = pActor->GetCell();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid && pGrid->m_usNodeCount) {
        float fClosest = FLT_MAX;
        NiPoint3 kPoint;
        kPoint = *pPoint;
        int iCellX = 0;
        int iCellY = 0;
        if (!pCell->IsInterior()) {
            iCellX = pCell->GetExteriorGridX() << 13;
            iCellY = pCell->GetExteriorGridY() << 13;
        }
        IteratedList* pNodes = &pGrid->m_kNodes;
        IteratedList::Node* pCursor = pNodes->m_pCursor;
        for (IteratedList::Node* p = pNodes->GetFirst(); p; p = pNodes->GetNext()) {
            NiPoint3 kNode;
            kNode = GetNode(p)->GetPosition();
            kNode.x += iCellX;
            kNode.y += iCellY;
            float fDistance = (float)fabs(kPoint.x - kNode.x) + ((float)fabs(kPoint.y - kNode.y) + (float)fabs(kPoint.z - kNode.z));
            if (fDistance <= fClosest) {
                kResult = kNode;
                fClosest = fDistance;
            }
        }
        pNodes->m_pCursor = pCursor;
    }
    return kResult;
}

// The same in another exterior cell, within 1024 units. Both cells need a grid.
Vector3 FindPathPointInCell(Cell* pFrom, Cell* pCell, const NiPoint3* pPoint) {   // 0x0053bfe0
    NiPoint3 kResult;
    kResult = NiPoint3::ZERO;
    kResult.x = FLT_MAX;
    PathGrid* pFromGrid = pFrom->GetPathGrid();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pFromGrid && pFromGrid->m_usNodeCount && pGrid && pGrid->m_usNodeCount) {
        float fClosest = 1024.0f;
        int iCellX = pCell->GetExteriorGridX() << 13;
        int iCellY = pCell->GetExteriorGridY() << 13;
        IteratedList* pNodes = &pGrid->m_kNodes;
        IteratedList::Node* pCursor = pNodes->m_pCursor;
        for (IteratedList::Node* p = pNodes->GetFirst(); p; p = pNodes->GetNext()) {
            NiPoint3 kNode;
            kNode = GetNode(p)->GetPosition();
            kNode.x += iCellX;
            kNode.y += iCellY;
            float fDistance =
                (float)fabs(pPoint->x - kNode.x) + ((float)fabs(pPoint->y - kNode.y) + (float)fabs(pPoint->z - kNode.z));
            if (fDistance <= fClosest) {
                kResult = kNode;
                fClosest = fDistance;
            }
        }
        pNodes->m_pCursor = pCursor;
    }
    return kResult;
}

// Whether pPoint is exactly a point of the grid in the actor's cell.
bool IsPathPoint(MobileActor* pActor, const NiPoint3* pPoint) {   // 0x0053c140
    Cell* pCell = pActor->GetCell();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid && pGrid->m_usNodeCount) {
        bool bInterior = pCell->IsInterior();
        NiPoint3 kPoint;
        kPoint = *pPoint;
        if (!bInterior) {
            kPoint.x = (float)((int)pPoint->x % 8192);
            kPoint.y = (float)((int)pPoint->y % 8192);
            if (kPoint.x < 0.0f) kPoint.x += 8192.0f;
            if (kPoint.y < 0.0f) kPoint.y += 8192.0f;
        }
        IteratedList* pNodes = &pGrid->m_kNodes;
        IteratedList::Node* pCursor = pNodes->m_pCursor;
        for (IteratedList::Node* p = pNodes->GetFirst(); p; p = pNodes->GetNext()) {
            NiPoint3 kNode;
            kNode = GetNode(p)->GetPosition();
            if (IsSamePoint(kPoint, kNode)) {
                pNodes->m_pCursor = pCursor;
                return true;
            }
        }
        pNodes->m_pCursor = pCursor;
    }
    return false;
}

// As FindClosestPathPoint, but pPoint may be in any exterior cell: it is moved
// to the same place in the actor's.
Vector3 FindClosestPathPointInCell(MobileActor* pActor, const NiPoint3* pPoint) {   // 0x0053bc20
    NiPoint3 kResult;
    kResult = NiPoint3::ZERO;
    kResult.x = FLT_MAX;
    Cell* pCell = pActor->GetCell();
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid && pGrid->m_usNodeCount) {
        bool bInterior = pCell->IsInterior();
        float fClosest = FLT_MAX;
        NiPoint3 kPoint;
        kPoint = *pPoint;
        int iCellX = 0;
        int iCellY = 0;
        if (!bInterior) {
            kPoint.x = (float)((int)pPoint->x % 8192);
            kPoint.y = (float)((int)pPoint->y % 8192);
            if (kPoint.x < 0.0f) kPoint.x += 8192.0f;
            if (kPoint.y < 0.0f) kPoint.y += 8192.0f;
            iCellX = pCell->GetExteriorGridX() << 13;
            iCellY = pCell->GetExteriorGridY() << 13;
        }
        IteratedList* pNodes = &pGrid->m_kNodes;
        IteratedList::Node* pCursor = pNodes->m_pCursor;
        for (IteratedList::Node* p = pNodes->GetFirst(); p; p = pNodes->GetNext()) {
            NiPoint3 kNode;
            kNode = GetNode(p)->GetPosition();
            if (IsSamePoint(kPoint, kNode)) {
                kResult = kNode;
                break;
            }
            float fDistance = (float)fabs(kPoint.x - kNode.x) + ((float)fabs(kPoint.y - kNode.y) + (float)fabs(kPoint.z - kNode.z));
            if (fDistance <= fClosest) {
                kResult = kNode;
                fClosest = fDistance;
            }
        }
        pNodes->m_pCursor = pCursor;
        if (!bInterior) {
            kResult.x += iCellX;
            kResult.y += iCellY;
        }
    }
    return kResult;
}
