// PathGrid: an exterior or interior cell's path grid.
#include <game/cell.h>
#include <game/tes3_file.h>
#include <ni/NiNode.h>

PathGrid::PathGrid() {
    m_kObjectType.m_iType = 'DRGP';   // PGRD
    m_sGranularity = 0x400;
    m_pCell = 0;
    g_pcAnimGroupListName = "Point List";
    m_spSceneNode = 0;
    m_bUnknown14 = false;
    m_uiFileOffset = 0;
    m_bIsLoaded = false;
}

PathGrid::~PathGrid() {
    Hide();
    for (IteratedList::Node* pNode = m_kNodes.GetFirst(); pNode; pNode = m_kNodes.GetNext()) {
        PathGridNode* pGridNode = (PathGridNode*)pNode->m_pData;
        if (pGridNode) delete pGridNode;
        m_kNodes.RemoveNode(pNode);
    }
    m_bIsLoaded = false;
    m_kNodes.Clear();
}
