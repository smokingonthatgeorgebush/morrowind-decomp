// TES3::NPC: an NPC record (MWSE layout; MWSE's NPCBase adds no fields).
#ifndef GAME_NPC_H
#define GAME_NPC_H

#include <game/ai_config.h>
#include <game/actor.h>
#include <game/spell_list.h>

class BodyPart;
class Class;
class Reference;
class Faction;
class Race;

// The ids the record names until they are resolved.
struct NPCLinkedObjectIDs {
    const char* m_pcRaceID;            // +0x00
    const char* m_pcClassID;           // +0x04
    const char* m_pcFactionID;         // +0x08
    const char* m_pcHeadID;            // +0x0C
    const char* m_pcHairID;            // +0x10
};

// Bits of AIConfig::m_uiMerchantFlags: what the actor offers (MWSE ServiceFlag).
enum ServiceFlag {
    SERVICE_BARTER_MASK = 0x27FF,      // any of the kinds of goods
    SERVICE_SPELLS = 0x800,
    SERVICE_TRAINING = 0x4000,
    SERVICE_SPELLMAKING = 0x8000,
    SERVICE_ENCHANTING = 0x10000,
    SERVICE_REPAIRS = 0x20000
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

struct NPCStats;

class NPC : public Actor {
public:
    NPC();                             // 0x004d5980
    virtual bool IsGuard();            // 0x164 (override): 0x004da5e0
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004d6350
    NPCStats* GetStats();              // 0x0050f930: (NPCStats*)&m_sLevel
    virtual bool SaveRecordSpecific(TES3File* pFile);         // 0x08 (override): 0x004d5f00
    virtual const char* GetRaceID();                          // 0x54 (override): 0x004d5ca0
    virtual const char* GetClassID();                         // 0x58 (override): 0x004d5cc0
    virtual const char* GetFactionID();                       // 0x5C (override): 0x004d5cf0
    virtual void ModReputation(int iDelta);                   // 0x90 (override): 0x004dae30
    // Working names.
    const char* GetHeadID();                                  // 0x004d5c40
    const char* GetHairID();                                  // 0x004d5c70
    void FreeAIPackages();                                    // 0x004d7310
    IteratedList* GetSpells();                                // 0x004d5ed0: the list in m_kSpellList
    void AddSpell(Spell* pSpell);                             // 0x004d7720
    void SetRaceID(const char* pcID);                         // 0x004d7750
    void SetClassID(const char* pcID);                        // 0x004d77d0
    void SetHeadID(const char* pcID);                         // 0x004d7830
    void SetHairID(const char* pcID);                         // 0x004d7890
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004d7340: a nonzero byte shares the AI packages
    virtual const char* GetModelPath();                       // 0x48 (override): 0x004d5df0
    virtual int ModDisposition(int iDelta);                   // 0x80 (override): 0x004d5d20
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004d7120
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x004d80c0
    void AutoCalculate();                                     // 0x004d78f0: working name
    void ResolveLinkedObjects();                              // 0x004d7060: working name
    int CalculateDisposition(bool bClamp);                    // 0x004da330 (MWSE)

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

// An NPC placed in the world: its own disposition, reputation and inventory.
// NPC record statistics, from the level on (NPC +0x7C), as a getter returns them.
struct NPCStats {
    short m_sLevel;                    // +0x00
    unsigned char m_aucAttributes[8];  // +0x02
    unsigned char m_aucSkills[27];     // +0x0A
    unsigned char m_ucUnknown25;       // +0x25
    short m_sHealth;                   // +0x26
    short m_sMagicka;                  // +0x28
    short m_sFatigue;                  // +0x2A
    signed char m_cBaseDisposition;    // +0x2C
    unsigned char m_ucInitialReputation;   // +0x2D
    unsigned char m_ucFactionRank;     // +0x2E
};

class NPCInstance : public Actor {
public:
    NPCInstance();                                            // 0x004d82b0
    NPCInstance(NPC* pNPC, Reference* pReference);            // 0x004d8300
    NPCStats* GetStats();                                     // 0x0050f940: &m_pNPC->m_sLevel
    NPC* GetBaseNPC();                                        // 0x004daec0: m_pNPC
    virtual ~NPCInstance();                                   // 0x004d83d0
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004d8430
    virtual bool SaveRecordSpecific(TES3File* pFile);         // 0x08 (override): 0x004d9670
    virtual void ReevaluateEquipment();                       // 0x110 (override): 0x004d9a20
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004d9980
    // Working names.
    void SetAIData(void* pData, Reference* pReference);       // 0x004da210
    bool SetupBodyParts(Reference* pReference);               // 0x004d9e10: false without a body part manager
    void SetDispositionClamped(int iDisposition);             // 0x004da2e0
    void SetReputationClamped(int iReputation);               // 0x004da310
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004d9870
    virtual void SetDispositionRaw(int iDisposition);         // 0x7C (override): 0x004dafd0
    virtual void SetReputation(int iReputation);              // 0x88 (override): 0x004db010
    virtual void ModReputation(int iDelta);                   // 0x90 (override): 0x004db030
    virtual void SetDurability(int iDurability);              // 0xA4 (override): 0x004daf70
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x004da0f0

    NPC* m_pNPC;                        // +0x6C: the base record
    short m_sDisposition;               // +0x70
    unsigned char m_ucReputation;       // +0x72
    char m_pad73;
    void* m_pAIData;                    // +0x74: its current AI package config
};
MW_ASSERT_OFFSET(NPCInstance, m_pAIData, 0x74);

// AI data helpers shared by the actor records (working names); see also
// game/ai_config.h.
void ResolvePackages(IteratedList* pPackages);
void ResolvePackage(void* pData, IteratedList::Node* pNode);               // resolves one package; clears the node's data on failure
void CopyAIConfig(Actor* pActor, AIConfig* pTo, AIConfig* pFrom);         // 0x00491600
void FreeAIPackageList(IteratedList* pList, bool bShared);                // 0x00491730
IteratedList* CloneAIPackageList(IteratedList* pList, bool bShared);      // 0x00491760

// The 'guard' class, looked up the first time it is needed.
extern Class* g_pGuardClass;   // 0x007cdec0

#endif // GAME_NPC_H
