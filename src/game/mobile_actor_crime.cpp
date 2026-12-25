// MobileActor: answering the player's crimes.
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/world_controller.h>
#include <game/iterated_list.h>

void MobileActor::RespondToCrime(MobileActor* pCriminal, int iBountyLimit, bool bAttack) {
    if (pCriminal && pCriminal == g_pWorldController->GetMobilePlayer()) {
        m_cReturnStage = COMBAT_RETURN_NONE;
        int iBounty = ((MobilePlayer*)pCriminal)->m_pBounty->GetValueByName("bounty");
        if (!bAttack && (!iBounty || iBounty >= iBountyLimit)) {
            AlertAlliesAgainst(this, pCriminal);
        } else {
            pCriminal->GetTargetActorList()->AddUnique(this);
            m_kActionData.m_cAIBehaviorState = AI_BEHAVIOR_ALARMED;
        }
    } else {
        m_cReturnStage = COMBAT_RETURN_START;
    }
}
