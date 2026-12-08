// MobileActor: small queries and bookkeeping.
#include <float.h>
#include <game/actor.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

bool CanEndWaterWalking(MobileActor* pMobile);   // 0x00466a60: working name

static inline Actor* GetBaseObjectActor(Reference* pReference) {
    return !pReference ? 0 : (Actor*)pReference->m_pBaseObject;
}

static inline Actor* BaseActorOf(MobileActor* pMobile) {
    return (Actor*)pMobile->m_pReference->m_pBaseObject;
}

bool MobileActor::IsBipedCreature() {
    if (!m_cActorType && (GetBaseObjectActor(m_pReference)->m_uiActorFlags & 1)) return true;
    return false;
}

bool MobileActor::IsPureSwimmer() {
    if (BaseActorOf(this)->CanSwim() && !BaseActorOf(this)->CanWalk() && !BaseActorOf(this)->CanFly()) return true;
    return false;
}

bool MobileActor::IsPureFlyer() {
    if (BaseActorOf(this)->CanFly() && !BaseActorOf(this)->CanWalk() && !BaseActorOf(this)->CanSwim()) return true;
    return false;
}

bool MobileActor::IsPureWalker() {
    if (BaseActorOf(this)->CanWalk() && !BaseActorOf(this)->CanFly() && !BaseActorOf(this)->CanSwim()) return true;
    return false;
}

void MobileActor::ResetBarterGold() {
    m_iBarterGold = GetBaseObjectActor(m_pReference)->GetBaseBarterGold();
}

void MobileActor::ModEffectAttribute(int iAttribute, int iAmount, bool bClampToZero) {
    m_aiEffectAttributes[iAttribute] += iAmount;
    if (m_aiEffectAttributes[iAttribute] < 0 && bClampToZero) m_aiEffectAttributes[iAttribute] = 0;
}

void MobileActor::SetTorchSlot(EquipmentStack* pStack) {
    m_afPositionAtLastLightUpdate[0] = FLT_MAX;
    m_afPositionAtLastLightUpdate[1] = FLT_MAX;
    m_afPositionAtLastLightUpdate[2] = FLT_MAX;
    m_pTorchSlot = pStack;
}

bool MobileActor::TestFlag374(int iBit) {
    return m_uiFlags374 & (1 << iBit) ? true : false;
}

void MobileActor::ClearFlag374(int iBit) {
    m_uiFlags374 &= ~(1 << iBit);
}

void MobileActor::RemoveInvisibility() {
    if (m_aiEffectAttributes[23] > 0) {
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(m_pReference, 39, 100);
    }
}

void MobileActor::RemoveWaterWalking() {
    if (m_aiEffectAttributes[14] > 0 && CanEndWaterWalking(this)) {
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(m_pReference, 2, 100);
        g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
    }
}

void MobileActor::SetActorFlags(unsigned int uiFlags, bool bSet) {
    m_uiActorFlags = bSet ? m_uiActorFlags | uiFlags : m_uiActorFlags & ~uiFlags;
}

void MobileActor::SetCorpseHourstamp(float fHour) {
    m_sCorpseHourstamp = (short)fHour;
}

void MobileActor::ResetScanTimer() {
    m_fScanTimer = m_fScanInterval + 1.0f;
}

void MobileActor::ApplyRunFatigueCost() {
    float fCost = g_pWorldController->GetFloatGameSetting(GMST_fFatigueRunBase);
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    fCost += g_pWorldController->GetFloatGameSetting(GMST_fFatigueRunMult) * fEncumbrance;
    float fDeltaTime = g_pWorldController->m_fDeltaTime;
    FUN_00527680(-(fDeltaTime * fCost), 1);
}

void MobileActor::ApplyAttackFatigueCost() {
    float fCost = g_pWorldController->GetFloatGameSetting(GMST_fFatigueAttackBase);
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    fCost += g_pWorldController->GetFloatGameSetting(GMST_fFatigueAttackMult) * fEncumbrance;
    float fWeaponMult = g_pWorldController->GetFloatGameSetting(GMST_fWeaponFatigueMult);
    float fTotal = fCost + GetWeaponSwingWeightProduct() * fWeaponMult;
    FUN_00527680(-fTotal, 1);
}

void MobileActor::ApplyBlockFatigueCost(float fWeaponWeight) {
    float fCost = g_pWorldController->GetFloatGameSetting(GMST_fFatigueBlockBase);
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    fCost += g_pWorldController->GetFloatGameSetting(GMST_fFatigueBlockMult) * fEncumbrance;
    float fWeaponMult = g_pWorldController->GetFloatGameSetting(GMST_fWeaponFatigueBlockMult);
    FUN_00527680(-(fCost + fWeaponWeight * fWeaponMult), 1);
}
