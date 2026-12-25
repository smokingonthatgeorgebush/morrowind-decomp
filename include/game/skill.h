// TES3::Skill records and the skill ids (MWSE SkillID), the index into the
// 27 skills.
#ifndef GAME_SKILL_H
#define GAME_SKILL_H

#include <game/object.h>

enum SkillID {
    SKILL_BLOCK = 0,
    SKILL_ARMORER = 1,
    SKILL_MEDIUM_ARMOR = 2,
    SKILL_HEAVY_ARMOR = 3,
    SKILL_BLUNT_WEAPON = 4,
    SKILL_LONG_BLADE = 5,
    SKILL_AXE = 6,
    SKILL_SPEAR = 7,
    SKILL_ATHLETICS = 8,
    SKILL_ENCHANT = 9,
    SKILL_DESTRUCTION = 10,
    SKILL_ALTERATION = 11,
    SKILL_ILLUSION = 12,
    SKILL_CONJURATION = 13,
    SKILL_MYSTICISM = 14,
    SKILL_RESTORATION = 15,
    SKILL_ALCHEMY = 16,
    SKILL_UNARMORED = 17,
    SKILL_SECURITY = 18,
    SKILL_SNEAK = 19,
    SKILL_ACROBATICS = 20,
    SKILL_LIGHT_ARMOR = 21,
    SKILL_SHORT_BLADE = 22,
    SKILL_MARKSMAN = 23,
    SKILL_MERCANTILE = 24,
    SKILL_SPEECHCRAFT = 25,
    SKILL_HAND_TO_HAND = 26,
    SKILL_COUNT = 27
};

// A skill's SKDT subrecord.
struct SkillData {
    int m_iGoverningAttribute;                 // +0x00
    int m_iSpecialization;                     // +0x04
    float m_afProgressActions[4];              // +0x08
};

class Skill : public BaseObject {
public:
    Skill();                                   // 0x004a8680
    virtual ~Skill();                          // 0x004a87a0
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004a8870
    void Clear();                              // 0x004a8730: working name
    void Copy(BaseObject* pFrom);              // 0x004a89b0: working name, in no vtable
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a87d0
    const char* LoadDescription();             // 0x004a8990
    void ReadDescription();                    // 0x004a8a80: from the source file
    void FreeDescription();                    // 0x004a8c60

    int GetSpecialization() { return m_iSpecialization; }

    int m_iSkill;                              // +0x10: SkillID
    int m_iGoverningAttribute;                 // +0x14
    int m_iSpecialization;                     // +0x18
    float m_afProgressActions[4];              // +0x1C
    char* m_pcDescription;                     // +0x2C
    unsigned int m_uiDescriptionFileOffset;    // +0x30
};
MW_ASSERT_OFFSET(Skill, m_pcDescription, 0x2C);
MW_ASSERT_SIZE(Skill, 0x34);

#endif // GAME_SKILL_H
