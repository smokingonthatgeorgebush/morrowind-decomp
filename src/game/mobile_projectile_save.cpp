// MobileProjectile::SaveProjectile.
#include <string.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/weapon.h>

// Fills in a projectile's record for a save game.
void MobileProjectile::SaveProjectile(void* pRecord) {   // 0x00573e80
    ProjectileSaveData* pData = (ProjectileSaveData*)pRecord;
    if (pData) {
        memset(pData, 0, sizeof(ProjectileSaveData));
        if (m_pFiringActor) strcpy(pData->m_szFiringActorID, m_pFiringActor->m_pReference->m_pBaseObject->GetObjectID());
        else strcpy(pData->m_szFiringActorID, g_szEmptyString);
        strcpy(pData->m_szObjectID, m_pReference->m_pBaseObject->GetObjectID());
        pData->m_kRotation = m_pReference->GetRotationMatrix(false);
        pData->m_kPosition = m_pReference->m_kPosition;
        pData->m_fDamage = m_fDamage;
        pData->m_fAttackSwing = m_fAttackSwing;
        pData->m_fInitialSpeed = m_fInitialSpeed;
        pData->m_fUnknown08 = m_fUnknown94;
        pData->m_fAnimTime = m_fAnimTime;
        pData->m_kVelocity = *(NiPoint3*)m_afVelocity;
        if (m_pFiringWeapon) strcpy(pData->m_szFiringWeaponID, m_pFiringWeapon->GetObjectID());
    }
}
