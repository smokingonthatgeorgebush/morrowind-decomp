// VFXManager::CreateEffect: an effect with its own copy of a model.
#include <float.h>
#include <math.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/node_queries.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/render_properties.h>
#include <game/vfx_manager.h>
#include <ni/NiClasses.h>

static inline NodeChildren* ChildrenOf(VisualEffect* pEffect) {
    return (NodeChildren*)(NiNode*)pEffect->m_spNode;
}

static inline bool IsAbout(float fA, float fB) {
    if (fA > fB) return fA - fB < 0.001f;
    return fB - fA < 0.001f;
}

static inline void SetScale(NiAVObject* pObject, float fScale) {
    NODE_TRANSFORM(pObject)->m_fLocalScale = (float)fabs(fScale);
}

static inline NiNode* CastToNode(NiNode* pObject) {
    return pObject ? (((KindOfObject*)pObject)->IsKindOf(&NiNode::m_RTTI) ? pObject : 0) : 0;
}

// A scale below 1 counts as 1. Particle systems directly below the model keep
// their own size. The effect is not placed yet.
VisualEffect* VFXManager::CreateEffect(unsigned int uiSourceSerial, PhysicalObject* pEffectObject,
    unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset) {   // 0x00468940
    if (fScale < 1.0f) fScale = 1.0f;
    if (!pEffectObject) return 0;
    VisualEffect* pEffect = new VisualEffect;
    pEffect->m_uiSourceSerial = uiSourceSerial;
    pEffect->m_bExpired = true;
    pEffect->m_fBeginKeyTime = FLT_MAX;
    pEffect->m_fEndKeyTime = FLT_MIN;
    pEffect->m_fKeyTime = pEffect->m_fBeginKeyTime;
    pEffect->m_fMaxAge = 0.0f;
    pEffect->m_pEffectObject = pEffectObject;
    pEffect->m_fVerticalOffset = fVerticalOffset;
    pEffect->m_uiSerial = ++g_uiVfxSerial;
    if (!pEffect->m_uiSerial) pEffect->m_uiSerial = ++g_uiVfxSerial;

    NiNode* pModel = pEffectObject->CloneModelForReference(0, true);
    pEffect->m_spNode = CastToNode(pModel);
    ZBufferProperty* pZBuffer = new ZBufferProperty;
    pZBuffer->SetTesting(true);
    pZBuffer->SetWriting(true);
    NODE_PROPERTIES(pEffect->m_spNode)->AttachProperty(pZBuffer);
    m_kEffects.push_back(pEffect);
    pEffect->m_bExpired = false;

    if (!IsAbout(fScale, 1.0f)) {
        SetScale(pEffect->m_spNode, fScale);
        fScale = 1.0f / fScale;
        for (unsigned int i = 0; i < ChildrenOf(pEffect)->GetSize(); i++) {
            NiAVObject* pChild = ChildrenOf(pEffect)->GetAt(i);
            if (pChild && pChild->GetRTTI() == &NiBSParticleNode::m_RTTI) SetScale(pChild, fScale);
        }
    }

    GetRoot()->AttachChild(pEffect->m_spNode, true);
    GetKeyTimeRange(pEffect->m_spNode, &pEffect->m_fBeginKeyTime, &pEffect->m_fEndKeyTime);
    pEffect->m_fBeginKeyTime = pEffect->m_fBeginKeyTime > 0.0f ? pEffect->m_fBeginKeyTime : 0.0f;
    if (!uiLoops) {
        pEffect->m_fMaxAge = fLifespan;
    } else {
        pEffect->m_fMaxAge = pEffect->GetLoopTime() * uiLoops;
    }
    if (pEffect->m_spNode->m_pkVelocities) *(NiPoint3*)pEffect->m_spNode->m_pkVelocities = NiPoint3::ZERO;
    pEffect->m_fAge = 0.0f;
    pEffect->m_fKeyTime = pEffect->m_fBeginKeyTime;
    return pEffect;
}
