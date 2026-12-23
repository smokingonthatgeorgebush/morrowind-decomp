// DataHandler: showing and hiding the collision boxes under a scene root.
#include <game/data_handler.h>
#include <ni/NiAVObject.h>
#include <ni/NiClasses.h>
#include <ni/NiNode.h>
#include <ni/NiWireframeProperty.h>

// NiProperty's type number for wireframe, which ni/NiAVObject.h does not
// list yet.
static const int WIREFRAME_PROPERTY = 6;

struct RefReceiver {
    void Receive(NiPointer<NiRefObject> spObject);   // 0x00405840
};

// The NiAVObject and NiNode fields used here, which include/ni does not
// declare yet.
struct CollisionBoxView {
    char m_pad00[0x78];
    void* m_pModelBound;             // +0x78 (MWSE modelABV)
    char m_pad7C[0x88 - 0x7C];
    RefReceiver m_kProperties;       // +0x88: the property list
    char m_pad89[0x94 - 0x89];
    NiAVObject** m_apChildren;       // +0x94
    unsigned int m_uiMaxSize;        // +0x98
    unsigned int m_uiSize;           // +0x9C
    NiAVObject* GetAt(unsigned int i) { return m_uiSize > i ? m_apChildren[i] : 0; }
};

struct RttiLink {
    const char* m_pcName;
    const NiRTTI* m_pBase;           // +0x04
};

static inline bool IsKindOf(NiAVObject* pObject, const NiRTTI* pType) {
    for (const NiRTTI* pRTTI = pObject->GetRTTI(); pRTTI; pRTTI = ((const RttiLink*)pRTTI)->m_pBase) {
        if (pRTTI == pType) return true;
    }
    return false;
}

static inline NiNode* AsNode(NiAVObject* pObject) {
    if (pObject) return (NiNode*)(IsKindOf(pObject, &NiNode::m_RTTI) ? pObject : 0);
    return 0;
}

// Builds or hides the box drawn around one object's bounds. Working name.
void ShowBoundingBox(NiNode* pNode, bool bShow);   // 0x0048ded0

void DataHandler::UpdateCollisionBoxes(NiNode* pNode) {
    if (!pNode) return;
    CollisionBoxView* pView = (CollisionBoxView*)pNode;
    if (IsKindOf(pNode, &RootCollisionNode::m_RTTI)) {
        pNode->SetAppCulled(!m_bShowActorDrawBounds);
        if (m_bShowActorDrawBounds) {
            bool bNoWireframe = pNode->GetProperty(WIREFRAME_PROPERTY) == 0;
            if (bNoWireframe) {
                pView->m_kProperties.Receive(m_pNonDynamicData->m_spCollisionWireframeProperty.m_pObject);
                pNode->UpdateProperties();
            }
        }
        return;
    }
    if (pView->m_pModelBound && !pNode->GetAppCulled()) {
        ShowBoundingBox(pNode, m_bShowActorDrawBounds);
        return;
    }
    for (unsigned int i = pView->m_uiSize; i-- != 0;) {
        UpdateCollisionBoxes(AsNode(pView->GetAt(i)));
    }
}
