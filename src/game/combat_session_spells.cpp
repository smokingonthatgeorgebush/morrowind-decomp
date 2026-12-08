// CombatSession: the known spells, and letting go of it all.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <algorithm>

CombatSession::~CombatSession() {
    if (m_pUnknown10) {
        m_iUnknown14 = 0;
        delete m_pUnknown10;
        m_pUnknown10 = 0;
    }
    if (m_pUnknown18) {
        delete m_pUnknown18;
        m_pUnknown18 = 0;
    }
    if (m_pUnknown24) {
        operator delete(m_pUnknown24);
        m_pUnknown24 = 0;
    }
    m_kSpells.clear();
}

// NOT MATCHING YET (0x00538ae0): the original keeps the list in ebx and copies
// the spell to the second argument's slot (160 bytes against 152). Tried:
// std::find, hand-written searches, an inline helper, a reference local.
void CombatSession::AddSpells(IteratedList* pSpells, std::list<Spell*>& kSpells) {
    if (!pSpells) return;
    IteratedList::Node* pCursor = pSpells->m_pCursor;
    for (IteratedList::Node* p = pSpells->GetFirst(); p; p = pSpells->GetNext()) {
        Spell* pSpell = (Spell*)p->m_pData;
        if (pSpell && std::find(kSpells.begin(), kSpells.end(), pSpell) == kSpells.end()) kSpells.push_back(pSpell);
    }
    pSpells->m_pCursor = pCursor;
}
