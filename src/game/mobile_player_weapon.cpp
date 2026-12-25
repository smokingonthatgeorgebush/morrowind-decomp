// MobilePlayer: the readied weapon, and how it changes what others think.
#include <game/animation_data.h>
#include <game/arrow_bone.h>
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>

int MobilePlayer::GetDisposition() {   // 0x00568850
    int iDisposition = MobileNPC::GetDisposition();
    float fBounty = (float)m_pBounty->GetValueByName("bounty");
    iDisposition += (int)(g_pWorldController->GetFloatGameSetting(GMST_fDispCrimeMod) * fBounty);
    return iDisposition + (GetFlagWeaponDrawn() ? -5 : 0);
}

static inline float GetDeltaTime() { return g_pWorldController->m_fDeltaTime; }

// In third person the hidden first person body takes the same stance.
void MobilePlayer::OnWeaponEquip() {   // 0x0056a280
    MobileActor::OnWeaponEquip();
    if (m_pReadiedWeapon && m_pPlayerAnimationController->m_bIs3rdPerson) {
        AnimationData* pAnimation = m_pFirstPersonReference->GetAttachedAnimationData();
        unsigned char ucGroup = GetReadiedWeaponAnimationGroup();
        float fTiming = pAnimation->GetActionTiming(ucGroup, 2);
        pAnimation->StartGroupAt(ucGroup, 2, fTiming, 0);
        pAnimation->StartGroupAt(ucGroup, 2, fTiming, 1);
        pAnimation->StartGroupAt(ucGroup, 2, fTiming, 2);
        pAnimation->Update(0.0f, GetDeltaTime(), fTiming, 0, 1);
    }
}

void MobilePlayer::ResolveArrowBone() {   // 0x0056a360
    if (Is3rdPerson()) {
        MobileActor::ResolveArrowBone();
        return;
    }
    if (!m_pFirstPersonReference) {
        m_pArrowBone = 0;
        return;
    }
    RESOLVE_ARROW_BONE(m_pFirstPersonReference)
}

enum { ATTACK_SLASH = 1, ATTACK_CHOP = 2, ATTACK_THRUST = 3 };

int MobilePlayer::GetBestAttackType() {   // 0x0056b630
    if (!m_pReadiedWeapon) {
        int iRoll = TES3_Rand(0) % 99;
        if (iRoll < 33) return ATTACK_SLASH;
        return iRoll < 66 ? ATTACK_CHOP : ATTACK_THRUST;
    }
    WeaponData* pData = (WeaponData*)&((Weapon*)m_pReadiedWeapon->m_pObject)->m_fWeight;
    int aiDamage[3] = { 0 };
    int aiType[3] = { 0 };
    aiType[0] = ATTACK_SLASH;
    aiType[1] = ATTACK_THRUST;
    aiType[2] = ATTACK_CHOP;
    aiDamage[0] = pData->m_ucSlashMin + pData->m_ucSlashMax;
    aiDamage[1] = pData->m_ucThrustMin + pData->m_ucThrustMax;
    aiDamage[2] = pData->m_ucChopMin + pData->m_ucChopMax;
    // Most damage first.
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (aiDamage[i] > aiDamage[j]) {
                int iTemp = aiDamage[j];
                aiDamage[j] = aiDamage[i];
                aiDamage[i] = iTemp;
                iTemp = aiType[j];
                aiType[j] = aiType[i];
                aiType[i] = iTemp;
            }
        }
    }
    return aiType[0];
}
