// VFXManager: adding effects to the world.
#include <math.h>
#include <game/debug.h>
#include <game/global_variable.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>

// A rotation as a quaternion (only what this file needs).
struct VfxQuaternion {
    VfxQuaternion* FromAngleAxis(float fAngle, const NiPoint3& kAxis);    // 0x006fb5d0: working name
    void ToRotation(NiMatrix3& kMatrix);                                  // 0x006fbef0: working name
    float m_fW, m_fX, m_fY, m_fZ;
};

// The start of NetImmerse's NiRTTI: its name, then its base.
struct VfxRtti {
    const char* m_pcName;
    const NiRTTI* m_pBase;                         // +0x04
};

// The one field read from a magic source here.
struct VfxSource {
    char m_pad00[0xA8];
    int m_iUnknownA8;                              // +0xA8
};

extern const NiPoint3 g_kVfxUpAxis;                // 0x007de6c0: working name

// The transform fields of a scene object, which NiAVObject leaves undeclared.
// The scene node's property list (a NiTList of NiPointer<NiProperty>).
class VfxPropertyList {
public:
    void RemoveAll();                              // 0x004534c0: working name
    void* m_pHead;
    void* m_pTail;
};

struct VfxTransform {
    char m_pad00[0x18];
    NiNode* m_pParent;                             // +0x18
    char m_pad1C[0x2C - 0x1C];
    NiMatrix3* m_pRotation;                        // +0x2C: set with NiMatrix3::Assign on the field
    NiPoint3 m_kTranslate;                         // +0x30
    char m_pad3C[0x40 - 0x3C];
    NiMatrix3 m_kWorldRotation;                    // +0x40
    NiPoint3 m_kWorldTranslate;                    // +0x64
    char m_pad70[0x88 - 0x70];
    VfxPropertyList m_kProperties;                 // +0x88
};

static inline void SetRotation(NiNode* pNode, const NiMatrix3& kMatrix) {
    ((NiMatrix3*)&((VfxTransform*)pNode)->m_pRotation)->Assign(kMatrix);
}

static inline void PlaceEffect(VisualEffect* pEffect) {
    ((VfxTransform*)(NiNode*)pEffect->m_spNode)->m_kTranslate = *(const NiPoint3*)&pEffect->m_kPosition;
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
            SetRotation(pEffect->m_spNode, *((VfxTransform*)(NiNode*)pReference->m_spSceneNode)->m_pRotation);
        } else {
            NiNode* pNode = pEffect->m_spNode;
            VfxQuaternion kRotation;
            NiMatrix3 kMatrix;
            VfxQuaternion* pRotation = kRotation.FromAngleAxis(pReference->m_kOrientation.z, g_kVfxUpAxis);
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
        VfxQuaternion kRotation;
        NiMatrix3 kMatrix;
        VfxQuaternion* pRotation =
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
        pEffect->m_kPosition = ((VfxTransform*)pObject)->m_kWorldTranslate;
        pEffect->m_kPosition.z += fHeight;
        pEffect->m_pTargetObject = pObject;
        SetRotation(pEffect->m_spNode, ((VfxTransform*)pObject)->m_kWorldRotation);
        PlaceEffect(pEffect);
    }
    return pEffect;
}

extern unsigned int g_uiVfxSerial;                 // 0x007c85b4: working name

// NetImmerse's run-time type test.
static inline bool IsNode(NiNode* pObject) {
    for (const NiRTTI* pRTTI = pObject->GetRTTI(); pRTTI; pRTTI = ((const VfxRtti*)pRTTI)->m_pBase) {
        if (pRTTI == &NiNode::m_RTTI) return true;
    }
    return false;
}

static inline NiNode* AsNode(NiNode* pObject) {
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
        NiNode* pNode = AsNode(pReference->m_spSceneNode);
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
        NiNode* pNode = AsNode(pReference->m_spSceneNode);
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
                if (spNode) ((VfxTransform*)(NiNode*)spNode)->m_kProperties.RemoveAll();
                ((VfxTransform*)(NiNode*)(*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = (*itRemove)->m_pReference->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(AsNode(pNode));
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
