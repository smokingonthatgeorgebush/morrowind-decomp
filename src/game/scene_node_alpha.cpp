// Fading a whole scene graph: every material below a node gets the alpha.
#include <ni/NiAVObject.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiNode.h>

// NiNode's child array (an NiTArray at +0x90), which ni/NiNode.h does not
// declare yet.
struct NodeChildren {
    char m_pad00[0x94];
    NiAVObject** m_apChildren;   // +0x94
    unsigned int m_uiMaxSize;    // +0x98
    unsigned int m_uiSize;       // +0x9C
    NiAVObject* GetAt(unsigned int i) { return m_uiSize > i ? m_apChildren[i] : 0; }
};

struct NodeRtti {
    const char* m_pcName;
    const NiRTTI* m_pBase;       // +0x04
};

// NetImmerse's run-time type test.
static inline bool IsNode(NiAVObject* pObject) {
    for (const NiRTTI* pRTTI = pObject->GetRTTI(); pRTTI; pRTTI = ((const NodeRtti*)pRTTI)->m_pBase) {
        if (pRTTI == &NiNode::m_RTTI) return true;
    }
    return false;
}

void SetNodeAlpha(NiNode* pNode, float fAlpha) {
    if (!pNode) return;
    NodeChildren* pChildren = (NodeChildren*)pNode;
    for (unsigned int i = 0; pChildren->m_uiSize > i; i++) {
        NiAVObject* pChild = pChildren->GetAt(i);
        if (!pChild) continue;
        NiMaterialProperty* pMaterial = (NiMaterialProperty*)(NiProperty*)pChild->GetProperty(NiProperty::MATERIAL);
        if (pMaterial) {
            pMaterial->m_usFlags |= 1;
            pMaterial->m_fAlpha = fAlpha;
        }
        SetNodeAlpha((NiNode*)(IsNode(pChild) ? pChild : 0), fAlpha);
    }
}
