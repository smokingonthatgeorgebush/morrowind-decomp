// The three kinds of magic source (spells, enchantments, potions) and
// MagicSourceCombo, the (source, kind) pair that refers to one of them.
#ifndef GAME_MAGIC_H
#define GAME_MAGIC_H

#include <game/object.h>

class Alchemy;

enum MagicSourceType {
    MAGIC_SOURCE_NONE = 0,
    MAGIC_SOURCE_SPELL = 1,
    MAGIC_SOURCE_ENCHANTMENT = 2,
    MAGIC_SOURCE_ALCHEMY = 3
};

enum SpellCastType {
    SPELL_CAST_SPELL = 0,
    SPELL_CAST_ABILITY = 1,
    SPELL_CAST_BLIGHT = 2,
    SPELL_CAST_DISEASE = 3,
    SPELL_CAST_CURSE = 4,
    SPELL_CAST_POWER = 5
};

enum EnchantmentCastType {
    ENCHANTMENT_CAST_ONCE = 0,
    ENCHANTMENT_CAST_ON_STRIKE = 1,
    ENCHANTMENT_CAST_ON_USE = 2,
    ENCHANTMENT_CAST_CONSTANT = 3
};

// The 32-byte effect of an older ENAM and SPDT layout.
struct OldEffect {
    OldEffect() {
        m_iEffectID = -1;
        m_iSkillID = -1;
        m_iAttributeID = -1;
        m_iRangeType = -1;
        m_iRadius = 0;
        m_iDuration = 0;
        m_iMagnitudeMin = 0;
        m_iMagnitudeMax = 0;
    }
    int m_iEffectID;
    int m_iSkillID;
    int m_iAttributeID;
    int m_iRangeType;
    int m_iRadius;
    int m_iDuration;
    int m_iMagnitudeMin;
    int m_iMagnitudeMax;
};
MW_ASSERT_SIZE(OldEffect, 0x20);

// MWSE Spell. The effects (8 x 0x18 bytes from +0x34) are not declared yet.
// One effect of a spell, enchantment or potion (MWSE Effect).
struct Effect {
    Effect() {
        m_sEffectID = -1;
        m_cSkillID = -1;
        m_cAttributeID = -1;
        m_cRangeType = -1;
        m_iRadius = 0;
        m_iDuration = 0;
        m_iMagnitudeMin = 0;
        m_iMagnitudeMax = 0;
    }

    short m_sEffectID;            // +0x00: -1 unused
    signed char m_cSkillID;       // +0x02
    signed char m_cAttributeID;   // +0x03
    signed char m_cRangeType;     // +0x04: self, touch, target (the code writes a byte)
    int m_iRadius;                // +0x08
    int m_iDuration;              // +0x0C
    int m_iMagnitudeMin;          // +0x10
    int m_iMagnitudeMax;          // +0x14

    // The magicka cost: the mean magnitude times the duration and a tenth of
    // the base cost, plus radius times a twentieth of it; half again on
    // target; then fEffectCostMult. Effects applied once count their
    // duration as given, the rest as at least 1.
    static float CalculateCost(const Effect* pEffect);   // 0x004aa700 (cdecl)

    Effect& operator=(const Effect& kFrom) {
        m_sEffectID = kFrom.m_sEffectID;
        m_cSkillID = kFrom.m_cSkillID;
        m_cAttributeID = kFrom.m_cAttributeID;
        m_cRangeType = kFrom.m_cRangeType;
        m_iRadius = kFrom.m_iRadius;
        m_iDuration = kFrom.m_iDuration;
        m_iMagnitudeMin = kFrom.m_iMagnitudeMin;
        m_iMagnitudeMax = kFrom.m_iMagnitudeMax;
        return *this;
    }

    void Set(const OldEffect& kOld) {
        m_sEffectID = kOld.m_iEffectID;
        m_cSkillID = kOld.m_iSkillID;
        m_cAttributeID = kOld.m_iAttributeID;
        m_cRangeType = kOld.m_iRangeType;
        m_iRadius = kOld.m_iRadius;
        m_iDuration = kOld.m_iDuration;
        m_iMagnitudeMin = kOld.m_iMagnitudeMin;
        m_iMagnitudeMax = kOld.m_iMagnitudeMax;
    }
};
MW_ASSERT_SIZE(Effect, 0x18);

class MobileActor;
class NPC;

// The parts of a spell and of an enchantment that Copy assigns as one block.
// Working names.
struct SpellData {
    signed char m_cCastType;
    unsigned short m_usMagickaCost;
    Effect m_akEffects[8];
    unsigned short m_usFlags;
};

struct EnchantmentBlock {
    unsigned char m_ucCastType;
    unsigned short m_usChargeCost;
    unsigned short m_usMaxCharge;
    Effect m_akEffects[8];
    unsigned short m_usFlags;
};

class Spell : public Object {
public:
    signed char& GetCastTypeRef();   // 0x004195e0: m_cCastType
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004aa360
    Spell();                      // 0x004a9fd0
    virtual ~Spell();             // 0x004aa0e0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004aa280
    Effect* GetLeastProficientEffect(NPC* pNPC);              // 0x004aa850
    int GetLeastProficientSchool(NPC* pNPC);                  // 0x004aa910
    float CalculateCastChance(MobileActor* pCaster, bool bUnknown, int* piSchool);   // 0x004aa950: working name
    // Working names.
    bool HasOnlyUnflaggedTouchEffects();                      // 0x004aa1a0
    virtual void SetID(const char* pcID);                     // 0x28 (override): 0x004aa1e0
    void CalculateAutoCost(int iUnused);                      // 0x004aa680
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004aa7b0

    char* m_pcObjectID;           // +0x28
    char* m_pcName;               // +0x2C
    SpellData* GetData() { return (SpellData*)&m_cCastType; }
    signed char m_cCastType;      // +0x30 (SpellCastType)
    char m_pad31;
    unsigned short m_usMagickaCost;   // +0x32
    Effect m_akEffects[8];        // +0x34
    // MWSE has an unsigned int; the constructor ORs bit 0 into a byte, as for
    // Enchantment.
    unsigned short m_usSpellFlags; // +0xF4
    char m_padF6[2];
};
MW_ASSERT_OFFSET(Spell, m_cCastType, 0x30);
MW_ASSERT_SIZE(Spell, 0xF8);

// An enchantment's ENDT subrecord.
struct EnchantmentData {
    int m_iCastType;                   // +0x00
    int m_iChargeCost;                 // +0x04
    int m_iMaxCharge;                  // +0x08
    int m_iFlags;                      // +0x0C
};

class Enchantment : public Object {
public:
    Enchantment();                // 0x004aada0
    virtual ~Enchantment();       // 0x004aaea0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004aaf40
    // Working names.
    void CalculateAutoCost(int iUnused);                // 0x004ab2e0
    void CalculateEffectCost();                    // 0x004ab3f0: working name; sums the effect costs
    bool CanEnchant(Object* pObject);                   // 0x004ab360
    virtual void Copy(BaseObject* pFrom, int iUnused);  // 0x24 (override): 0x004ab530
    char* m_pcObjectID;           // +0x28
    unsigned char m_ucCastType;   // +0x2C (EnchantmentCastType)
    char m_pad2D;
    unsigned short m_usChargeCost;    // +0x2E
    unsigned short m_usMaxCharge;     // +0x30
    char m_pad32[2];
    Effect m_akEffects[8];        // +0x34
    // MWSE has an unsigned int; the constructor sets bit 0 with a byte OR,
    // which only a narrower field gives.
    unsigned short m_usFlags;     // +0xF4
    char m_padF6[2];
};
MW_ASSERT_OFFSET(Enchantment, m_ucCastType, 0x2C);
MW_ASSERT_SIZE(Enchantment, 0xF8);

struct MagicSourceCombo {
    Effect* GetSourceEffects();     // 0x00496fa0: the source's eight effects
    int GetSourceType();            // 0x0050f610: m_ucSourceType

    void Set(BaseObject* pSource, unsigned char ucType) {
        m_ucSourceType = ucType;
        m_pGeneric = pSource;
    }

    // Each sets the source and its type and returns this. Working names.
    MagicSourceCombo* SetSpell(Spell* pSpell);                      // 0x00496fc0
    MagicSourceCombo* SetEnchantment(Enchantment* pEnchantment);    // 0x00496fd0
    MagicSourceCombo* SetAlchemy(Alchemy* pAlchemy);                // 0x00496fe0

    union {
        BaseObject* m_pGeneric;
        Spell* m_pSpell;
        Enchantment* m_pEnchantment;
        Alchemy* m_pAlchemy;
    };                              // +0x00
    unsigned char m_ucSourceType;   // +0x04 (MagicSourceType)
};
MW_ASSERT_SIZE(MagicSourceCombo, 8);

#endif // GAME_MAGIC_H
