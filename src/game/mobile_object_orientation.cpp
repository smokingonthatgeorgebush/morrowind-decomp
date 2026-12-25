// MobileObject: which way it is turned, and the ground under it.
#include <float.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/ni_pick.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <ni/NiClasses.h>
#include <ni/NiNode.h>

NiMatrix3 MobileObject::GetOrientation() {   // 0x00561920
    if (!m_pReference) return g_kIdentityMatrix;
    return NODE_TRANSFORM(m_pReference->m_spSceneNode)->GetLocalRotation();
}

// NOT MATCHING YET (0x005617e0): everything matches except the first assignment
// to g_kMobPick.m_spRoot, which the original makes by calling NiPointer's
// operator= (0x00471b00) while it inlines the last one. Tried: setters, and the
// pick or the whole branch in inline helpers.
// How high the ground, or pCollider if there is one, is under the object, and its
// normal there. fRise is how far above the feet to look from.
bool MobileObject::FindDropPointOnCollider(float fRise, NiNode* pCollider, float* pfHeight, float* pNormal) {   // 0x005617e0
    bool bFound = false;
    NiPoint3& kNormal = *(NiPoint3*)pNormal;
    *pfHeight = -FLT_MAX;
    kNormal.x = -FLT_MAX;
    kNormal.y = -FLT_MAX;
    kNormal.z = -FLT_MAX;
    if (!pCollider) {
        g_pDataHandler->GetLandHeightAtPosition(&m_pReference->m_kPosition, pfHeight);
        g_pDataHandler->GetLandNormalAtPosition(&m_pReference->m_kPosition, &kNormal);
        bFound = true;
    } else {
        const NiPoint3* pPosition = &m_pReference->m_kPosition;
        Vector3 kOrigin(*pPosition);
        kOrigin.z += fRise;
        NiPoint3 kDown(0.0f, 0.0f, -1.0f);
        g_kMobPick.m_spRoot = pCollider;
        if (g_kMobPick.PickObjects((NiPoint3&)kOrigin, kDown, false, 0.0f)) {
            NiPickRecord* pHit = g_kMobPick.m_kResults.m_ppBase[0];
            NiNode* pParent = ((NodeTransform*)pHit->m_pObject)->GetParent();
            if (pParent && pParent->GetRTTI() == &AvoidNode::m_RTTI) return false;
            *pfHeight = pHit->m_kIntersection.z;
            kNormal = pHit->m_kNormal;
            bFound = true;
        }
        g_kMobPick.ClearResults();
        g_kMobPick.m_spRoot = 0;
    }
    return bFound;
}
