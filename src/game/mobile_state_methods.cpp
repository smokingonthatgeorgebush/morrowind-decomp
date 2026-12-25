// Mobile objects, actors and the player: small state changes.
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/weapon.h>
#include <game/world_controller.h>

void MobileActor::RestoreStatistics() {
    if (m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DEAD && m_kActionData.m_ucAnimStateAttack != ATTACK_STATE_DYING) {
        m_kHealth.SetCurrentCapped(m_kHealth.GetBase(), true);
        bool bUnknown = (m_uiActorFlags >> 18) & 1;
        if (!bUnknown) m_kMagicka.SetCurrentCapped(m_kMagicka.GetBase(), true);
        m_kFatigue.SetCurrentToBase();
    }
}

unsigned int MobileObject::GetPrimaryMovementFlag(unsigned int uiFlags) {
    if (uiFlags & 0x2000) return 0x2000;
    if (uiFlags & 0x800) return 0x800;
    if (uiFlags & 0x1000) return 0x1000;
    if (uiFlags & 0x4000) return 0x4000;
    if (uiFlags & 0x8000) return 0x8000;
    if ((uiFlags & 0x100) || (uiFlags & 0x200)) return 0x100;
    return 0;
}

void MobileObject::ClearMovementFlags() {
    if (IsActor()) m_usMovementFlags &= 0xF800;
    else m_usMovementFlags = 0;
}

static inline bool IsDyingState(unsigned char ucState) {
    return ucState == ATTACK_STATE_DEAD || ucState == ATTACK_STATE_DYING;
}

AnimationData* MobilePlayer::GetActiveAnimationData() {
    if (IsDyingState(m_kActionData.m_ucAnimStateAttack)) return m_pReference->GetAttachedAnimationData();
    if (m_pPlayerAnimationController->m_bIs3rdPerson) return m_pReference->GetAttachedAnimationData();
    return m_pFirstPersonReference->GetAttachedAnimationData();
}

void MobilePlayer::ReleaseThrownWeapon() {
    if (m_kActionData.m_pNockedProjectile && m_pReadiedWeapon && m_pReadiedWeapon == m_pReadiedAmmo) {
        ((BodyPartManager*)m_pFirstPersonReference->GetAttachedBodyPartManager())->RemoveThrownWeapon();
    }
    MobileNPC::OnReleaseProjectile();
}

void MobilePlayer::SpendLevelUpProgress() {
    if (m_iLevelUpProgress > 9) {
        for (int i = 0; i < 8; i++) {
            if (m_aiLevelupPerAttributeCount[i]) m_aiLevelupPerAttributeCount[i] = 0;
        }
        m_iLevelUpProgress -= g_pWorldController->GetGameSettingValue(GMST_iLevelupTotal);
    }
    if (m_iLevelUpProgress < 0) m_iLevelUpProgress = 0;
}

bool MobilePlayer::IsKnownWerewolf() {
    if (m_pKnownWerewolf && ((GlobalVariable*)m_pKnownWerewolf)->GetFloatValue() != 0.0f) return true;
    return false;
}

void MobilePlayer::SetKnownWerewolf(unsigned char ucValue) {
    if (m_pKnownWerewolf) ((GlobalVariable*)m_pKnownWerewolf)->m_fValue = ucValue;
}

bool MobileActor::HasUsableAmmo() {
    if (m_pReadiedWeapon) {
        int iType = m_pReadiedWeapon->m_pObject->m_kObjectType.Get();
        if (iType == 'OMMA' || iType == 'PAEW') {
            signed char cWeaponType = ((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType;
            if (cWeaponType >= 11) return true;
            if (m_pReadiedAmmo && m_sReadiedAmmoCount) {
                int iWeaponType = cWeaponType;
                switch (((Weapon*)m_pReadiedAmmo->m_pObject)->m_cWeaponType) {
                case 12:
                    if (iWeaponType == 9) return true;
                    break;
                case 13:
                    if (iWeaponType == 10) return true;
                    break;
                }
            }
        }
    }
    return false;
}

void MobileActor::ResetFriendlyActors() {
    IteratedList* pFriends = &m_kListFriendlyActors;
    if (pFriends) {
        IteratedList::Node* pCursor = pFriends->m_pCursor;
        for (IteratedList::Node* pNode = pFriends->GetFirst(); pNode; pNode = pFriends->GetNext()) {
            MobileActor* pFriend = (MobileActor*)pNode->m_pData;
            if (pFriend && pFriend != this) {
                IteratedList* pOthers = &pFriend->m_kListFriendlyActors;
                if (pOthers) pOthers->RemoveData(this);
            }
        }
        pFriends->RemoveAll();
        pFriends->AddTail(this);
        pFriends->m_pCursor = pCursor;
    }
}

void MobilePlayer::SetMarkLocation() {
    if (!m_pMarkLocation) m_pMarkLocation = new MarkLocation;
    m_pMarkLocation->m_kPosition = *GetReferencePosition();
    m_pMarkLocation->m_fFacing = GetFacing();
    m_pMarkLocation->m_pCell = g_pDataHandler->GetCurrentCell();
}
