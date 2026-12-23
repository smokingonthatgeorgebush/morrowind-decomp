// TES3::Birthsign: a birthsign record (MWSE layout).
#ifndef GAME_BIRTHSIGN_H
#define GAME_BIRTHSIGN_H

#include <game/object.h>
#include <game/spell_list.h>

class Birthsign : public BaseObject {
public:
    IteratedList* GetSpellsList();             // 0x0050fcd0: &m_kSpells.m_kList
    Birthsign();                               // 0x004745c0
    void CopyFrom(Birthsign* pFrom);           // 0x00474ba0: working name
    virtual ~Birthsign();                      // 0x00474680
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x00474840
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x00474720
    virtual bool SaveObject(TES3File* pFile);           // 0x10 (override): 0x004c9850
    const char* GetDescription();              // 0x00474990
    void ReadDescription();                    // 0x004749b0: from the source file
    void FreeDescription();                    // 0x00474b70
    void ResolveSpells(NonDynamicData* pData); // 0x00474cd0: working name

    char m_szID[32];                           // +0x10
    char* m_pcName;                            // +0x30
    char* m_pcTexturePath;                     // +0x34
    char* m_pcDescription;                     // +0x38
    SpellList m_kSpells;                       // +0x3C
    unsigned int m_uiDescriptionFileOffset;    // +0x54
};
MW_ASSERT_OFFSET(Birthsign, m_pcDescription, 0x38);
MW_ASSERT_OFFSET(Birthsign, m_kSpells, 0x3C);
MW_ASSERT_SIZE(Birthsign, 0x58);

#endif // GAME_BIRTHSIGN_H
