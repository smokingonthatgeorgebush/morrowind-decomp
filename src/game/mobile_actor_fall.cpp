// MobileActor::JumpingFalling: leaving the ground, and the damage on landing.
#include <float.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/world_controller.h>

// MobileActor::GetFatigueTerm, which the original inlines here.
static inline float FatigueTerm(MobileActor* pActor) {
    float fMax = g_pWorldController->GetFloatGameSetting(GMST_fFatigueBase);
    float fFraction = 1.0f - pActor->m_kFatigue.GetNormalized();
    float fTerm = fMax - g_pWorldController->GetFloatGameSetting(GMST_fFatigueMult) * fFraction;
    if (fTerm < 0.0f) return 0.0f;
    return fTerm;
}

// A fall is measured from where it began. Acrobatics and the Jump effect take
// off some of the distance, and acrobatics some of the damage. More damage than
// the skill lets the actor bear knocks it down.
void MobileActor::JumpingFalling(bool bFalling) {   // 0x005295d0
    if (bFalling) {
        m_fLastGroundZ = m_pReference->m_kPosition.z;
    } else if (!GetMovementBit(11) && !GetMovementBit(13)) {
        float fDamage = m_fLastGroundZ - m_pReference->m_kPosition.z;
        if (g_pWorldController->GetFloatGameSetting(GMST_fFallDamageDistanceMin) < fDamage) {
            fDamage = fDamage - g_pWorldController->GetFloatGameSetting(GMST_fFallDamageDistanceMin);
            fDamage = fDamage - GetSkillValue(SKILL_ACROBATICS) * 1.5f - m_aiEffectAttributes[EFFECT_ATTRIBUTE_JUMP];
            if (fDamage <= 0.0f) fDamage = 0.0f;
            float fClumsiness = 100.0f - GetSkillValue(SKILL_ACROBATICS);
            fClumsiness = g_pWorldController->GetFloatGameSetting(GMST_fFallAcroMult) * fClumsiness;
            fClumsiness = g_pWorldController->GetFloatGameSetting(GMST_fFallAcroBase) + fClumsiness;
            fDamage = g_pWorldController->GetFloatGameSetting(GMST_fFallDistanceMult) * fDamage;
            fDamage = (g_pWorldController->GetFloatGameSetting(GMST_fFallDistanceBase) + fDamage) * fClumsiness;
            if (fDamage > 0.0f) ApplyHealthDamage((1.0f - FatigueTerm(this) * 0.25f) * fDamage, false, false, false);
            if (!IsDyingOrDeadAnim()) {
                float fFatigueTerm = FatigueTerm(this);
                if (GetSkillValue(SKILL_ACROBATICS) * fFatigueTerm < fDamage) {
                    m_kActionData.m_ucAnimStateAttack = ATTACK_STATE_KNOCKED_DOWN;
                }
            }
            if (m_cActorType == 2) {
                float fProgress = g_pDataHandler->m_pNonDynamicData->GetSkill(SKILL_ACROBATICS)->m_afProgressActions[1];
                g_pWorldController->GetMobilePlayer()->ExerciseSkill(SKILL_ACROBATICS, fProgress);
            }
        }
        m_fLastGroundZ = -FLT_MAX;
    }
    MobileObject::JumpingFalling(bFalling);
}
