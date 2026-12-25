// SplashController: advancing the splashes, and finding what to texture in one.
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/splash_controller.h>

// How many textured objects FindTexturedObject still has to pass over.
extern int g_iTexturedObjectsToSkip;   // 0x007d0670: working name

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
            for (unsigned int i = 0; i < pNode->GetSize(); i++) {
                NiAVObject* pFound = FindTexturedObject(pNode->GetAt(i));
                if (pFound) return pFound;
            }
        }
    }
    return 0;
}
