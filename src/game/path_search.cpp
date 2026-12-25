// The path search: grid points to and from world coordinates, the nodes, and
// the points of the way that was found.
#include <game/path_search.h>
#include <ni/NiPoint3.h>

void AIPath::ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint) {
    pPoint->x = (int)fX;
    pPoint->y = (int)fY;
    pPoint->z = (int)fZ;
}

WorldPoint AIPath::ToWorld(const PathGridPoint* pPoint) {   // 0x00544eb0
    WorldPoint kResult;
    if (!m_bInterior) {
        kResult.x = (float)(pPoint->x + m_iOriginX);
        kResult.y = (float)(pPoint->y + m_iOriginY);
    } else {
        kResult.x = (float)pPoint->x;
        kResult.y = (float)pPoint->y;
    }
    kResult.z = (float)pPoint->z;
    return kResult;
}

void AIPath::EraseLists() {
    m_kOpenNodes.clear();
    m_kClosedNodes.clear();
    m_kNextNodes.clear();
    m_kPoints.clear();
}

void AIPath::Start(PathGrid* pGrid, Cell* pCell) {   // 0x00544920
    m_pPathGrid = pGrid;
    SetBounds(pCell);
    m_iOffsetX = 0;
    m_iOffsetY = 0;
    EraseLists();
    m_bFinished = false;
    m_bStarted = false;
}

PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = pList->begin(); it != pList->end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return *it;
    }
    return *pNode;
}

void AIPath::AddNodeIfMissing(const PathSearchNode* pNode) {
    for (std::list<PathSearchNode>::iterator it = m_kOpenNodes.begin(); it != m_kOpenNodes.end(); ++it) {
        if (it->m_kPoint == pNode->m_kPoint) return;
    }
    m_kOpenNodes.push_back(*pNode);
}

AIPath::~AIPath() {   // 0x005449f0
    EraseLists();
}

static inline void DeleteNodes(std::list<PathSearchNode>* pNodes) {
    pNodes->clear();
    delete pNodes;
}

void AIPath::BuildPoints(PathSearchNode* pGoal) {   // 0x00545830
    std::list<PathSearchNode>* pNodes = new std::list<PathSearchNode>;
    pNodes = TraceNodes(pNodes, pGoal);
    WorldPoint kPoint;
    while (pNodes->size()) {
        kPoint = NiPoint3::ZERO;
        kPoint = ToWorld(&pNodes->back().m_kPoint);
        pNodes->pop_back();
        AddPoint(kPoint);
    }
    kPoint = ToWorld(&m_kGoalNode.m_kPoint);
    AddPoint(kPoint);
    DeleteNodes(pNodes);
}
