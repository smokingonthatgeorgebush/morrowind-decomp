// Questions the game asks about a scene graph.
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_controllers.h>
#include <game/node_queries.h>

// The skin of a piece of geometry (NiGeometry's).
struct SkinnedGeometry {
    char m_pad00[0x9C];
    void* m_pSkinInstance;             // +0x9C
};

static inline NodeChildren* ChildrenOf(NiNode* pNode) {
    return (NodeChildren*)pNode;
}

static inline NodeController* ControllersOf(NiAVObject* pObject) {
    return ((ControlledObject*)pObject)->GetControllers();
}

// pNode's own controllers do not count, only those of what is below it.
float GetKeyTimeRange(NiNode* pNode, float* pfBegin, float* pfEnd) {   // 0x0046c410
    float fEnd = 0.0f;
    float fUnusedBegin = 0.0f;
    float fUnusedEnd = 0.0f;
    if (!pfBegin) pfBegin = &fUnusedBegin;
    if (!pfEnd) pfEnd = &fUnusedEnd;
    if (!pNode) return 0.0f;
    for (unsigned int i = 0; i < ChildrenOf(pNode)->GetSize(); i++) {
        NiAVObject* pChild = ChildrenOf(pNode)->GetAt(i);
        if (pChild) {
            if (IsKindOf(pChild, &NiObjectNET::m_RTTI)) {
                for (NodeController* pController = ControllersOf(pChild); pController; pController = pController->m_pNext) {
                    if (IsKindOf(pController, &NiTimeController::m_RTTI)) {
                        if (pfBegin && pController->m_fBeginKeyTime < *pfBegin) *pfBegin = pController->GetBeginKeyTime();
                        if (pfEnd && pController->m_fEndKeyTime > *pfEnd) *pfEnd = pController->GetEndKeyTime();
                    }
                }
            }
            if (IsNode(pChild)) {
                fEnd = GetKeyTimeRange((NiNode*)pChild, pfBegin, pfEnd);
            } else {
                fEnd = *pfEnd;
            }
        }
    }
    return fEnd;
}

NiNode* FindKeyframedNode(NiNode* pNode) {   // 0x0046c570
    NiNode* pFound = 0;
    if (!pNode) return 0;
    for (NodeController* pController = ControllersOf(pNode); pController; pController = pController->m_pNext) {
        if (IsKindOf(pController, &NiKeyframeController::m_RTTI)) return pNode;
    }
    for (unsigned int i = 0; i < ChildrenOf(pNode)->GetSize(); i++) {
        NiAVObject* pChild = ChildrenOf(pNode)->GetAt(i);
        if (pChild) {
            NiNode* pChildNode = (NiNode*)(IsNode(pChild) ? pChild : 0);
            if (pChildNode && !pFound) pFound = FindKeyframedNode(pChildNode);
        }
    }
    return pFound;
}

int HasSkinnedGeometry(NiNode* pNode) {   // 0x0046c640
    int iSkinned = 0;
    if (!pNode) return 0;
    for (unsigned int i = 0; i < ChildrenOf(pNode)->GetSize(); i++) {
        NiAVObject* pChild = ChildrenOf(pNode)->GetAt(i);
        if (pChild) {
            NiNode* pChildNode = (NiNode*)(IsNode(pChild) ? pChild : 0);
            if (pChildNode) {
                iSkinned = HasSkinnedGeometry(pChildNode);
                if (iSkinned) break;
            } else {
                SkinnedGeometry* pGeometry = (SkinnedGeometry*)(IsKindOf(pChild, &NiGeometry::m_RTTI) ? pChild : 0);
                if (pGeometry && pGeometry->m_pSkinInstance) return 1;
            }
        }
    }
    return iSkinned;
}
