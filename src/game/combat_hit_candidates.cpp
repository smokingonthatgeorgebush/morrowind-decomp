// Picking who an attack hits: each actor in turn is compared with the closest
// hit so far.
#include <game/combat_session.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/weapon.h>
#include <ni/NiNode.h>

static inline const NiPoint3& PositionOf(NiNode* pNode) { return NODE_TRANSFORM(pNode)->m_kLocalPosition; }

// Makes the target the one hit if it is closer than *pfClosest. A script on it
// that asks about the weapon is told.
void ConsiderWeaponHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection) {   // 0x00554870
    NiPoint3 kFrom;
    kFrom = PositionOf(pFrom);
    NiPoint3 kAngle;
    kAngle = NiPoint3::ZERO;
    float fDistance;
    if ((fDistance = GetHitDistance(pAttacker, pTarget, &kFrom, &kDirection, &kAngle)) != 0.0f && fDistance < *pfClosest) {
        *pfClosest = fDistance;
        pAttacker->m_kActionData.SetHitTarget(pTarget, 0);
        pAttacker->m_kActionData.SetHitAngle(kAngle);
        ItemData* pItemData = pTarget->GetReference()->GetAttachedItemData();
        if (pItemData) {
            ScriptVariables* pVariables = pItemData->m_pVariables;
            if (pVariables) {
                EquipmentStack* pWeapon;
                pWeapon = pAttacker->m_pReadiedWeapon;
                if (pWeapon) {
                    WeaponHitFlags* pFlags = pVariables->FindHitFlags((Weapon*)pWeapon->m_pObject);
                    if (pFlags && (pFlags->m_ucFlags & 8)) pFlags->m_ucFlags |= 0x20;
                }
            }
        }
    }
}

// The same test for a touch spell; only says whether the target is closer.
bool IsCloserTouchHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection) {   // 0x00554ba0
    bool bResult = false;
    NiPoint3 kFrom;
    kFrom = PositionOf(pFrom);
    NiPoint3 kAngle;
    kAngle = NiPoint3::ZERO;
    float fDistance;
    if ((fDistance = GetHitDistance(pAttacker, pTarget, &kFrom, &kDirection, &kAngle)) != 0.0f && fDistance < *pfClosest) {
        *pfClosest = fDistance;
        bResult = true;
    }
    return bResult;
}
