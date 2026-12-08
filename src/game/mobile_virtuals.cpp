// Small virtual functions of the mobile classes.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/object.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/weapon.h>
#include <game/world_controller.h>

void MobileNPC::SetReference(BaseObject* pObject) {
    if (!pObject) return;
    MobileActor::SetReference(pObject);
    if (pObject->m_kObjectType.Get() == 'RFER')
        m_pNPCInstance = (Actor*)((Reference*)pObject)->m_pBaseObject;
    else
        m_pNPCInstance = (Actor*)pObject;
    InitializeFromInstance();
}

void MobileNPC::SetSkillValues(const int* piValues) {
    if (piValues) {
        for (int i = 0; i < 27; i++) {
            m_akSkills[i].SetBase((float)piValues[2 * i + 1]);
            m_akSkills[i].SetCurrentCapped((float)piValues[2 * i], false);
        }
    }
}

// The collision box follows the race's weight and height.
void MobileNPC::CalculateNPCWidth() {
    PhysicalObject* pBase = m_pReference->m_pBaseObject;
    Race* pRace = m_pNPCInstance->GetRace();
    float fWeight = pRace->GetWeightScale(m_pNPCInstance->IsFemale());
    NiPoint3 kMax;
    m_usWidthRescaled = (unsigned short)(fWeight * pBase->GetBoundingBoxMax(&kMax)->y * 32.0f);
}

void MobileNPC::CalculateNPCHeight() {
    PhysicalObject* pBase = m_pReference->m_pBaseObject;
    Race* pRace = m_pNPCInstance->GetRace();
    float fHeight = pRace->GetHeight(m_pNPCInstance->IsFemale());
    NiPoint3 kMax;
    m_fHeight = fHeight * pBase->GetBoundingBoxMax(&kMax)->z;
}

float MobileNPC::GetWeaponSwingWeightProduct() {
    if (m_kActionData.m_fAttackSwing != 0.0f && m_pReadiedWeapon)
        return m_pReadiedWeapon->m_pObject->GetWeight() * m_kActionData.m_fAttackSwing;
    return 0.0f;
}

SkillStatistic* MobileNPC::GetSkillStatistic(int iSkill) {
    if (iSkill < 27 && iSkill != -1) return &m_akSkills[iSkill];
    return 0;
}

float MobileNPC::GetSkillValue(int iSkill) {
    SkillStatistic* pSkill = GetSkillStatistic(iSkill);
    if (pSkill) return pSkill->GetCurrent();
    return 0.0f;
}

// Probes and lockpicks have their own group.
unsigned char MobileNPC::GetReadiedWeaponAnimationGroup() {
    if (m_pReadiedWeapon) {
        int iType = m_pReadiedWeapon->m_pObject->m_kObjectType.Get();
        if (iType == 'BORP' || iType == 'KCOL') return 0x91;
        return g_aucWeaponTypeAnimationGroups[((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType];
    }
    return 0x89;
}

// Hand-to-hand without a weapon.
float MobileNPC::GetReadiedWeaponCurrentSkill() {
    int iSkill = 26;
    if (m_pReadiedWeapon)
        iSkill = g_aiWeaponTypeSkills[((Weapon*)m_pReadiedWeapon->m_pObject)->m_cWeaponType];
    return (m_akSkills + iSkill)->GetCurrent();
}

int MobileNPC::GetDispositionRaw() {
    if (m_pNPCInstance && m_pNPCInstance->IsActorInstance()) return ((NPCInstance*)m_pNPCInstance)->m_sDisposition;
    return 0;
}

void MobileObject::SetSlopeSliding(bool bSliding) {
    if (bSliding) {
        m_usMovementFlags |= 0x8000;
        if (!GetFlagBit4()) SetUseAirPhysicsFlag();
    } else {
        m_usMovementFlags &= ~0x8000;
        if (GetFlagBit4() && !GetMovementBit(14)) ClearUseAirPhysicsFlag();
    }
}

void MobileObject::SetJumping(bool bJumping) {
    if (bJumping) {
        m_usMovementFlags |= 0x1000;
        JumpingFalling(true);
    } else {
        m_usMovementFlags &= ~0x1000;
        JumpingFalling(false);
    }
}

// An actor in behaviour state 15 cannot levitate.
void MobileObject::SetLevitating(bool bLevitating) {
    bool bBlocked = false;
    if (IsActor() && ((MobileActor*)this)->m_kActionData.m_cAIBehaviorState == 15) bBlocked = true;
    if (bLevitating && !bBlocked) {
        m_usMovementFlags |= 0x2000;
        if (GetFlagBit4()) ClearUseAirPhysicsFlag();
        SetImpulseVelocity(NiPoint3::ZERO);
        if (GetMovementBit(14)) JumpingFalling(false);
        if (GetMovementBit(12)) SetJumping(false);
    } else {
        m_usMovementFlags &= ~0x2000;
        if (!GetMovementBit(11)) JumpingFalling(true);
    }
}

// Entering or leaving water refills the breath.
void MobileActor::WaterImpact(bool bEntering) {
    MobileObject::WaterImpact(bEntering);
    if (bEntering) {
        if (!GetFlagUnderwater())
            m_fHoldBreathTime = g_pWorldController->GetFloatGameSetting(GMST_fHoldBreathTime);
        m_uiActorFlags &= ~0x200000;
    } else {
        m_fHoldBreathTime = g_pWorldController->GetFloatGameSetting(GMST_fHoldBreathTime);
    }
}

void MobileActor::SetActorFlag40(bool bSet) {
    MobileObject::SetActorFlag40(bSet);
    if (GetFlagBit6()) {
        m_uiActorFlags &= ~0x200000;
        m_pCollidingReference = 0;
    }
}
