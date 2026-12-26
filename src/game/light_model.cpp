// Lights: the model, which a light record can do without.
#include <stdio.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/empty_node.h>
#include <game/light.h>
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/reference.h>
#include <game/string_buffer.h>

// A light without a model gets an empty node, and one whose model is not a node
// gets one around it, so that there is always a node to put the light on.
bool Light::LoadMesh() {   // 0x004d2440
    bool bLoaded;
    if (strlen(GetModelPath())) {
        bLoaded = SceneObject::LoadMesh();
    } else {
        m_spSceneNode = new EmptyNode;
        bLoaded = m_spSceneNode != 0;
    }
    if (bLoaded) {
        if (!m_spSceneNode || !IsNode(m_spSceneNode)) {
            NiNode* pNode = new EmptyNode;
            pNode->AttachChild(m_spSceneNode, false);
            m_spSceneNode = pNode;
        }
        NODE_PROPERTIES(m_spSceneNode)->SetName(PhysicalObject::GetObjectID());
    }
    return bLoaded;
}

NiNode* Light::CloneNewModelWithBodyParts(Reference* pReference) {   // 0x004d22d0
    NiNode* pNode = 0;
    NiPointer<NiNode> spUnused;   // never set, but the original has it
    char* pcName = g_kThreadSafeStringBuffer.Get();
    if (!m_spSceneNode && LoadMesh()) {
        AddToCollisionGroup(0);
        UpdateBoundingBox();
    }
    if (m_spSceneNode) {
        if (!strlen(GetModelPath())) {
            pNode = new EmptyNode;
            NODE_PROPERTIES(pNode)->SetName(GetObjectID());
        }
        if (GetBlocked() && pReference) {
            pReference->SetBlocked(true);
            if (GetNoCollision()) pReference->SetNoCollision(true);
        }
        m_iReferenceCount++;
        if (lstrlenA(GetModelPath())) {
            pNode = g_pDataHandler->CloneNode(m_spSceneNode);
            sprintf(pcName, "CLONE %s", GetObjectID());
            NODE_PROPERTIES(pNode)->SetName(pcName);
        }
        AttachLightToModel(pReference, pNode);
        pNode->UpdateProperties();
        return pNode;
    }
    return 0;
}
