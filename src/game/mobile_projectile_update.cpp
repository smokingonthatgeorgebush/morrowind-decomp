// MobileProjectile and MobileSpellProjectile: one step of their flight.
#include <game/game.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/mobile_active.h>
#include <game/ni_matrix.h>
#include <game/node_cast.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/projectile_manager.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

class MobCollisionGroup {
public:
    void FindCollisions(float fDeltaTime);     // 0x006fd740
};

// Sets or clears flag 0x10 of every NiBSAnimationNode under pObject. Working
// name.
void NiSetAnimationNodesFlag10(NiAVObject* pObject, bool bSet);   // 0x006f21d0

// Set while the projectile manager moves its projectiles. Working name.
extern unsigned char g_bUpdatingProjectiles;   // 0x007d1870

// How fast an arrow drops, and how fast its tip follows, per second.
#define PROJECTILE_GRAVITY (-22.5f)
#define PROJECTILE_TIP_SPEED 0.21380284f
// Projectiles stay in the simulation at least this far from the player.
#define MIN_SIMULATED_DISTANCE 4912.0f

static inline void Add(NiPoint3& kPoint, const NiPoint3& kOffset) {
    kPoint.x += kOffset.x;
    kPoint.y += kOffset.y;
    kPoint.z += kOffset.z;
}

// Moves the model to where the simulation has the projectile. One that leaves
// the simulated distance is marked to be removed.
void MobileProjectile::UpdateVisuals() {   // 0x005731c0
    if (!IsActive(this)) return;
    NiNode* pNode = m_pReference->m_spSceneNode;
    if (!g_bUpdatingProjectiles) {
        pNode->Update(m_fAnimTime, false, true);
        return;
    }
    NiPoint3& kVelocity = *(NiPoint3*)m_afVelocity;
    SetConstantVelocity(kVelocity);
    if (GetActorBit(4)) {
        float fDeltaTime = g_pWorldController->m_fDeltaTime;
        NiPoint3 kFall(0.0f, 0.0f, PROJECTILE_GRAVITY * fDeltaTime);
        Add(kVelocity, kFall);
        NiMatrix3 kRotation(NODE_TRANSFORM(pNode)->GetLocalRotation());
        NiMatrix3 kTurn;
        kTurn.MakeXRotation(g_pWorldController->m_fDeltaTime * PROJECTILE_TIP_SPEED);
        kRotation = kRotation * kTurn;
        NODE_TRANSFORM(pNode)->SetLocalRotation(kRotation);
    }
    NODE_TRANSFORM(pNode)->SetLocalPosition(m_pReference->m_kPosition);
    m_fAnimTime += g_pWorldController->m_fDeltaTime;
    pNode->Update(m_fAnimTime, true, true);
    const NiPoint3* pPosition = GetReferencePosition();
    const NiPoint3* pPlayer = g_pWorldController->GetMobilePlayer()->GetReferencePosition();
    Vector3 kToPlayer;
    kToPlayer.Set(pPlayer->x - pPosition->x, pPlayer->y - pPosition->y, pPlayer->z - pPosition->z);
    float fDistance = kToPlayer.GetLength();
    float fLimit = g_pGame->m_fRenderDistance;
    if (fLimit < MIN_SIMULATED_DISTANCE) fLimit = MIN_SIMULATED_DISTANCE;
    if (fDistance > fLimit) {
        if (IsActive(this)) EnterLeaveSimulation(false);
    } else {
        if (!IsActive(this)) EnterLeaveSimulation(true);
    }
    if (!IsActive(this)) {
        m_ucFlagExpire = true;
        return;
    }
    UpdateLighting();
}

// Spins the model about its own axis as it flies.
void MobileSpellProjectile::UpdateVisuals() {   // 0x00574ba0
    MobileProjectile::UpdateVisuals();
    NiNode* pNode = m_pReference->m_spSceneNode;
    NiMatrix3 kRotation(NODE_TRANSFORM(pNode)->GetLocalRotation());
    NiMatrix3 kTurn(g_kDefaultOrientation);
    kTurn.MakeYRotation(g_pWorldController->m_fDeltaTime * m_fRotationSpeed);
    kRotation = kRotation * kTurn;
    NODE_TRANSFORM(pNode)->SetLocalRotation(kRotation);
}

// Finds what the projectile hits in the next step: land, water and objects.
void MobileProjectile::GatherCollisions(float fDeltaTime) {   // 0x005735e0
    m_fCollisionDeltaTime = fDeltaTime;
    m_sUnknown24 = 0;
    if (IsActive(this) && GetActorBit(5) && g_pWorldController->m_bCollisionEnabled
        && m_pCollisionGroup && GetActorBit(3) && m_usMovementFlags > MOVEMENT_ANY_DIRECTION) {
        UpdateVisuals();
        CollideWithTerrain(m_fCollisionDeltaTime);
        CollideWithWater(m_fCollisionDeltaTime);
        ((MobCollisionGroup*)m_pCollisionGroup)->FindCollisions(m_fCollisionDeltaTime);
    }
}

// Lets go of the spell: it flies on in all directions of movement at once. The
// damage is that of the spell's effects, so fDamage is not used.
void MobileSpellProjectile::InitPhysics(float fSwing, float fDamage) {   // 0x00574180
    m_fAttackSwing = fSwing;
    NiAVObject* pModel = m_pReference->m_spSceneNode;
    NiSetAnimationNodesFlag10(pModel, true);
    NiNode* pNode = AsNode(pModel);
    g_pWorldController->m_pMobManager->m_pProjectileManager->m_pRootNode->AttachChild(pNode, true);
    m_usMovementFlags |= 0x2000 | MOVEMENT_ANY_DIRECTION;
    EnterLeaveSimulation(true);
    SetupCollision();
    pNode->UpdateProperties();
    pNode->UpdateEffects();
    pNode->UpdateWorldBound();
    pNode->Update(0.0f, false, true);
}

// Whether the spell may hit this actor. Creatures and NPCs only hit those they
// are fighting, or the one the spell is aimed at.
static inline bool CanHit(MobileActor* pCaster, MobileActor* pTarget) {
    return !pCaster || pCaster->m_cActorType == ACTOR_TYPE_PLAYER || pCaster->m_kListTargetActors.Contains(pTarget);
}

// Hands the hit to the spell, except for one on its own caster.
void MobileSpellProjectile::OnActorCollision(int iCollision) {   // 0x00574c20
    if (!IsActive(this)) return;
    Reference* pHit = m_pCollisions[iCollision].m_pColliderRef;
    if (!pHit) return;
    if (m_pFiringActor) {
        if (pHit == m_pFiringActor->m_pReference) return;
        if (m_pFiringActor->m_cActorType == ACTOR_TYPE_PLAYER && pHit == ((MobilePlayer*)m_pFiringActor)->m_pFirstPersonReference) return;
    }
    switch (pHit->m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_AMMO:
    case OBJECT_TYPE_WEAPON: {
        if (pHit->GetAttachedMobileObject()) {
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
            if (pInstance) pInstance->ProjectileHit(&m_pCollisions[iCollision]);
        }
        break;
    }
    case OBJECT_TYPE_CREATURE:
    case OBJECT_TYPE_NPC: {
        MobileActor* pTarget = (MobileActor*)pHit->GetAttachedMobileObject();
        MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(m_uiSpellInstanceSerial);
        if (!pTarget || !IsActive(pTarget) || !CanHit(m_pFiringActor, pTarget)) {
            if (!pInstance->m_pTarget || pInstance->m_pTarget->GetAttachedMobileObject() != pTarget) return;
        }
        pInstance->ProjectileHit(&m_pCollisions[iCollision]);
        break;
    }
    }
    EnterLeaveSimulation(false);
    m_ucFlagExpire = true;
}
