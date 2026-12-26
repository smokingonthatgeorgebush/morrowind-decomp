// The list of what a mobile object hits during the frame.
#include <game/mobile.h>
#include <game/pointer_assign.h>

#define MAX_COLLISIONS 30

// Two normals this close (the cosine of the angle between them) are taken for
// the same side of a collider. Working name.
extern const float g_fSameSideCosine;   // 0x007b1e20

// Collision's own assignment, as this file has it: not all of it is inline.
static inline void CopyCollision(Collision& kTo, const Collision& kFrom) {
    kTo.m_bValid = kFrom.m_bValid;
    kTo.m_fTime = kFrom.m_fTime;
    kTo.m_kPoint = kFrom.m_kPoint;
    kTo.m_kObjectPosition = kFrom.m_kObjectPosition;
    kTo.m_kVelocity = kFrom.m_kVelocity;
    (ObjectPointer&)kTo.m_spColliderRoot = (const ObjectPointer&)kFrom.m_spColliderRoot;
    kTo.m_pColliderRef = kFrom.m_pColliderRef;
    (ObjectPointer&)kTo.m_spNode34 = (const ObjectPointer&)kFrom.m_spNode34;
    kTo.m_kNormal = kFrom.m_kNormal;
    kTo.m_ucCollisionType = kFrom.m_ucCollisionType;
    kTo.m_ucProcessingState = kFrom.m_ucProcessingState;
}

static inline void SetCollision(MobileObject* pMobile, int iCollision, const Collision& kCollision) {
    CopyCollision(pMobile->m_pCollisions[iCollision], kCollision);
}

static inline void CountCollision(MobileObject* pMobile) { pMobile->m_ucCountCollisionResults++; }

static inline float Dot(const NiPoint3& kA, const NiPoint3& kB) { return kA.x * kB.x + kA.y * kB.y + kA.z * kB.z; }

// Adds a collision to the list, which is kept in the order of time. Hitting the
// same side of the same collider again only makes that collision earlier.
void MobileObject::HandleCollision(Collision* pCollision) {   // 0x0055f6b0
    bool bKnown = false;
    for (int i = 0; i < m_ucCountCollisionResults; i++) {
        Collision* pKnown = &m_pCollisions[i];
        if (pCollision->m_spColliderRoot.m_pObject == pKnown->m_spColliderRoot.m_pObject) {
            if (pKnown->m_ucProcessingState != pCollision->m_ucProcessingState) pKnown->m_ucProcessingState = 1;
            NiPoint3 kNormal, kKnownNormal;
            pCollision->m_kNormal.Unpack(kNormal);
            pKnown->m_kNormal.Unpack(kKnownNormal);
            float fCosine = Dot(kNormal, kKnownNormal);
            if (fCosine >= g_fSameSideCosine) {
                bKnown = true;
                if (pCollision->m_fTime < pKnown->m_fTime) pKnown->m_fTime = pCollision->m_fTime;
            }
        }
    }
    if (!bKnown) {
        Collision kCollision(*pCollision);
        if (m_ucCountCollisionResults < MAX_COLLISIONS) {
            // Each later collision moves up by one place.
            for (unsigned char uc = 0; uc < m_ucCountCollisionResults; uc++) {
                if (kCollision.m_fTime < m_pCollisions[uc].m_fTime) {
                    Collision kLater(m_pCollisions[uc]);
                    SetCollision(this, uc, kCollision);
                    CopyCollision(kCollision, kLater);
                }
            }
            if (m_ucCountCollisionResults < MAX_COLLISIONS) SetCollision(this, m_ucCountCollisionResults, kCollision);
            CountCollision(this);
        }
    }
}
