// SplashController: advancing the splashes, and finding what to texture in one.
#include <game/node_cast.h>
#include <game/splash_controller.h>

// How many textured objects FindTexturedObject still has to pass over.
extern int g_iTexturedObjectsToSkip;   // 0x007d0670: working name

// NiProperty::PropertyType in ni/NiAVObject.h stops at MATERIAL.
const int PROPERTY_TEXTURING = 4;

// The children of a node (NiNode.h does not declare them).
struct NodeChildren {
    char m_pad00[0x94];
    NiAVObject** m_apChildren;         // +0x94
    unsigned int m_uiMaxSize;          // +0x98
    unsigned int m_uiSize;             // +0x9C
    NiAVObject* GetAt(unsigned int i) { return m_uiSize <= i ? 0 : m_apChildren[i]; }
};

void SplashController::Update(float fDeltaTime) {   // 0x0054bc70
    for (IteratedList::Node* p = m_pSplashes->GetFirst(); p; p = m_pSplashes->GetNext()) {
        Splash* pSplash = (Splash*)p->m_pData;
        float fTime = fDeltaTime + pSplash->m_fTime;
        pSplash->m_fTime = fTime;
        pSplash->m_pNode->Update(fTime, true, true);
        if (pSplash->m_fTime > pSplash->m_fDuration) Remove(pSplash);
    }
}

NiAVObject* SplashController::FindTexturedObject(NiAVObject* pObject) {   // 0x0054bcd0
    if (pObject) {
        NiProperty* pTexturing = pObject->GetProperty(PROPERTY_TEXTURING);
        if (pTexturing) {
            if (!g_iTexturedObjectsToSkip) return pObject;
            g_iTexturedObjectsToSkip--;
        }
        NodeChildren* pNode = (NodeChildren*)(IsNode(pObject) ? pObject : 0);
        if (pNode) {
            for (unsigned int i = 0; i < pNode->m_uiSize; i++) {
                NiAVObject* pFound = FindTexturedObject(pNode->GetAt(i));
                if (pFound) return pFound;
            }
        }
    }
    return 0;
}
