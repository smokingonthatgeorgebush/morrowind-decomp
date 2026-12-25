// Whether an actor can go on the way it is moving.
#include <game/ai_position.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <ni/NiNode.h>

// What NiAVObject::m_pkVelocities points at.
struct NodeVelocities {
    NiPoint3 m_kLocal;   // +0x00
    NiPoint3 m_kWorld;   // +0x0C
};

static inline const NiPoint3& GetWorldVelocity(NiNode* pNode) {
    NodeVelocities* pVelocities = (NodeVelocities*)pNode->m_pkVelocities;
    return pVelocities ? pVelocities->m_kWorld : NiPoint3::ZERO;
}

static inline const NiPoint3& GetLocalVelocity(NiNode* pNode) {
    NodeVelocities* pVelocities = (NodeVelocities*)pNode->m_pkVelocities;
    return pVelocities ? pVelocities->m_kLocal : NiPoint3::ZERO;
}

static inline NiPoint3 Add(const NiPoint3& kFirst, const Vector3& kSecond) {
    return NiPoint3(kFirst.x + kSecond.x, kFirst.y + kSecond.y, kFirst.z + kSecond.z);
}

// Checks the place it would reach in one second. Always true for an actor that
// moves by less than one unit.
bool CanTravelOn(MobileActor* pActor) {   // 0x0053b700
    bool bResult = true;
    NiNode* pNode = pActor->m_pReference->m_spSceneNode;
    const NiPoint3& kWorld = GetWorldVelocity(pNode);
    const NiPoint3& kLocal = GetLocalVelocity(pNode);
    Vector3 kVelocity;
    kVelocity.x = kWorld.x;
    kVelocity.x += kLocal.x;
    kVelocity.y = kWorld.y;
    kVelocity.y += kLocal.y;
    kVelocity.z = kWorld.z;
    kVelocity.z += kLocal.z;
    if (kVelocity.x == NiPoint3::ZERO.x && kVelocity.y == NiPoint3::ZERO.y && kVelocity.z == NiPoint3::ZERO.z) return true;
    NiPoint3 kPosition;
    kPosition = *pActor->GetReferencePosition();
    NiPoint3 kNext = NiPoint3::ZERO;
    if (kVelocity.y * kVelocity.y + (kVelocity.x * kVelocity.x + kVelocity.z * kVelocity.z) > 1.0f) {
        kNext = Add(kPosition, kVelocity);
        if (!CanTravelTo(pActor, &kNext)) bResult = false;
    }
    return bResult;
}
