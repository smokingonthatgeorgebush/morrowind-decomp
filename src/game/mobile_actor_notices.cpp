// MobileActor: forgetting a dead actor, constant effect enchantments, walk
// speed and the view angle to a point.
#include <math.h>
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/world_controller.h>

void MobileActor::NotifyActorDeadOrDestroyed(MobileActor* pActor) {
    if (m_kActionData.m_pTarget == pActor) m_kActionData.SetTarget(0, 0);
    if (m_kActionData.m_pHitTarget == pActor) m_kActionData.SetHitTarget(0, 0);
    if (m_kActionBeforeCombat.m_pTarget == pActor) m_kActionBeforeCombat.SetTarget(0, 0);
    if (m_kActionBeforeCombat.m_pHitTarget == pActor) m_kActionBeforeCombat.SetHitTarget(0, 0);
    if (m_iUnknown1B8 && *(MobileActor**)(m_iUnknown1B8 + 0x10) == pActor) ClearUnknown1B8();
    if (m_iUnknown1BC && *(MobileActor**)(m_iUnknown1BC + 0xB8) == pActor) ClearUnknown1BC(0);
    m_kListTargetActors.RemoveData(pActor);
    m_kListFriendlyActors.RemoveData(pActor);
    if (m_pAIPlanner && m_pAIPlanner->GetActivePackage()) {
        if (m_pAIPlanner->GetActivePackage()->m_pTargetActor == pActor) {
            m_pAIPlanner->RemovePackage(m_pAIPlanner->GetCurrentPackageIndex());
        }
    }
}

void MobileActor::ApplyEquippedConstantEffectEnchantments() {
    Actor* pActor = (Actor*)m_pReference;
    if (pActor) pActor = (Actor*)m_pReference->m_pBaseObject;
    IteratedList* pEquipment = &pActor->m_kEquipment;
    for (IteratedList::Node* pNode = pEquipment->GetFirst(); pNode; pNode = pEquipment->GetNext()) {
        EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
        if (pStack) {
            Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
            if (pEnchantment && pEnchantment->m_ucCastType == 3) {
                if (this == g_pWorldController->GetMobilePlayer()) {
                    float fProgress = g_pDataHandler->m_pNonDynamicData->GetSkill(9)->m_afProgressActions[1];
                    g_pWorldController->GetMobilePlayer()->ExerciseSkill(9, fProgress);
                }
                MagicSourceCombo* pCombo = new MagicSourceCombo;
                pCombo->m_ucSourceType = 2;
                pCombo->m_pEnchantment = pStack->m_pObject->GetEnchantment();
                g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(m_pReference, pStack, pCombo);
                delete pCombo;
            }
        }
    }
}

// NOT MATCHING YET (0x00526f70): same instructions, but the stack slots of
// fMin and fRange are the other way round (6 bytes).
float MobileNPC::CalculateWalkSpeed() {
    float fMin = g_pWorldController->GetFloatGameSetting(0x3B9);
    Statistic* pSpeed = &m_akAttributes[4];
    float fRange = g_pWorldController->GetFloatGameSetting(0x3BA) - g_pWorldController->GetFloatGameSetting(0x3B9);
    float fSpeed = fRange * (pSpeed->GetCurrent() * 0.01f) + fMin;
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    fSpeed *= 1.0f - g_pWorldController->GetFloatGameSetting(0x3BD) * fEncumbrance;
    if (GetMovementBit(10)) fSpeed *= g_pWorldController->GetFloatGameSetting(0x4AF);
    if (fSpeed < 0.0f) fSpeed = 0.0f;
    return fSpeed;
}

// The two wraps compile differently: the macro stores and reloads a
// variable, the function keeps the value on the FPU stack.
#define WRAP_DEGREES(x) ((x) > 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

static inline float WrapDegrees(float fAngle) {
    if (fAngle > 360.0f) return fAngle - 360.0f;
    if (fAngle < 0.0f) return fAngle + 360.0f;
    return fAngle;
}

float MobileActor::GetViewToPointWithFacing(float fFacing, NiPoint3* pPoint) {
    fFacing *= 57.295776f;
    fFacing = WRAP_DEGREES(fFacing);
    float fTarget = 0.0f;
    if (m_pActorAnimationController) {
        fTarget = WrapDegrees(m_pActorAnimationController->GetFacingTo(pPoint) * 57.295776f);
    }
    float fDifference = fTarget - fFacing;
    float fOther = fDifference < 0.0f ? fDifference + 360.0f : -(360.0f - fDifference);
    return fabsf(fDifference) > fabsf(fOther) ? fOther : fDifference;
}
