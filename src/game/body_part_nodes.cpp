// The parts of an actor's model that are not drawn.
#include <string.h>
#include <game/body_part_nodes.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_transform.h>
#include <ni/NiClasses.h>

// NiObjectNET's name.
struct NamedObject {
    const char* GetName();   // 0x006ea1b0
};

extern const char* g_apcBoundingBoxNames[];   // 0x00789498: ends with an empty name

NiAVObject* FindShadowShape(NiAVObject* pObject) {   // 0x004724f0
    if (pObject) {
        if (IsKindOf(pObject, &NiGeometry::m_RTTI)) {
            if (((SceneObjectFlags*)pObject)->IsShadow()) return pObject;
        } else if (IsKindOf(pObject, &NiNode::m_RTTI)) {
            NodeChildren* pChildren = (NodeChildren*)pObject;
            unsigned int i = pChildren->GetSize();
            while (i--) {
                NiAVObject* pShape = FindShadowShape(pChildren->GetAt(i));
                if (pShape) return pShape;
            }
        }
    }
    return 0;
}

// Only a model nothing refers to yet can have bounding box nodes.
void DetachBoundingBox(NiNode* pNode, bool bAllShapes) {   // 0x00472b70
    if (!pNode->m_uiRefCount) {
        for (int i = 0; *g_apcBoundingBoxNames[i]; i++) {
            NiAVObject* pBox;
            while ((pBox = pNode->GetObjectByName(g_apcBoundingBoxNames[i])) != 0) NODE_TRANSFORM(pBox)->m_pParent->DetachChild(pBox);
        }
    }
    DetachHelperShapes(pNode, bAllShapes);
}

void DetachHelperShapes(NiNode* pNode, bool bAllShapes) {   // 0x00472c00
    NodeChildren* pChildren = (NodeChildren*)pNode;
    unsigned int uiCount = pChildren->GetSize();
    for (unsigned int i = 0; i < uiCount; i++) {
        NiAVObject* pChild = pChildren->GetAt(i);
        if (!pChild) continue;
        if (IsKindOf(pChild, &NiGeometry::m_RTTI)) {
            const char* pcName = ((NamedObject*)pChild)->GetName();
            if (((SceneObjectFlags*)pChild)->IsShadow()) {
                pChild->SetAppCulled(true);
            } else if (pcName) {
                if (!_strnicmp("Tri Shadow", pcName, 10)) {
                    pChild->SetAppCulled(true);
                    ((SceneObjectFlags*)pChild)->m_usFlags |= SCENE_OBJECT_SHADOW;
                } else if (!((bAllShapes && !_stricmp(pcName, "Tri Bounding Box"))
                             || (!bAllShapes && _strnicmp(pcName, "Tri Bip", 7)))) {
                    pNode->DetachChild(pChild);
                    continue;
                }
            }
        }
        if (IsKindOf(pChild, &NiNode::m_RTTI)) DetachHelperShapes((NiNode*)pChild, bAllShapes);
    }
}
