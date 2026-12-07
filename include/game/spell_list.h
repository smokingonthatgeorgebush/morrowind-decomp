// SpellList: the spells an actor knows (MWSE layout).
#ifndef GAME_SPELL_LIST_H
#define GAME_SPELL_LIST_H

#include <game/iterated_list.h>

class Spell;
class NonDynamicData;
class TES3File;

class SpellList {
public:
    SpellList();                            // 0x004ac610
    ~SpellList();                           // 0x004ac640
    void RemoveAll();                       // 0x004ac6e0: frees the ids if unresolved
    void CopyFrom(SpellList* pFrom);        // 0x004aca60: working name
    void Save(TES3File* pFile);             // 0x004ac8f0: one NPCS per spell
    bool AddByID(const char* pcID);         // 0x004ac750
    void ResolveIDs(NonDynamicData* pData, int iUnused);   // 0x004ac980: working name
    bool AddByObject(Spell* pSpell);        // 0x004ac880: only SPEL records; false if already there
    Spell* GetCheapest();                   // 0x004acb90: lowest-cost castable spell
    bool ContainsObject(Spell* pSpell);     // 0x004acb50
    void RemoveByObject(Spell* pSpell);     // 0x004acbe0

    // MWSE has an int here; the code reads and writes one byte. Adding a
    // spell sets it, and ContainsObject does not search while it is clear.
    bool m_bHasSpells;       // +0x00
    char m_pad01[3];
    IteratedList m_kList;    // +0x04: Spell*
};
MW_ASSERT_OFFSET(SpellList, m_kList, 0x04);

#endif // GAME_SPELL_LIST_H
