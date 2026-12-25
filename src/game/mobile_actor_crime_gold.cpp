// TES3::MobileActor: the script globals about paying off a bounty.
#include <stdlib.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline float GetValue(GlobalVariable* pGlobal) { return pGlobal->m_fValue; }
static inline void SetValue(GlobalVariable* pGlobal, float fValue) { pGlobal->m_fValue = fValue; }

// What the player would pay with a discount and when turning itself in (at
// least 1), and whether it has the gold for each and for the full bounty.
void MobileActor::UpdateCrimeGoldGlobals() {   // 0x0052d7a0
    GlobalVariable* pHasGold = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable("PCHasCrimeGold");
    GlobalVariable* pHasDiscount = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable("PCHasGoldDiscount");
    GlobalVariable* pHasTurnIn = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable("PCHasTurnIn");
    GlobalVariable* pDiscount = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable("CrimeGoldDiscount");
    GlobalVariable* pTurnIn = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable("CrimeGoldTurnIn");
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    int iGold = 0;
    Inventory* pInventory = &((Actor*)pPlayer->m_pReference->m_pBaseObject)->m_kInventory;
    if (pInventory) {
        ItemStack* pStack = pInventory->FindItemStack(g_pGoldItem);
        if (pStack) iGold = abs(pStack->m_iCount);
    }
    if (pHasGold) {
        if (iGold >= g_pWorldController->GetMobilePlayer()->GetBounty()) SetValue(pHasGold, 1.0f);
        else SetValue(pHasGold, 0.0f);
    }
    if (pDiscount) {
        float fBounty = (float)g_pWorldController->GetMobilePlayer()->GetBounty();
        SetValue(pDiscount, g_pWorldController->GetFloatGameSetting(GMST_fCrimeGoldDiscountMult) * fBounty);
        if (GetValue(pDiscount) > 0.0f && GetValue(pDiscount) < 1.0f) SetValue(pDiscount, 1.0f);
        if (pHasDiscount) {
            if ((float)iGold >= GetValue(pDiscount)) SetValue(pHasDiscount, 1.0f);
            else SetValue(pHasDiscount, 0.0f);
        }
    }
    if (pTurnIn) {
        float fBounty = (float)g_pWorldController->GetMobilePlayer()->GetBounty();
        SetValue(pTurnIn, g_pWorldController->GetFloatGameSetting(GMST_fCrimeGoldTurnInMult) * fBounty);
        if (GetValue(pTurnIn) > 0.0f && GetValue(pTurnIn) < 1.0f) SetValue(pTurnIn, 1.0f);
        if (pHasTurnIn) {
            if ((float)iGold >= GetValue(pTurnIn)) SetValue(pHasTurnIn, 1.0f);
            else SetValue(pHasTurnIn, 0.0f);
        }
    }
}
