// DataHandler: showing and hiding the collision boxes under a scene root.
#include <game/data_handler.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <ni/NiAVObject.h>
#include <ni/NiClasses.h>
#include <ni/NiNode.h>
#include <ni/NiWireframeProperty.h>

// NiProperty's type number for wireframe, which ni/NiAVObject.h does not
// list yet.
static const int WIREFRAME_PROPERTY = 6;

// A field that include/ni does not declare yet.
struct ModelBoundView {
    char m_pad00[0x78];
    void* m_pModelBound;             // +0x78 (MWSE modelABV)
};

// Builds or hides the box drawn around one object's bounds. Working name.
void ShowBoundingBox(NiNode* pNode, bool bShow);   // 0x0048ded0

void DataHandler::UpdateCollisionBoxes(NiNode* pNode) {
    if (!pNode) return;
    if (IsKindOf(pNode, &RootCollisionNode::m_RTTI)) {
        pNode->SetAppCulled(!m_bShowActorDrawBounds);
        if (m_bShowActorDrawBounds) {
            bool bNoWireframe = pNode->GetProperty(WIREFRAME_PROPERTY) == 0;
            if (bNoWireframe) {
                NODE_PROPERTIES(pNode)->AttachProperty((NiProperty*)(NiRefObject*)m_pNonDynamicData->m_spCollisionWireframeProperty.m_pObject);
                pNode->UpdateProperties();
            }
        }
        return;
    }
    if (((ModelBoundView*)pNode)->m_pModelBound && !pNode->GetAppCulled()) {
        ShowBoundingBox(pNode, m_bShowActorDrawBounds);
        return;
    }
    NodeChildren* pChildren = (NodeChildren*)pNode;
    for (unsigned int i = pChildren->GetSize(); i-- != 0;) {
        UpdateCollisionBoxes(AsNode(pChildren->GetAt(i)));
    }
}
