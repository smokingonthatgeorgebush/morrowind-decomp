// Fading a whole scene graph: every material below a node gets the alpha.
#include <game/node_cast.h>
#include <game/node_children.h>
#include <ni/NiAVObject.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiNode.h>

void SetNodeAlpha(NiNode* pNode, float fAlpha) {
    if (!pNode) return;
    NodeChildren* pChildren = (NodeChildren*)pNode;
    for (unsigned int i = 0; pChildren->GetSize() > i; i++) {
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
