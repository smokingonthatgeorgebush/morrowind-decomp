// VFXManager: taking effects out of the world. An effect with a node of its own
// is detached; one that is a texture on its target is taken off the target's
// model. The functions repeat that step because the original does: moved
// to an inline function, VC6 makes it a real call.
#include <game/node_cast.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>

typedef std::list<VisualEffect*> EffectList;

static inline NiNode* CastToNode(NiNode* pObject) {
    return (NiNode*)(IsNode(pObject) ? pObject : 0);
}

// Written out at its use, the destructor's two reference drops are inlined;
// the original calls DecRefCount for them.
static inline void DeleteEffect(VisualEffect* pEffect) {
    delete pEffect;
}

static inline bool IsAboutZero(float f) {
    if (f > 0.0f) return f < 0.001f;
    return -f < 0.001f;
}

// NOT MATCHING YET (0x00468190): 475 of 475 bytes, 193 different. The original
// calls list::erase for clearing the list and list::begin in the list's own
// destructor, both inlined here, so it had less inline budget left. Tried
// clear(), helpers for the detach, texture and delete steps, and getters.
VFXManager::~VFXManager() {   // 0x00468190
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        if ((*it)->m_spNode) {
            NODE_TRANSFORM((*it)->m_spNode)->m_pParent->DetachChild((*it)->m_spNode);
            NiPointer<NiNode> spNode = (NiNode*)(*it)->m_spNode;
            if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
        } else {
            NiNode* pNode = (*it)->m_pTarget->m_spSceneNode;
            if (pNode) {
                g_pWorldController->RemoveEffectTexture(((KindOfObject*)pNode)->IsKindOf(&NiNode::m_RTTI) ? pNode : 0);
            }
        }
        delete *it;
    }
    m_kEffects.erase(m_kEffects.begin(), m_kEffects.end());
    NODE_TRANSFORM(GetRoot().m_pObject)->m_pParent->UpdateEffects();
}

void VFXManager::Remove(VisualEffect* pRemove) {   // 0x00468d00
    if (!pRemove) return;
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (pEffect == pRemove) {
            EffectList::iterator itRemove = it--;
            if (pEffect->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)pEffect->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = pEffect->GetTarget()->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}

// NOT MATCHING YET (0x00468ea0): 411 bytes against 413. EBX holds zero in the
// original and the address of the node before in ours. The original also keeps
// pEffect->m_pTarget in ECX from the comparison to the texture branch, which a
// local for it gives without changing EBX. Reading the target from the list
// again (*it) gives 413 bytes with zero in EBX, 172 of them different.
void VFXManager::RemoveForReference(Reference* pReference) {   // 0x00468ea0
    if (!pReference) return;
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (pEffect->m_pTarget == pReference) {
            EffectList::iterator itRemove = it--;
            if (pEffect->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)pEffect->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = pEffect->GetTarget()->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}

void VFXManager::RemoveFromAVObject(NiAVObject* pObject) {   // 0x00469040
    if (!pObject) return;
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (pEffect->m_pTargetObject == pObject) {
            EffectList::iterator itRemove = it--;
            if (pEffect->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)pEffect->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = pEffect->GetTarget()->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}

void VFXManager::RemoveForSerialForReference(unsigned int uiSourceSerial, Reference* pReference) {   // 0x004691e0
    if (!pReference) return;
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (pEffect->m_pTarget == pReference && pEffect->m_uiSourceSerial == uiSourceSerial) {
            EffectList::iterator itRemove = it--;
            if (pEffect->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)pEffect->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = pEffect->GetTarget()->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}

// NOT MATCHING YET (0x00469390): 469 bytes against 466. Only the texture branch
// differs: the original reads the target through the effect it still has in
// ECX, ours reads the effect from the list again. With pEffect there instead,
// other registers change.
void VFXManager::ResetOnNewScene() {   // 0x00469390
    for (EffectList::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (!IsAboutZero(pEffect->m_fMaxAge)) {
            EffectList::iterator itRemove = it--;
            if (pEffect->m_spNode) {
                NiPointer<NiNode> spNode = (NiNode*)pEffect->m_spNode;
                if (spNode) NODE_PROPERTIES(spNode)->m_kProperties.RemoveAll();
                NODE_TRANSFORM((*itRemove)->m_spNode)->m_pParent->DetachChild((*itRemove)->m_spNode);
            } else {
                NiNode* pNode = (*itRemove)->GetTarget()->m_spSceneNode;
                if (pNode) g_pWorldController->RemoveEffectTexture(CastToNode(pNode));
            }
            DeleteEffect(*itRemove);
            m_kEffects.erase(itRemove);
        }
    }
    g_bVfxListChanged = true;
}
