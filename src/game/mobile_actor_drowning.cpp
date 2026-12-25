// MobileActor: breathing and drowning.
#include <game/actor.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

void UI_UpdateSwimFill(float fCurrent);   // 0x006300e0

void MobileActor::UpdateHeldBreath(float fDeltaTime) {
    if (IsDyingOrDeadAnim()) return;
    if (!GetFlagBit25()) return;
    // Out cold or knocked down it cannot hold its breath. The states are those
    // of IsKnockedDown and IsKnockedOut.
    unsigned char& ucState = m_kActionData.m_ucAnimStateAttack;
    unsigned char& ucGroup = m_kActionData.m_ucAnimGroupCurrentAction;
    if ((m_kFatigue.GetCurrent() < 0.0f || ucState == ATTACK_STATE_KNOCKED_DOWN || (ucState == ATTACK_STATE_READY && ucGroup == 0x22) || ucState == ATTACK_STATE_KNOCKED_OUT
        || (ucState == ATTACK_STATE_READY && ucGroup == 0x23)) && m_fHoldBreathTime > 0.0f) {
        m_fHoldBreathTime = -1.0f;
    }
    m_fHoldBreathTime -= fDeltaTime;
    if (m_cActorType == 2) UI_UpdateSwimFill(m_fHoldBreathTime);
    if (m_fHoldBreathTime < 0.0f) {
        float fDamage = g_pWorldController->GetFloatGameSetting(GMST_fSuffocationDamage) * fDeltaTime;
        ApplyHealthDamage(fDamage, false, false, false);
    }
}

float GetCurrentWaterLevel();   // 0x0051d760

// MobileActor::GetCell, which the original inlines at the start.
static inline Cell* FindCell(MobileActor* pActor) {
    ReferenceList* pList = pActor->m_pReference->GetOwningCollection();
    Cell* pCell = 0;
    if (pList) pCell = pList->m_pCell;
    if (!pCell && pActor == g_pWorldController->GetMobilePlayer()) pCell = g_pDataHandler->GetCurrentCell();
    return pCell;
}

// False with the head under water, or knocked out in it, unless the actor has
// water breathing or is a creature that swims.
// NOT MATCHING YET (0x005299f0): 5 bytes, eax and ecx swapped for the reference
// and the height in the sum. Tried the sum in every order and in two steps,
// getters for either part, and the conditions nested, as early returns and
// split up (about 400 variants).
bool MobileActor::CanBreathe() {
    if (FindCell(this)) {
        if ((GetCell()->m_uiCellFlags & 2) && m_pReference->m_kPosition.z < GetCurrentWaterLevel()
            && !m_aiEffectAttributes[EFFECT_ATTRIBUTE_WATER_BREATHING]
            && (!g_pDataHandler->m_pCurrentInteriorCell || (g_pDataHandler->m_pCurrentInteriorCell->m_uiCellFlags & 2))
            && (m_cActorType || !((Actor*)m_pReference->m_pBaseObject)->CanSwim())) {
            float fHead = (float)m_usHeightRescaled * 0.03125f + m_pReference->m_kPosition.z;
            if (GetCurrentWaterLevel() > fHead) return false;
            if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_KNOCKED_OUT
                || (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_READY && m_kActionData.m_ucAnimGroupCurrentAction == 0x23)) {
                return false;
            }
        }
    }
    return true;
}
