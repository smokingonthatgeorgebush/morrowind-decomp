// TES3::KillCounter: construction, clearing and destruction.
#include <game/kill_counter.h>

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
