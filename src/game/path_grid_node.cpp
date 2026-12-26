// PathGridNode: a point of a path grid, and the scene node that shows it.
#include <stdio.h>
#include <game/cell.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/string_buffer.h>
#include <ni/NiNode.h>

PathGridNode::~PathGridNode() {   // 0x004f30c0
    for (IteratedList::Node* pNode = m_pConnections->GetFirst(); pNode; pNode = m_pConnections->GetNext()) {
        delete pNode->m_pData;
        m_pConnections->RemoveNode(pNode);
    }
    delete m_pConnections;
    m_pConnections = 0;
    Hide();
}

void PathGridNode::Hide() {   // 0x004f31a0
    if (m_pSceneNode) {
        for (unsigned int i = 0; i < NODE_CHILDREN(m_pSceneNode)->GetSize(); i++) ((DetachingNode*)m_pSceneNode)->DetachChildAt(i);
        m_pPathGrid->m_spSceneNode->DetachChild(m_pSceneNode);
        m_pSceneNode = 0;
    }
}

void PathGridNode::SetNodeName(int iIndex) {   // 0x004f3240
    if (m_pSceneNode) {
        char* pcName = g_kThreadSafeStringBuffer.Get();
        sprintf(pcName, "PGPt -%i", iIndex);
        NODE_PROPERTIES(m_pSceneNode)->SetName(pcName);
        for (int i = 0; i < 3; i++) {
            NiAVObject* pChild = NODE_CHILDREN(m_pSceneNode)->GetAt(i);
            if (pChild) NODE_PROPERTIES(pChild)->SetName(pcName);
        }
    }
}
