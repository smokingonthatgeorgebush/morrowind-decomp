// TES3::NPC: an NPC record (MWSE layout; MWSE's NPCBase adds no fields).
#ifndef GAME_NPC_H
#define GAME_NPC_H

#include <game/actor.h>
#include <game/spell_list.h>

class BodyPart;
class Class;
class Faction;
class Race;

// The ids the record names until they are resolved.
struct NPCLinkedObjectIDs {
    const char* m_pcRaceID;            // +0x00
    const char* m_pcClassID;           // +0x04
    const char* m_pcBirthsignID;       // +0x08
    const char* m_pcHeadID;            // +0x0C
    const char* m_pcHairID;            // +0x10
};

struct AIConfig {
    short m_sHello;                    // +0x00
    unsigned char m_ucFight;           // +0x02
    unsigned char m_ucFlee;            // +0x03
    unsigned char m_ucAlarm;           // +0x04
    char m_pad05[3];
    unsigned int m_uiMerchantFlags;    // +0x08
    IteratedList* m_pTravelDestinations;   // +0x0C
};
MW_ASSERT_SIZE(AIConfig, 0x10);

class NPC : public Actor {
public:
    bool IsGuard();                    // 0x004da5e0

    char* m_pcModel;                   // +0x6C
    char* m_pcName;                    // +0x70
    Script* m_pScript;                 // +0x74
    NPCLinkedObjectIDs* m_pLinkedObjectIDs;   // +0x78
    short m_sLevel;                    // +0x7C
    unsigned char m_aucAttributes[8];  // +0x7E
    unsigned char m_aucSkills[27];     // +0x86: SkillID
    unsigned char m_ucUnknownA1;       // +0xA1
    short m_sHealth;                   // +0xA2
    short m_sMagicka;                  // +0xA4
    short m_sFatigue;                  // +0xA6
    signed char m_cBaseDisposition;    // +0xA8
    unsigned char m_ucInitialReputation;   // +0xA9
    unsigned char m_ucFactionRank;     // +0xAA
    char m_cUnknownAB;                 // +0xAB
    int m_iBarterGold;                 // +0xAC
    Race* m_pRace;                     // +0xB0
    Class* m_pClass;                   // +0xB4
    Faction* m_pFaction;               // +0xB8
    BodyPart* m_pHead;                 // +0xBC
    BodyPart* m_pHair;                 // +0xC0
    SpellList m_kSpellList;            // +0xC4
    void* m_pAIPackageList;            // +0xDC
    AIConfig m_kAIConfig;              // +0xE0
};
MW_ASSERT_OFFSET(NPC, m_aucSkills, 0x86);
MW_ASSERT_OFFSET(NPC, m_kSpellList, 0xC4);
MW_ASSERT_SIZE(NPC, 0xF0);

// The 'guard' class, looked up the first time it is needed.
extern Class* g_pGuardClass;   // 0x007cdec0

#endif // GAME_NPC_H
