// ShadowManager: the shapes in a model that only cast its shadow.
#include <game/body_part_nodes.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/shadow_manager.h>
#include <ni/NiClasses.h>

static inline NiAVObject* AsGeometry(NiAVObject* pObject) { return IsKindOf(pObject, &NiGeometry::m_RTTI) ? pObject : 0; }

bool ShadowManager::HideShadowShapes(NiNode* pNode) {   // 0x004356b0
    NodeChildren* pChildren = (NodeChildren*)pNode;
    bool bFound = false;
    int iLeft = pChildren->GetCount();
    unsigned int i = 0;
    for (NiAVObject* pChild = pChildren->GetAt(0); iLeft > 0; pChild = pChildren->GetAt(++i)) {
        if (!pChild) continue;
        NiNode* pChildNode = (NiNode*)(IsNode(pChild) ? pChild : 0);
        if (pChildNode) {
            bFound |= HideShadowShapes(pChildNode);
        } else {
            NiAVObject* pShape = AsGeometry(pChild);
            if (pShape && ((SceneObjectFlags*)pShape)->IsShadow()) {
                pShape->SetAppCulled(true);
                bFound = true;
            }
        }
        iLeft--;
    }
    return bFound;
}
