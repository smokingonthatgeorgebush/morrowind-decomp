// TES3::MobileActor: dropping out of combat.
#include <stdlib.h>
#include <game/ai_package.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/ui.h>

MobileActor* UI_GetServiceActor();                 // 0x005bfea0
extern UI_ID g_idMenuDialog_start_disposition;     // 0x007d3486

// Takes back what the fight added to its fight rating and disposition, also in
// an open conversation with it.
void MobileActor::ResetCombatState() {   // 0x00531c30
    m_uiActorFlags &= ~0x100000;
    ClearMovementFlags();
    if (!GetActorBit(9)) SetInstantVelocity(NiPoint3::ZERO);
    m_kActionData.m_kWalkDestination = *GetReferencePosition();
    if (m_pPursuit) {
        delete m_pPursuit;
        m_pPursuit = 0;
    }
    if (m_pPath) {
        delete m_pPath;
        m_pPath = 0;
    }
    m_kActionData.SetAIBehaviorState(AI_BEHAVIOR_UNDECIDED);
    ModFight(-m_kActionData.m_sFightAttrCombatChange);
    if (m_cActorType) ((MobileNPC*)this)->ModInstanceDisposition(abs(m_kActionData.m_sDispositionCombatChange));
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu && this == UI_GetServiceActor()) {
        int iDisposition = GetDispositionRaw();
        pMenu->SetProperty(g_idMenuDialog_start_disposition, iDisposition, 1);
        UI_UpdateDialogDisposition();
    }
    SetFriendsState224(-1);
    m_kActionData.m_sFightAttrCombatChange = 0;
    m_kActionData.m_sDispositionCombatChange = 0;
    m_kActionBeforeCombat.m_sFightAttrCombatChange = 0;
    m_kActionBeforeCombat.m_sDispositionCombatChange = 0;
    if (!m_cReturnStage) m_cReturnStage = COMBAT_RETURN_START;
}
