// TES3::SpellList: the spells an actor or birthsign has.
#include <game/magic.h>
#include <game/spell_list.h>

bool SpellList::AddByObject(Spell* pSpell) {
    if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) return false;
    m_bHasSpells = true;
    for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
        if (p->m_pData == pSpell) return false;
    }
    m_kList.AddTail(pSpell);
    return true;
}

bool SpellList::ContainsObject(Spell* pSpell) {
    if (m_bHasSpells) {
        for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
            if (p->m_pData == pSpell) return true;
        }
    }
    return false;
}

void SpellList::RemoveByObject(Spell* pSpell) {
    for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
        if (p->m_pData == pSpell) {
            m_kList.RemoveNode(p);
            return;
        }
    }
}
