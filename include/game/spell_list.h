// SpellList: the spells an actor knows (MWSE layout).
#ifndef GAME_SPELL_LIST_H
#define GAME_SPELL_LIST_H

#include <game/iterated_list.h>

class SpellList {
public:
    int m_iUnknown00;        // +0x00
    IteratedList m_kList;    // +0x04: Spell*
};
MW_ASSERT_OFFSET(SpellList, m_kList, 0x04);

#endif // GAME_SPELL_LIST_H
