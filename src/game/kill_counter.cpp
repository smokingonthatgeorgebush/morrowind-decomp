// TES3::KillCounter: construction, clearing and destruction.
#include <stdio.h>
#include <game/actor.h>
#include <game/kill_counter.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_PrintConsoleLine(const char* pcText, bool bDefaultColour);   // 0x005b2c20

KillCounter::KillCounter() {
    m_iWerewolfKills = 0;
    m_iTotalKills = 0;
    m_pKilledActors = new IteratedList;
}

KillCounter::~KillCounter() {
    Clear();
    delete m_pKilledActors;
}

void KillCounter::Clear() {
    for (IteratedList::Node* p = m_pKilledActors->GetFirst(); p; p = m_pKilledActors->GetNext()) {
        if (p->m_pData) delete (KillCounterNode*)p->m_pData;
        m_pKilledActors->RemoveNode(p);
    }
}

void KillCounter::RecordKill(MobileActor* pVictim) {
    Actor* pActor = ((Actor*)pVictim->m_pReference->m_pBaseObject)->GetBaseActor();
    KillCounterNode* pFound = 0;
    for (unsigned int i = 0; i < m_pKilledActors->m_uiCount; i++) {
        IteratedList::Node* p = m_pKilledActors->GetAt(i);
        if (p) {
            KillCounterNode* pNode = (KillCounterNode*)p->m_pData;
            if (pNode && pActor == pNode->m_pActor) {
                pFound = pNode;
                break;
            }
        }
    }
    if (!pFound) {
        pFound = new KillCounterNode;
        pFound->m_pActor = pActor;
        pFound->m_iCount = 1;
        m_pKilledActors->AddTail(pFound);
    } else {
        pFound->m_iCount++;
    }
    m_iTotalKills++;
    // Of these, the people killed as a werewolf.
    if (pVictim->m_cActorType == 1 && g_pWorldController->GetMobilePlayer()->GetFlagWerewolf()) m_iWerewolfKills++;
    // The console's ToggleKillStats.
    if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_KILL_STATS) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%s killed, total kills %d, werewolf kills %d.", pActor->GetObjectID(), m_iTotalKills, m_iWerewolfKills);
        UI_PrintConsoleLine(pcBuffer, false);
    }
}

int KillCounter::GetKillCount(Actor* pActor) {
    KillCounterNode* pFound = 0;
    for (unsigned int i = 0; i < m_pKilledActors->m_uiCount; i++) {
        IteratedList::Node* p = m_pKilledActors->GetAt(i);
        if (p) {
            KillCounterNode* pNode = (KillCounterNode*)p->m_pData;
            if (pNode && pActor == pNode->m_pActor) {
                pFound = pNode;
                break;
            }
        }
    }
    if (pFound) return pFound->m_iCount;
    return 0;
}
