// MobileProjectile: setting off, its light, and the magic it sets off.
#include <game/affected_light.h>
#include <game/critical_section.h>
#include <game/data_handler.h>
#include <game/item_data.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/projectile_manager.h>
#include <game/reference.h>
#include <game/weapon.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>
#include <ni/NiPointLight.h>

// ProjectileManager functions that the original inlines here. The names are those
// in their lock labels.
static inline void AddProjectile(ProjectileManager* pManager, MobileProjectile* pProjectile) {
    pManager->m_kCriticalSection.Enter("ProjectileManager::AddProjectile");
    pManager->m_kActiveProjectiles.AddTail(pProjectile);
    pManager->m_kCriticalSection.Leave();
}

static inline int GetLitProjectileCount(ProjectileManager* pManager) {
    int iCount = 0;
    pManager->m_kCriticalSection.Enter("ProjectileManager::GetLitProjectileCount");
    for (IteratedList::Node* p = pManager->m_kActiveProjectiles.GetFirst(); p; p = pManager->m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile && pProjectile->m_pLightMagicEffectData) iCount++;
    }
    pManager->m_kCriticalSection.Leave();
    return iCount;
}

static inline void SetToForward(NiPoint3& kVector, const NiMatrix3& kRotation) {
    kVector.x = kRotation.m_pEntry[0][1];
    kVector.y = kRotation.m_pEntry[1][1];
    kVector.z = kRotation.m_pEntry[2][1];
}

static inline void Scale(NiPoint3& kVector, float fFactor) {
    kVector.x *= fFactor;
    kVector.y *= fFactor;
    kVector.z *= fFactor;
}

// Flies off the way its model points. How far the attack was drawn, times the
// speed of the weapon or ammunition, chooses between the least and the most
// speed for its kind.
void MobileProjectile::InitPhysics(float fSwing, float fDamage) {   // 0x005733e0
    m_fDamage = fDamage;
    m_fAttackSwing = fSwing;
    *(NiPoint3*)m_afVelocity = NiPoint3::ZERO;
    float fMinSpeed = 0.0f;
    float fMaxSpeed = 0.0f;
    switch (m_pReference->m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_AMMO:
        fMinSpeed = g_pWorldController->GetFloatGameSetting(GMST_fProjectileMinSpeed);
        fMaxSpeed = g_pWorldController->GetFloatGameSetting(GMST_fProjectileMaxSpeed);
        break;
    case OBJECT_TYPE_WEAPON:
        fMinSpeed = g_pWorldController->GetFloatGameSetting(GMST_fThrownWeaponMinSpeed);
        fMaxSpeed = g_pWorldController->GetFloatGameSetting(GMST_fThrownWeaponMaxSpeed);
        break;
    }
    m_fAttackSwing = ((Weapon*)m_pReference->m_pBaseObject)->m_fSpeed * m_fAttackSwing;
    m_fInitialSpeed = (fMaxSpeed - fMinSpeed) * m_fAttackSwing + fMinSpeed;
    NiNode* pNode = AsNode(m_pReference->m_spSceneNode.m_pObject);
    NiPoint3 kPosition;
    kPosition = NODE_TRANSFORM(pNode)->m_kLocalPosition;
    NiMatrix3 kRotation(NODE_TRANSFORM(pNode)->GetLocalRotation());
    SetPosition(&kPosition.x);
    SetToForward(*(NiPoint3*)m_afVelocity, kRotation);
    Scale(*(NiPoint3*)m_afVelocity, m_fInitialSpeed);
    SetConstantVelocity(*(NiPoint3*)m_afVelocity);
    ProjectileManager* pManager = g_pWorldController->m_pMobManager->m_pProjectileManager;
    g_pWorldController->m_pMobManager->AddMob(m_pReference);
    SetupCollision();
    AddProjectile(pManager, this);
    g_pWorldController->m_pMobManager->m_pProjectileManager->m_pRootNode->AttachChild(pNode, true);
    pNode->UpdateProperties();
    EnterLeaveSimulation(true);
    m_usMovementFlags |= 0x2000;
    pNode->Update(0.0f, false, true);
}

// No more than six projectiles are lit at a time.
void MobileProjectile::CreateSceneLight() {   // 0x00573fd0
    if (!m_pLightMagicEffectData) {
        if (GetLitProjectileCount(g_pWorldController->m_pMobManager->m_pProjectileManager) < 6) {
            MobileObject::CreateSceneLight();
            ((AffectedLight*)m_pLightMagicEffectData->m_spLight.m_pObject)->AttachAffectedNode(g_pDataHandler->m_pWorldObjectRoot);
            ((AffectedLight*)m_pLightMagicEffectData->m_spLight.m_pObject)->AttachAffectedNode(g_pDataHandler->m_pWorldLandscapeRoot);
            ((AffectedLight*)m_pLightMagicEffectData->m_spLight.m_pObject)->AttachAffectedNode(g_pDataHandler->m_pWorldPickObjectRoot);
        }
    }
}

static inline bool HasArea(Enchantment* pEnchantment) {
    bool bResult = false;
    for (int i = 0; i < 8 && !bResult; i++) {
        if (pEnchantment->m_akEffects[i].m_iRadius > 0) bResult = true;
    }
    return bResult;
}

// What the enchantment is cast from. Working name.
extern MagicSourceCombo g_kProjectileMagicSource;   // 0x007d19d0

// Where the projectile hit something, casts its on-strike enchantment if that
// has an area.
void MobileProjectile::CastAreaEnchantment(Collision* pCollision) {   // 0x00573670
    Enchantment* pEnchantment = ((Object*)m_pReference->m_pBaseObject)->GetEnchantment();
    if (m_pFiringActor && pEnchantment && pEnchantment->m_ucCastType == ENCHANTMENT_CAST_ON_STRIKE && HasArea(pEnchantment)) {
        g_kProjectileMagicSource.Set(pEnchantment, MAGIC_SOURCE_ENCHANTMENT);
        EquipmentStack* pStack = new EquipmentStack;
        pStack->m_pObject = m_pReference->m_pBaseObject;
        pStack->m_pItemData = CreateItemData(GetReference()->m_pBaseObject);
        unsigned int uiSerial = g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(
            m_pFiringActor->GetReference(), pStack, &g_kProjectileMagicSource);
        delete pStack;
        MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(uiSerial);
        if (pInstance) {
            pInstance->Process(0.0f);
            pInstance->m_pMagicProjectile = this;
            pInstance->ProjectileHit(pCollision);
            pInstance->m_pMagicProjectile = 0;
        }
    }
}
