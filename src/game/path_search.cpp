// The path search: grid points to and from world coordinates.
#include <game/path_search.h>
#include <ni/NiPoint3.h>

void PathSearch::ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint) {
    pPoint->x = (int)fX;
    pPoint->y = (int)fY;
    pPoint->z = (int)fZ;
}

void PathSearch::ToWorld(NiPoint3* pResult, const PathGridPoint* pPoint) {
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

// NOT MATCHING YET (0x00544f10): 287 bytes against 186. The original calls
// list<PathSearchNode>::erase(iterator) out of line in each loop where ours
// inlines it. Tried the loops in the file that instantiates the list, and
// the iterator advanced before and after the erase.
void PathSearch::EraseLists() {
    { for (std::list<PathSearchNode>::iterator it = m_kNodesA.begin(); it != m_kNodesA.end();) m_kNodesA.erase(it++); }
    { for (std::list<PathSearchNode>::iterator it = m_kNodesB.begin(); it != m_kNodesB.end();) m_kNodesB.erase(it++); }
    { for (std::list<PathSearchNode>::iterator it = m_kNodesC.begin(); it != m_kNodesC.end();) m_kNodesC.erase(it++); }
    { for (std::list<PathGridPoint>::iterator it = m_kPoints.begin(); it != m_kPoints.end();) m_kPoints.erase(it++); }
}

PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = pList->begin(); it != pList->end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return *it;
    }
    return *pNode;
}

void PathSearch::AddNodeIfMissing(const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = m_kNodesA.begin(); it != m_kNodesA.end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return;
    }
    m_kNodesA.push_back(*pNode);
}
