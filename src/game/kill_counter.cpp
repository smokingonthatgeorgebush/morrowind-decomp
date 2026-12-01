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
