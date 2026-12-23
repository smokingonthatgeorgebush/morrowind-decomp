// TES3::Race: a race record (MWSE layout).
#ifndef GAME_RACE_H
#define GAME_RACE_H

#include <game/object.h>

class BodyPart;
class SpellList;

struct RaceSkillBonus {
    int m_iSkill;                  // +0x00
    unsigned int m_uiBonus;        // +0x04
};

struct RaceBaseAttribute {
    unsigned int m_uiMale;         // +0x00
    unsigned int m_uiFemale;       // +0x04
};

struct RaceHeightWeight {
    float m_fMale;                 // +0x00
    float m_fFemale;               // +0x04
};

class Race : public BaseObject {
public:
    Race();                                    // 0x004a7530
    IteratedList* GetAbilitiesList();          // 0x004a7760: &m_pAbilities->m_kList
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a7920
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a7810
    void ClearBodyParts();                     // 0x004a7770: zeroes m_apBodyParts
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a7cd0
    // 1.0 for anything but 0 (male) and 1 (female). Working names.
    float GetHeight(int iFemale);              // 0x004a7ea0
    float GetWeightScale(int iFemale);         // 0x004a7ec0
    BodyPart* GetBodyPart(int iFemale, int iVampire, int iPart);   // 0x004a7790
    void SetBodyPart(int iFemale, int iVampire, int iPart, BodyPart* pPart);   // 0x004a77e0
    const char* LoadDescription();             // 0x004a7a90
    void ReadDescription();                    // 0x004a7ac0: from the source file
    void FreeDescription();                    // 0x004a7c90
    void CopyFrom(Race* pFrom);                // 0x004a7d40: working name

    char m_szID[32];                           // +0x010
    char m_szName[32];                         // +0x030
    RaceSkillBonus m_akSkillBonuses[7];        // +0x050
    RaceBaseAttribute m_akBaseAttributes[8];   // +0x088
    RaceHeightWeight m_kHeight;                // +0x0C8
    RaceHeightWeight m_kWeight;                // +0x0D0
    unsigned int m_uiFlags;                    // +0x0D8: bit 0 playable, bit 1 beast
    bool GetBeast() { return (m_uiFlags >> 1) & 1; }   // working name
    SpellList* m_pAbilities;                   // +0x0DC
    char* m_pcDescription;                     // +0x0E0
    unsigned int m_uiDescriptionFileOffset;    // +0x0E4
    // [female][vampire][part]: head, hair, neck, chest, groin, hands, wrist,
    // forearm, upper arm, foot, ankle, knee, upper leg, clavicle, tail.
    BodyPart* m_apBodyParts[2][2][15];         // +0x0E8
};
MW_ASSERT_OFFSET(Race, m_akBaseAttributes, 0x88);
MW_ASSERT_OFFSET(Race, m_pcDescription, 0xE0);
MW_ASSERT_OFFSET(Race, m_apBodyParts, 0xE8);
MW_ASSERT_SIZE(Race, 0x1D8);

#endif // GAME_RACE_H
