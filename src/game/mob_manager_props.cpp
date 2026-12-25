// MobManager: props, the things that scripts move about.
#include <game/animation_data.h>
#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/mob_manager.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

void SetFlagRecursive(NiNode* pNode, int iValue);   // 0x00405600

// The part of an NiAVObject that says how it collides.
struct ColliderFlags {
    char m_pad00[0x14];
    unsigned char m_ucFlags;   // +0x14: bits 1 and 2 are the propagation mode
};

void MobManager::AddProp(Reference* pReference, int iKeepUnmodified) {   // 0x00563a20
    m_kCriticalSectionProps.Enter("MobManager::AddProp");
    if (!m_kListMovingProps.Contains(pReference)) {
        m_kListMovingProps.AddTail(pReference);
        m_kCriticalSectionProps.Leave();
        if (!(unsigned char)iKeepUnmodified) pReference->SetObjectModified(true);
        NiNode* pCollider = pReference->m_spSceneCollisionRoot;
        if (!pCollider) pCollider = pReference->m_spSceneNode;
        if ((((ColliderFlags*)pCollider)->m_ucFlags & 6) != 2) SetFlagRecursive(pCollider, 1);
        m_kCriticalSectionMobs.Enter("MobManager::AddProp(AddCollider)");
        m_pMobCollisionGroup->AddCollider(pCollider, -1, 1);
        m_kCriticalSectionMobs.Leave();
        AnimationData* pAnimation = pReference->GetAttachedAnimationData();
        if (!pAnimation) pReference->m_spSceneNode->Update(0.0f, false, true);
        else pAnimation->UpdateTextKeys(0);
    } else {
        m_kCriticalSectionProps.Leave();
    }
}

// A point with the arithmetic ProcessProps has inlined. Working name.
struct PropPoint {
    PropPoint() {}
    PropPoint(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    PropPoint(const PropPoint& kPoint) { x = kPoint.x; y = kPoint.y; z = kPoint.z; }
    PropPoint& operator=(const PropPoint& kPoint) {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }
    PropPoint operator+(const PropPoint& kPoint) const { return PropPoint(x + kPoint.x, y + kPoint.y, z + kPoint.z); }
    PropPoint operator*(float fScale) const { return PropPoint(x * fScale, y * fScale, z * fScale); }
    float x;
    float y;
    float z;
};

struct PropReference {
    NiPoint3* SetAttachedPosition(NiPoint3* pResult, PropPoint kPosition);   // 0x004e59f0: Reference's
};

static inline const PropPoint& GetVelocity(NiNode* pNode) {
    return pNode->m_pkVelocities ? *(const PropPoint*)pNode->m_pkVelocities : *(const PropPoint*)&NiPoint3::ZERO;
}

// The list's cursor is restored, so callers can be iterating it.
void MobManager::ProcessProps(float fDeltaTime) {   // 0x00563af0
    m_kCriticalSectionProps.Enter("MobManager::ProcessProps");
    IteratedList::Node* pCursor = m_kListMovingProps.m_pCursor;
    for (IteratedList::Node* p = m_kListMovingProps.GetFirst(); p; p = m_kListMovingProps.GetNext()) {
        Reference* pReference = (Reference*)p->m_pData;
        if (pReference) {
            NiNode* pNode = pReference->m_spSceneNode;
            if (pNode) {
                PropPoint& kLocal = *(PropPoint*)&NODE_TRANSFORM(pNode)->m_kLocalPosition;
                PropPoint kPosition = kLocal + GetVelocity(pNode) * fDeltaTime;
                NiPoint3 kUnused;
                ((PropReference*)pReference)->SetAttachedPosition(&kUnused, kPosition);
                kLocal = kPosition;
                pNode->SetVelocity(NiPoint3::ZERO);
                if (!pReference->GetAttachedAnimationData()) pNode->Update(0.0f, false, true);
            }
        }
    }
    m_kListMovingProps.m_pCursor = pCursor;
    m_kCriticalSectionProps.Leave();
}
