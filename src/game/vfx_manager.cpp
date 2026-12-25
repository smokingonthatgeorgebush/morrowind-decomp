// VFXManager: adding effects to the world. CreateEffect, which these call, is in
// vfx_manager_create.cpp.
#include <math.h>
#include <game/debug.h>
#include <game/global_variable.h>
#include <game/magic_effect_map.h>
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/quaternion.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>

static inline void SetRotation(NiNode* pNode, const NiMatrix3& kMatrix) {
    NODE_TRANSFORM(pNode)->SetLocalRotation(kMatrix);
}

static inline void SetPosition(VisualEffect* pEffect) {
    NODE_TRANSFORM(pEffect->m_spNode)->m_kLocalPosition = *(const NiPoint3*)&pEffect->m_kPosition;
}

static inline void UpdateNode(VisualEffect* pEffect) {
    pEffect->m_spNode->UpdateProperties();
    pEffect->m_spNode->UpdateEffects();
    pEffect->m_spNode->Update(pEffect->m_fKeyTime, true, true);
}

static inline void PlaceEffect(VisualEffect* pEffect) {
    SetPosition(pEffect);
    UpdateNode(pEffect);
}

VFXManager::VFXManager() {   // 0x004680f0
    m_spRoot = 0;
    m_spUnknown10 = 0;
}

VisualEffect* VFXManager::CreateForReference(unsigned int uiSourceSerial, PhysicalObject* pEffectObject,
    Reference* pReference, unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset) {   // 0x00468370
    if (!pReference) {
        ReportWarning("Could not add a vfx to a NULL reference.");
        return 0;
    }
    VisualEffect* pEffect = CreateEffect(uiSourceSerial, pEffectObject, uiLoops, fLifespan, fScale, fVerticalOffset);
    if (pEffect) {
        pEffect->m_pTarget = pReference;
        pEffect->m_kPosition = pReference->m_kPosition;
        pEffect->m_kPosition.z += fVerticalOffset;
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

VisualEffect* VFXManager::CreateAtPosition(unsigned int uiSourceSerial, PhysicalObject* pEffectObject,
    const NiPoint3* pPosition, unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset) {   // 0x00468470
    VisualEffect* pEffect = CreateEffect(uiSourceSerial, pEffectObject, uiLoops, fLifespan, fScale, fVerticalOffset);
    if (pEffect) {
        pEffect->m_pTarget = 0;
        pEffect->m_kPosition = *pPosition;
        pEffect->m_kPosition.z += fVerticalOffset;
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

VisualEffect* VFXManager::CreateForAVObject(unsigned int uiSourceSerial, PhysicalObject* pEffectObject,
    NiAVObject* pObject, unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset) {   // 0x00468560
    if (!pObject) {
        ReportWarning("Could not add a vfx to a NULL NiAVObject.");
        return 0;
    }
    VisualEffect* pEffect = CreateEffect(uiSourceSerial, pEffectObject, uiLoops, fLifespan, fScale, fVerticalOffset);
    if (pEffect) {
        pEffect->m_pTarget = 0;
        pEffect->m_kPosition = NODE_TRANSFORM(pObject)->m_kWorldPosition;
        pEffect->m_kPosition.z += fVerticalOffset;
        pEffect->m_pTargetObject = pObject;
        SetRotation(pEffect->m_spNode, NODE_TRANSFORM(pObject)->m_kWorldRotation);
        PlaceEffect(pEffect);
    }
    return pEffect;
}

// The effect goes back on its magic source's instance for the reference, and
// keeps the serial it was saved with.
VisualEffect* VFXManager::CreateFromSaveData(PhysicalObject* pEffectObject, Reference* pReference,
    SavedVisualEffect* pSaved, float fVerticalOffset) {   // 0x00468620
    if (!pSaved || !pEffectObject) return 0;
    unsigned int uiLastSerial = g_uiVfxSerial;
    VisualEffect* pEffect =
        CreateEffect(pSaved->m_uiSourceSerial, pEffectObject, 0, pSaved->m_fMaxAge, pSaved->m_fScale, fVerticalOffset);
    if (pEffect) {
        pEffect->m_fMaxAge = pSaved->m_fMaxAge;
        pEffect->m_fAge = pSaved->m_fAge;
        pEffect->m_bExpired = pSaved->m_bExpired;
        pEffect->m_fBeginKeyTime = pSaved->m_fBeginKeyTime;
        pEffect->m_fEndKeyTime = pSaved->m_fEndKeyTime;
        pEffect->m_fKeyTime = pSaved->m_fKeyTime;
        pEffect->m_fVerticalOffset = fVerticalOffset;
        pEffect->m_uiSerial = pSaved->m_uiSerial;
        if (pSaved->m_uiSerial >= uiLastSerial) g_uiVfxSerial = pSaved->m_uiSerial + 1;
        pEffect->m_pTarget = pReference;
        pEffect->m_kPosition = pSaved->m_kPosition;
        pEffect->m_kPosition.z += fVerticalOffset;
        pEffect->m_pTargetObject = 0;
        if (pReference) {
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
        } else {
            NiNode* pNode = pEffect->m_spNode;
            Quaternion kRotation;
            NiMatrix3 kMatrix;
            Quaternion* pRotation =
                kRotation.FromAngleAxis((float)fmod((float)TES3_Rand(0), 6.2831854820251465), g_kVfxUpAxis);
            pRotation->ToRotation(kMatrix);
            SetRotation(pNode, kMatrix);
        }
        SetPosition(pEffect);
        if (pSaved->m_uiSourceSerial) {
            MagicSourceInstance* pSource =
                g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(pSaved->m_uiSourceSerial);
            if (pSource) {
                MagicEffectMap* aEffects = pSource->m_aEffects;
                if (aEffects) {
                    for (int iIndex = 0; iIndex < 8; iIndex++) {
                        MagicEffectMap* pMap = &aEffects[iIndex];
                        MagicEffectMap::Item* pItem = GetFirstItem(&aEffects[iIndex]);
                        while (pItem) {
                            const char* pcTargetID;
                            MagicEffectInstance kInstance;
                            GetNextItem(pMap, pItem, pcTargetID, kInstance);
                            if (kInstance.m_pTarget == pReference) {
                                kInstance.m_pVisual = pEffect;
                                pMap->SetAt(kInstance.m_pTarget->GetObjectID(), kInstance);
                            }
                        }
                    }
                }
            }
        }
        UpdateNode(pEffect);
    }
    return pEffect;
}

static inline NiNode* CastToNode(NiNode* pObject) {
    return (NiNode*)(IsNode(pObject) ? pObject : 0);
}

static inline void TakeSerial(VisualEffect* pEffect) {
    pEffect->m_uiSerial = ++g_uiVfxSerial;
    if (!pEffect->m_uiSerial) {
        pEffect->m_uiSerial = ++g_uiVfxSerial;
    }
}

VisualEffect* VFXManager::CreateForSource(MagicSourceInstance* pSource, Reference* pReference, float fLifespan) {   // 0x00469570
    VisualEffect* pEffect = new VisualEffect;
    pEffect->m_uiSourceSerial = pSource ? pSource->m_uiSerialNumber : 0;
    pEffect->m_fBeginKeyTime = 0.0f;
    pEffect->m_fEndKeyTime = fLifespan;
    pEffect->m_fKeyTime = 0.0f;
    pEffect->m_fMaxAge = fLifespan;
    pEffect->m_pEffectObject = 0;
    pEffect->m_pTarget = pReference;
    pEffect->m_spNode = 0;
    pEffect->m_fAge = 0.0f;
    pEffect->m_fVerticalOffset = 0.0f;
    TakeSerial(pEffect);
    if (pReference->m_spSceneNode) {
        NiNode* pNode = CastToNode(pReference->m_spSceneNode);
        g_pWorldController->ApplySourceTexture(pNode, pSource);
        pNode->UpdateEffects();
    }
    m_kEffects.push_back(pEffect);
    return pEffect;
}

VisualEffect* VFXManager::CreateForMagicEffect(void* pMagicEffect, Reference* pReference, float fLifespan) {   // 0x004696a0
    VisualEffect* pEffect = new VisualEffect;
    pEffect->m_uiSourceSerial = 0;
    pEffect->m_fBeginKeyTime = 0.0f;
    pEffect->m_fEndKeyTime = fLifespan;
    pEffect->m_fKeyTime = 0.0f;
    pEffect->m_fMaxAge = fLifespan;
    pEffect->m_pEffectObject = 0;
    pEffect->m_pTarget = pReference;
    pEffect->m_spNode = 0;
    pEffect->m_fAge = 0.0f;
    pEffect->m_fVerticalOffset = 0.0f;
    TakeSerial(pEffect);
    if (pReference->m_spSceneNode) {
        NiNode* pNode = CastToNode(pReference->m_spSceneNode);
        g_pWorldController->ApplyEffectTexture(pNode, pMagicEffect);
        pNode->UpdateEffects();
    }
    m_kEffects.push_back(pEffect);
    return pEffect;
}

void VFXManager::Update() {   // 0x004697c0
    float fTimescale = g_pWorldController->m_pGvarTimescale->m_fValue;
    UpdateEffects(3600.0f / fTimescale);
}
