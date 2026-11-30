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

// MWSE Spell. The effects (8 x 0x18 bytes from +0x34) are not declared yet.
class Spell : public Object {
public:
    char* m_pcObjectID;           // +0x28
    char* m_pcName;               // +0x2C
    signed char m_cCastType;      // +0x30 (SpellCastType)
    char m_pad31;
    unsigned short m_usMagickaCost;   // +0x32
};
MW_ASSERT_OFFSET(Spell, m_cCastType, 0x30);

// MWSE Enchantment. The effects (from +0x34) are not declared yet.
class Enchantment : public Object {
public:
    char* m_pcObjectID;           // +0x28
    unsigned char m_ucCastType;   // +0x2C (EnchantmentCastType)
    char m_pad2D;
    unsigned short m_usChargeCost;    // +0x2E
    unsigned short m_usMaxCharge;     // +0x30
};
MW_ASSERT_OFFSET(Enchantment, m_ucCastType, 0x2C);

struct MagicSourceCombo {
    void Set(BaseObject* pSource, unsigned char ucType) {
        m_ucSourceType = ucType;
        m_pGeneric = pSource;
    }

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
