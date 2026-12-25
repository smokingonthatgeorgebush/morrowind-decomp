// The path search: grid points to and from world coordinates.
#include <game/path_search.h>
#include <ni/NiPoint3.h>

void AIPath::ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint) {
    pPoint->x = (int)fX;
    pPoint->y = (int)fY;
    pPoint->z = (int)fZ;
}

void AIPath::ToWorld(NiPoint3* pResult, const PathGridPoint* pPoint) {
    NiPoint3 kResult;
    if (!m_ucInterior) {
        kResult.x = (float)(pPoint->x + m_iOriginX);
        kResult.y = (float)(pPoint->y + m_iOriginY);
    } else {
        kResult.x = (float)pPoint->x;
        kResult.y = (float)pPoint->y;
    }
    kResult.z = (float)pPoint->z;
    *pResult = kResult;
}

void AIPath::EraseLists() {
    m_kNodesA.clear();
    m_kNodesB.clear();
    m_kNodesC.clear();
    m_kPoints.clear();
}

void AIPath::Start(PathGrid* pGrid, Cell* pCell) {   // 0x00544920
    m_pPathGrid = pGrid;
    SetBounds(pCell);
    m_iUnknownD4 = 0;
    m_iUnknownD8 = 0;
    EraseLists();
    m_bUnknownF1 = false;
    m_bUnknownF2 = false;
}

PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = pList->begin(); it != pList->end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return *it;
    }
    return *pNode;
}

void AIPath::AddNodeIfMissing(const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = m_kNodesA.begin(); it != m_kNodesA.end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return;
    }
    m_kNodesA.push_back(*pNode);
}
