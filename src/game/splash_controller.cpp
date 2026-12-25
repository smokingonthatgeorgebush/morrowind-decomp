// SplashController: its destructor, and starting a splash.
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/node_properties.h>
#include <game/projectile_manager.h>
#include <game/splash_controller.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

extern int g_iTexturedObjectsToSkip;   // 0x007d0670

// Parts of a scene object that ni/NiAVObject.h does not declare yet.
struct SceneObjectView {
    void SetName(const char* pcName);  // 0x006ea1a0
    char m_pad00[0x18];
    NiNode* m_pParent;                 // +0x18
    char m_pad1C[0x30 - 0x1C];
    NiPoint3 m_kLocalTranslate;        // +0x30
};

static inline SceneObjectView* View(NiAVObject* pObject) { return (SceneObjectView*)pObject; }

// Original bug: the last loop clears the entry after the last texture, over and
// over, rather than each one.
SplashController::~SplashController() {   // 0x0054b750
    while (m_pSplashes->m_uiCount) {
        Splash* pSplash = (Splash*)m_pSplashes->GetFirst()->m_pData;
        if (View(pSplash->m_pNode)->m_pParent) View(pSplash->m_pNode)->m_pParent->DetachChild(pSplash->m_pNode);
        m_pSplashes->RemoveData(pSplash);
        delete pSplash;
    }
    delete m_pSplashes;
    int i;
    for (i = 0; i < m_iModelCount; i++) g_pDataHandler->GetNonDynamicData()->GetMeshData()->ReleaseMesh(m_apModels[i]);
    for (i = 0; i < m_iTextureCount; i++) {
        m_aspTextures[m_iTextureCount] = 0;
        m_aspUnknown30[m_iTextureCount] = 0;
    }
    m_iModelCount = 0;
    m_iTextureCount = 0;
}

// Puts a random model into the world, with one of the textures (by index) on
// everything in it that has one.
void SplashController::Spawn(const NiPoint3* pPosition, int iTexture, int iUnused) {   // 0x0054bac0
    Splash* pSplash = new Splash;
    int iModel = TES3_Rand(0) % m_iModelCount;
    pSplash->m_pNode = g_pDataHandler->CloneNode(m_apModels[iModel]);
    View(pSplash->m_pNode)->SetName(0);
    pSplash->m_fDuration = m_afDurations[iModel];
    pSplash->m_fTime = 0.0f;
    if (iTexture >= 0 && iTexture < 8 && m_aspTextures[iTexture]) {
        int iDone = 0;
        g_iTexturedObjectsToSkip = iDone;
        NiAVObject* pObject;
        while ((pObject = FindTexturedObject(pSplash->m_pNode)) != 0) {
            ((NodeProperties*)pObject)->Detach(PROPERTY_TEXTURING);
            ((NodeProperties*)pObject)->m_kProperties.Add(m_aspTextures[iTexture].m_pObject);
            iDone++;
            g_iTexturedObjectsToSkip = iDone;
        }
    }
    g_pWorldController->m_pMobManager->m_pProjectileManager->m_pRootNode->AttachChild(pSplash->m_pNode, true);
    View(pSplash->m_pNode)->m_kLocalTranslate = *pPosition;
    pSplash->m_pNode->UpdateProperties();
    pSplash->m_pNode->UpdateEffects();
    pSplash->m_pNode->Update(0.0f, false, true);
    m_pSplashes->AddTail(pSplash);
}
