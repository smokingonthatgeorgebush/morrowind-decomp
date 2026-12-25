// VFXManager: adding effects to the world.
#include <math.h>
#include <game/debug.h>
#include <game/global_variable.h>
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/quaternion.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>

// The one field read from a magic source here.
struct VfxSource {
    char m_pad00[0xA8];
    int m_iUnknownA8;                              // +0xA8
};

static inline void SetRotation(NiNode* pNode, const NiMatrix3& kMatrix) {
    NODE_TRANSFORM(pNode)->SetLocalRotation(kMatrix);
}

static inline void PlaceEffect(VisualEffect* pEffect) {
    NODE_TRANSFORM(pEffect->m_spNode)->m_kLocalPosition = *(const NiPoint3*)&pEffect->m_kPosition;
    pEffect->m_spNode->UpdateProperties();
    pEffect->m_spNode->UpdateEffects();
    pEffect->m_spNode->Update(pEffect->m_fTime, true, true);
}

VFXManager::VFXManager() {   // 0x004680f0
    m_spRoot = 0;
    m_spUnknown10 = 0;
}

VisualEffect* VFXManager::CreateForReference(int iArg1, int iArg2, Reference* pReference, int iArg4, int iArg5,
    int iArg6, float fHeight) {   // 0x00468370
    if (!pReference) {
        ReportWarning("Could not add a vfx to a NULL reference.");
        return 0;
    }
    VisualEffect* pEffect = CreateEffect(iArg1, iArg2, iArg4, iArg5, iArg6, fHeight);
    if (pEffect) {
        pEffect->m_pReference = pReference;
        pEffect->m_kPosition = pReference->m_kPosition;
        pEffect->m_kPosition.z += fHeight;
        pEffect->m_pTargetObject = 0;
        if (pReference->m_spSceneNode) {
            SetRotation(pEffect->m_spNode, NODE_TRANSFORM(pReference->m_spSceneNode)->GetLocalRotation());
        } else {
            NiNode* pNode = pEffect->m_spNode;
            Quaternion kRotation;
            NiMatrix3 kMatrix;
            Quaternion* pRotation = kRotation.FromAngleAxis(pReference->m_kOrientation.z, g_kVfxUpAxis);
            pRotation->ToRotation(kMatrix);
            SetRotation(pNode, kMatrix);
        }
        PlaceEffect(pEffect);
    }
    return pEffect;
}

VisualEffect* VFXManager::CreateAtPosition(int iArg1, int iArg2, const NiPoint3* pPosition, int iArg4, int iArg5,
    int iArg6, float fHeight) {   // 0x00468470
    VisualEffect* pEffect = CreateEffect(iArg1, iArg2, iArg4, iArg5, iArg6, fHeight);
    if (pEffect) {
        pEffect->m_pReference = 0;
        pEffect->m_kPosition = *pPosition;
        pEffect->m_kPosition.z += fHeight;
        pEffect->m_pTargetObject = 0;
        NiNode* pNode = pEffect->m_spNode;
        Quaternion kRotation;
        NiMatrix3 kMatrix;
        Quaternion* pRotation =
            kRotation.FromAngleAxis((float)fmod((float)TES3_Rand(0), 6.2831854820251465), g_kVfxUpAxis);
        pRotation->ToRotation(kMatrix);
        SetRotation(pNode, kMatrix);
        PlaceEffect(pEffect);
    }
    return pEffect;
}

VisualEffect* VFXManager::CreateForAVObject(int iArg1, int iArg2, NiAVObject* pObject, int iArg4, int iArg5,
    int iArg6, float fHeight) {   // 0x00468560
    if (!pObject) {
        ReportWarning("Could not add a vfx to a NULL NiAVObject.");
        return 0;
    }
    VisualEffect* pEffect = CreateEffect(iArg1, iArg2, iArg4, iArg5, iArg6, fHeight);
    if (pEffect) {
        pEffect->m_pReference = 0;
        pEffect->m_kPosition = NODE_TRANSFORM(pObject)->m_kWorldPosition;
        pEffect->m_kPosition.z += fHeight;
        pEffect->m_pTargetObject = pObject;
        SetRotation(pEffect->m_spNode, NODE_TRANSFORM(pObject)->m_kWorldRotation);
        PlaceEffect(pEffect);
    }
    return pEffect;
}

extern unsigned int g_uiVfxSerial;                 // 0x007c85b4: working name

static inline NiNode* CastToNode(NiNode* pObject) {
    return (NiNode*)(IsNode(pObject) ? pObject : 0);
}

static inline void TakeSerial(VisualEffect* pEffect) {
    pEffect->m_uiSerial = ++g_uiVfxSerial;
    if (!pEffect->m_uiSerial) {
        pEffect->m_uiSerial = ++g_uiVfxSerial;
    }
}

VisualEffect* VFXManager::CreateForSource(void* pSource, Reference* pReference, float fUnknown) {   // 0x00469570
    VisualEffect* pEffect = new VisualEffect;
    pEffect->m_iSourceEffectId = pSource ? ((VfxSource*)pSource)->m_iUnknownA8 : 0;
    pEffect->m_fUnknown24 = 0.0f;
    pEffect->m_fUnknown28 = fUnknown;
    pEffect->m_fTime = 0.0f;
    pEffect->m_fUnknown14 = fUnknown;
    pEffect->m_iUnknown38 = 0;
    pEffect->m_pReference = pReference;
    pEffect->m_spNode = 0;
    pEffect->m_iUnknown18 = 0;
    pEffect->m_fUnknown30 = 0.0f;
    TakeSerial(pEffect);
    if (pReference->m_spSceneNode) {
        NiNode* pNode = CastToNode(pReference->m_spSceneNode);
        g_pWorldController->ApplySourceTexture(pNode, pSource);
        pNode->UpdateEffects();
    }
    m_kEffects.push_back(pEffect);
    return pEffect;
}

VisualEffect* VFXManager::CreateForMagicEffect(void* pMagicEffect, Reference* pReference, float fUnknown) {   // 0x004696a0
    VisualEffect* pEffect = new VisualEffect;
    pEffect->m_iSourceEffectId = 0;
    pEffect->m_fUnknown24 = 0.0f;
    pEffect->m_fUnknown28 = fUnknown;
    pEffect->m_fTime = 0.0f;
    pEffect->m_fUnknown14 = fUnknown;
    pEffect->m_iUnknown38 = 0;
    pEffect->m_pReference = pReference;
    pEffect->m_spNode = 0;
    pEffect->m_iUnknown18 = 0;
    pEffect->m_fUnknown30 = 0.0f;
    TakeSerial(pEffect);
    if (pReference->m_spSceneNode) {
        NiNode* pNode = CastToNode(pReference->m_spSceneNode);
        g_pWorldController->ApplyEffectTexture(pNode, pMagicEffect);
        pNode->UpdateEffects();
    }
    m_kEffects.push_back(pEffect);
    return pEffect;
}


extern bool g_bVfxListChanged;                     // 0x007c85b8: working name

static inline void DeleteEffect(VisualEffect* pEffect) {
    delete pEffect;
}

// NOT MATCHING YET (0x00468d00): 414 bytes against 411; the code is the same
// but the loop iterator and the removed node swap EDI and EBP. Tried the
// comparison both ways, a value local, --it/it--, a previous iterator, a while
// loop and declaring the iterators first. The delete goes through a helper so
// that the destructor's two reference drops call DecRefCount, as they do here.
void VFXManager::Remove(VisualEffect* pEffect) {   // 0x00468d00
    if (!pEffect) return;
    for (std::list<VisualEffect*>::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        if (*it == pEffect) {
            std::list<VisualEffect*>::iterator itRemove = it--;
            if ((*itRemove)->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)(*itRemove)->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = (*itRemove)->m_pReference->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}

void VFXManager::Update() {   // 0x004697c0
    float fTimescale = g_pWorldController->m_pGvarTimescale->m_fValue;
    UpdateEffects(3600.0f / fTimescale);
}
