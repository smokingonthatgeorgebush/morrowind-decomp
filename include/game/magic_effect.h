// TES3::MagicEffect: a magic effect record (MWSE layout).
#ifndef GAME_MAGIC_EFFECT_H
#define GAME_MAGIC_EFFECT_H

#include <game/object.h>

class MagicEffect : public BaseObject {
public:
    MagicEffect();
    virtual ~MagicEffect();
    void* GetBoltEffect();              // 0x004a9ed0: folded getter
    void ClearData();   // 0x004a8d20 (MWSE: clearData)
    void CopyFromLoading(MagicEffect* pFrom);   // 0x004a9990 (MWSE copyFromLoading)
    Sound* GetSpellFailureSound();   // 0x004a9f00: the school's, else "Spell Failure"
    const char* GetCastSoundID();
    const char* GetBoltSoundID();
    const char* GetHitSoundID();
    const char* GetAreaSoundID();

    int m_iID;                          // +0x10
    char* m_pcDescription;              // +0x14
    int m_iDescriptionFileOffset;       // +0x18
    char m_szIcon[32];                  // +0x1C
    char m_szParticleTexture[32];       // +0x3C
    char m_szCastSound[32];             // +0x5C
    char m_szBoltSound[32];             // +0x7C
    char m_szHitSound[32];              // +0x9C
    char m_szAreaSound[32];             // +0xBC
    // Visual-effect objects; they hold the objects' ids (heap strings)
    // until the ids are resolved.
    char* m_pcCastEffect;               // +0xDC
    char* m_pcBoltEffect;               // +0xE0
    char* m_pcHitEffect;                // +0xE4
    char* m_pcAreaEffect;               // +0xE8
    int m_iSchool;                      // +0xEC
    float m_fBaseMagickaCost;           // +0xF0
    unsigned int m_uiFlags;             // +0xF4
    int m_iLightingRed;                 // +0xF8
    int m_iLightingGreen;               // +0xFC
    int m_iLightingBlue;                // +0x100
    float m_fSize;                      // +0x104
    float m_fSpeed;                     // +0x108
    float m_fSizeCap;                   // +0x10C
};
MW_ASSERT_OFFSET(MagicEffect, m_pcDescription, 0x14);
MW_ASSERT_OFFSET(MagicEffect, m_szCastSound, 0x5C);
MW_ASSERT_OFFSET(MagicEffect, m_pcCastEffect, 0xDC);
MW_ASSERT_OFFSET(MagicEffect, m_iSchool, 0xEC);
MW_ASSERT_SIZE(MagicEffect, 0x110);

// The sounds an effect falls back on, per school: cast, bolt, hit, area.
extern const char* g_apcMagicSchoolSounds[6][4];   // 0x0079259c

// Magic effect flags (MWSE MagicEffect::Flag), by effect id in
// g_auiEffectFlags.
enum MagicEffectFlag {
    EFFECT_FLAG_TARGET_SKILL = 0x1,
    EFFECT_FLAG_TARGET_ATTRIBUTE = 0x2,
    EFFECT_FLAG_NO_DURATION = 0x4,
    EFFECT_FLAG_NO_MAGNITUDE = 0x8,
    EFFECT_FLAG_HARMFUL = 0x10,
    EFFECT_FLAG_CONTINUOUS_VFX = 0x20,
    EFFECT_FLAG_CAN_CAST_SELF = 0x40,
    EFFECT_FLAG_CAN_CAST_TOUCH = 0x80,
    EFFECT_FLAG_CAN_CAST_TARGET = 0x100,
    EFFECT_FLAG_ALLOW_SPELLMAKING = 0x200,
    EFFECT_FLAG_ALLOW_ENCHANTING = 0x400,
    EFFECT_FLAG_NEGATIVE_LIGHTING = 0x800,
    EFFECT_FLAG_APPLIED_ONCE = 0x1000,
    EFFECT_FLAG_NON_RECASTABLE = 0x4000,
    EFFECT_FLAG_ILLEGAL_DAEDRA = 0x8000,
    EFFECT_FLAG_UNREFLECTABLE = 0x10000,
    EFFECT_FLAG_CASTER_LINKED = 0x20000
};
extern unsigned int g_auiEffectFlags[];   // 0x00747d88

#endif // GAME_MAGIC_EFFECT_H
