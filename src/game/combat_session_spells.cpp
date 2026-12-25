// CombatSession: the known spells, and letting go of it all.
#include <game/combat_session.h>
#include <game/actor.h>
#include <game/iterated_list.h>
#include <game/magic.h>

CombatSession::~CombatSession() {
    if (m_pSelectedWeapon) {
        m_iUnknown14 = 0;
        delete m_pSelectedWeapon;
        m_pSelectedWeapon = 0;
    }
    if (m_pSelectedShield) {
        delete m_pSelectedShield;
        m_pSelectedShield = 0;
    }
    if (m_pRecord) {
        delete m_pRecord;
        m_pRecord = 0;
    }
    m_kSpells.clear();
}

static inline bool Contains(std::list<CombatSpell>& kSpells, Spell* pSpell) {
    for (std::list<CombatSpell>::iterator it = kSpells.begin(); it != kSpells.end(); ++it) {
        if ((*it).m_pSpell == pSpell) return true;
    }
    return false;
}

static inline void AddSpell(std::list<CombatSpell>& kSpells, Spell* pSpell) {
    CombatSpell kSpell(pSpell);
    if (!Contains(kSpells, pSpell)) kSpells.push_back(kSpell);
}

// Adds the spells that are not in the list yet.
void CombatSession::AddSpells(std::list<CombatSpell>& kSpells, IteratedList* pSpells) {   // 0x00538ae0
    if (!pSpells) return;
    IteratedList::Node* pCursor = pSpells->m_pCursor;
    for (IteratedList::Node* p = pSpells->GetFirst(); p; p = pSpells->GetNext()) {
        Spell* pSpell = (Spell*)p->m_pData;
        if (pSpell) AddSpell(kSpells, pSpell);
    }
    pSpells->m_pCursor = pCursor;
}
