// How far away the actor is that a strike in some direction reaches.
#include <math.h>
#include <game/ai_position.h>
#include <game/combat_session.h>
#include <game/game_setting_ids.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/path_search.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

static inline void Unitize(NiPoint3& kPoint) {
    float fLength = kPoint.Length();
    if (fLength > 0.000001f) {
        float fInverse = 1.0f / fLength;
        kPoint.x *= fInverse;
        kPoint.y *= fInverse;
        kPoint.z *= fInverse;
    } else {
        kPoint.x = 0.0f;
        kPoint.y = 0.0f;
        kPoint.z = 0.0f;
    }
}

// The same, with the length worked out in place.
struct Direction : public Vector3 {
    void Unitize() {
        float fSquared = y * y;
        fSquared = z * z + fSquared;
        fSquared = x * x + fSquared;
        float fLength = (float)sqrt(fSquared);
        if (fLength > 0.000001f) {
            float fInverse = 1.0f / fLength;
            x *= fInverse;
            y *= fInverse;
            z *= fInverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

// A height that is stored in 32nds.
static inline float GetHeight(MobileActor* pActor) { return (float)(pActor->m_usHeightRescaled * 0.03125f); }

// Whether the direction points between the target's feet and its head as seen
// from the attacker's eyes, give or take fCombatAngleZ.
static inline bool PointsAtBody(MobileActor* pAttacker, MobileActor* pTarget, NiNode* pNode, const NiPoint3* pFrom, const WorldPoint* pDirection) {
    Vector3 kHead = *pFrom;
    kHead.z += GetHeight(pAttacker) * 0.85f;
    Direction kFeet;
    *(NiPoint3*)&kFeet = NODE_TRANSFORM(pNode)->m_kLocalPosition;
    kFeet.x = kFeet.x - kHead.x;
    kFeet.y = kFeet.y - kHead.y;
    kFeet.z = kFeet.z - kHead.z;
    kHead.x = kFeet.x;
    kHead.y = kFeet.y;
    kHead.z = kFeet.z + GetHeight(pTarget);
    kFeet.Unitize();
    kHead.Normalize();
    float fMaximum = g_pWorldController->GetFloatGameSetting(GMST_fCombatAngleZ);
    kFeet.z -= pDirection->z;
    kHead.z -= pDirection->z;
    return kHead.z >= -fMaximum && kFeet.z <= fMaximum;
}

// NOT MATCHING YET (0x00554f20): 4 bytes, the order in which the squares of z
// and y are added up in Direction::Unitize. Tried every order and grouping of
// the sum, a separate length function, and doubles; written as one expression
// it is the right size with 45 bytes different.
// The target must be within reach and in front, and, unless the attacker flies
// or swims, the direction must point at its body. *pAngle gets the sine and
// cosine of the angle to it and the height of the direction.
float GetHitDistance(MobileActor* pAttacker, MobileActor* pTarget, NiPoint3* pFrom, WorldPoint* pDirection, NiPoint3* pAngle) {   // 0x00554f20
    if (!pTarget || !pAttacker || !pTarget->IsActive()) return 0.0f;
    float fDistance = GetDistanceToActorBounds(pAttacker, pTarget, true);
    float fReach = pAttacker->GetAttackReach();
    float fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
    if (fReach < fCombatDistance) fReach = fCombatDistance * fReach;
    if (GetHeightDifference(pAttacker->GetReferencePosition(), pTarget->GetReferencePosition()) < fReach && fDistance < fReach) {
        NiPoint3 kFacing = *pDirection;
        NiNode* pNode = pTarget->m_pReference->m_spSceneNode;
        const NiPoint3& kTarget = NODE_TRANSFORM(pNode)->m_kLocalPosition;
        NiPoint3 kToTarget(kTarget.x - pFrom->x, kTarget.y - pFrom->y, kTarget.z - pFrom->z);
        kFacing.z = 0.0f;
        kToTarget.z = 0.0f;
        Unitize(kFacing);
        Unitize(kToTarget);
        float fSine = kFacing.y * kToTarget.x - kFacing.x * kToTarget.y;
        float fCosine = kFacing.x * kToTarget.x + kToTarget.y * kFacing.y;
        float fAngle;
        if (fCosine > 0.0f && (fAngle = (float)fabs(fSine)) <= g_pWorldController->GetFloatGameSetting(GMST_fCombatAngleXY)
            && (pAttacker->GetMovementBit(13) || pAttacker->GetMovementBit(11) || PointsAtBody(pAttacker, pTarget, pNode, pFrom, pDirection))) {
            pAngle->x = fSine;
            pAngle->y = fCosine;
            pAngle->z = pDirection->z;
            return fDistance;
        }
    }
    return 0.0f;
}
