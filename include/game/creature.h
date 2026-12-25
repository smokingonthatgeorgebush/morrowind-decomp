// TES3::Creature: a creature record, and the instance placed in the world
// (MWSE layout).
#ifndef GAME_CREATURE_H
#define GAME_CREATURE_H

#include <game/actor.h>
#include <game/npc.h>

class Reference;
class Script;
class SpellList;

// The NPDT subrecord.
struct CreatureData {
    int m_iType;                       // +0x00
    int m_iLevel;                      // +0x04
    int m_aiAttributes[8];             // +0x08
    int m_iHealth;                     // +0x28
    int m_iMagicka;                    // +0x2C
    int m_iFatigue;                    // +0x30
    int m_iSoul;                       // +0x34
    int m_aiSkills[3];                 // +0x38: combat, magic, stealth
    int m_aiAttacks[3][2];             // +0x44: minimum and maximum
    int m_iBarterGold;                 // +0x5C
};
MW_ASSERT_SIZE(CreatureData, 0x60);

// The AIDT subrecord.
struct AIDataSubrecord {
    short m_sHello;                    // +0x00
    unsigned char m_ucFight;           // +0x02
    unsigned char m_ucFlee;            // +0x03
    unsigned char m_ucAlarm;           // +0x04
    char m_pad05[3];
    unsigned int m_uiMerchantFlags;    // +0x08
};
MW_ASSERT_SIZE(AIDataSubrecord, 0x0C);

class Creature : public Actor {
public:
    Creature();                                               // 0x0049c0c0
    virtual ~Creature();                                      // 0x0049c280
    virtual bool CanSwim();                                   // 0x168 (override): 0x0049c3a0
    virtual bool CanWalk();                                   // 0x16C (override): 0x0049c3b0
    bool IsFlyingNonBiped();                                  // 0x0049c3c0: working name
    virtual bool SaveRecordSpecific(TES3File* pFile);         // 0x08 (override): 0x0049c3f0
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x0049d1b0: a nonzero byte shares the AI packages
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x0049d030
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x0049cf70
    // Working names. A copy of a record shares its original's sound generator.
    Creature* GetSoundGenCreature();                          // 0x0049d190

    char* m_pcModel;                   // +0x6C
    char* m_pcName;                    // +0x70
    Script* m_pScript;                 // +0x74
    Creature* m_pSoundGen;             // +0x78: the id until resolved
    CreatureData m_kData;              // +0x7C
    SpellList* m_pSpellList;           // +0xDC
    IteratedList* m_pAIPackageList;    // +0xE0
    AIConfig* m_pAIConfig;             // +0xE4
};
MW_ASSERT_OFFSET(Creature, m_kData, 0x7C);
MW_ASSERT_OFFSET(Creature, m_pAIConfig, 0xE4);

// A creature placed in the world.
class CreatureInstance : public Actor {
public:
    CreatureInstance();                                                  // 0x0049d410
    CreatureInstance(Creature* pCreature, Reference* pReference);        // 0x0049d4f0
    virtual ~CreatureInstance();                                         // 0x0049d5f0
    virtual void Copy(BaseObject* pFrom, int iUnused);                   // 0x24 (override): 0x0049e8b0
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x0049f070
    virtual void ReevaluateEquipment();                                  // 0x110 (override): 0x0049ef60
    void SetAIData(void* pData, Reference* pReference);                  // 0x0049f090: working name
    // Working name (matched as ActorEffects::DetachSoundNode in scene_attachments.cpp).
    void DetachSoundNode(Reference* pReference);                         // 0x0049edd0
    void FUN_0049ea60(Reference* pReference);                            // 0x0049ea60
    // Working name (matched as ActorEffects::DetachEffectNode in scene_attachments.cpp).
    void DetachEffectNode(Reference* pReference);                        // 0x0049ee50
    void FUN_0049eed0(Reference* pReference);                            // 0x0049eed0: releases the node at +0x84
    void FUN_0049eb30(Reference* pReference);                            // 0x0049eb30: shows the readied shield
    void FUN_0049ec70(Reference* pReference);                            // 0x0049ec70: shows the carried light
    virtual void ResolveInternalIDs(NonDynamicData* pData);              // 0xE0 (override): 0x0049e9c0

    Creature* m_pCreature;             // +0x6C: the base record
    int m_iUnknown70;                  // +0x70
    NiPointer<NiRefObject> m_sp74;     // +0x74
    int m_iUnknown78;                  // +0x78
    NiPointer<NiRefObject> m_sp7C;     // +0x7C
    int m_iUnknown80;                  // +0x80
    NiPointer<NiRefObject> m_sp84;     // +0x84
    void* m_pAIData;                   // +0x88
};
MW_ASSERT_OFFSET(CreatureInstance, m_pAIData, 0x88);

#endif // GAME_CREATURE_H
