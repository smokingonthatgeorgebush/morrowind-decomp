// The MobilePlayer destructor.
#include <string.h>
#include <game/mobile.h>
#include <game/player_bounty.h>
#include <game/ai_planner.h>
#include <game/data_handler.h>
#include <game/npc.h>
#include <game/reference.h>

// NOT MATCHING YET (0x005662f0): 516 bytes against 517, registers only. In
// the first-person reference block the original loads g_pDataHandler into
// ecx (ours eax), and the virtual delete of m_pReference takes its vtable in
// eax (ours edx). Tried: GetNonDynamicData() and an inline delete helper,
// a loop instead of memset, no local or an Object* local for the base object,
// and a local for m_pReference. The AIPlanner local fixed the planner block.
// Detaches and deletes the player's reference, the first-person reference
// and NPC, and everything the player owns, then clears the fields.
MobilePlayer::~MobilePlayer() {
    ::operator delete(m_pUnknown66C);
    m_pUnknown66C = 0;
    if (m_pReference) m_pReference->SetMobile(0);
    if (m_pFirstPersonReference) m_pFirstPersonReference->SetMobile(0);
    if (m_pReference) {
        delete m_pReference;
        m_pReference = 0;
    }
    if (m_pFirstPersonReference) {
        PhysicalObject* pBase = m_pFirstPersonReference->m_pBaseObject;
        if (pBase->IsActorInstance()) {
            g_pDataHandler->GetNonDynamicData()->DeleteObject(pBase);
            delete pBase;
        }
        m_pFirstPersonReference->m_pBaseObject = 0;
        delete m_pFirstPersonReference;
    }
    if (m_pFirstPerson) {
        g_pDataHandler->GetNonDynamicData()->DeleteObject((Object*)m_pFirstPerson);
        delete m_pFirstPerson;
    }
    if (m_pDialogueList) {
        m_pDialogueList->RemoveAll();
        delete m_pDialogueList;
        m_pDialogueList = 0;
    }
    if (m_pBounty) {
        delete m_pBounty;
        m_pBounty = 0;
    }
    if (m_pMarkLocation) {
        delete m_pMarkLocation;
        m_pMarkLocation = 0;
    }
    AIPlanner* pPlanner = m_pAIPlanner;
    if (pPlanner) {
        pPlanner->Shutdown();   // the AIPlanner destructor body
        ::operator delete(pPlanner);
        m_pAIPlanner = 0;
    }
    if (m_pfHumanStatsBackup) delete[] m_pfHumanStatsBackup;
    m_bControlsDisabled = false;
    m_bJumpingDisabled = false;
    m_bMouseLookDisabled = false;
    m_bVanityDisabled = false;
    m_bAttackDisabled = false;
    m_bMagicDisabled = false;
    m_bWeaponReady = false;
    m_bCastReady = false;
    m_bViewSwitchDisabled = false;
    m_pFirstPersonReference = 0;
    m_pFirstPerson = 0;
    m_pReference = 0;
    m_iUnknown5E4 = 0;
    memset(m_afSkillProgress, 0, sizeof(m_afSkillProgress));
    m_cActorType = 2;
    m_pBirthsign = 0;
    m_iInactivityTime = 0;
    m_pKnownWerewolf = 0;
}
