// TES3::Faction (MWSE layout).
#ifndef GAME_FACTION_H
#define GAME_FACTION_H

#include <game/object.h>
#include <game/iterated_list.h>

class Faction;

// How a faction feels about another (one entry of Faction::m_kReactions).
struct FactionReaction {
    Faction* m_pFaction;   // +0x00
    int m_iReaction;       // +0x04
};

struct FactionRank {
    int m_aiReqAttributes[2];   // +0x00
    int m_aiReqSkills[2];       // +0x08
    int m_iReqReputation;       // +0x10
};

// What a savegame keeps of the player's standing. Working names.
struct FactionPlayerData {
    int m_iRank;                       // +0x00
    int m_iReputation;                 // +0x04
    unsigned int m_uiFlags;            // +0x08
    char m_szID[32];                   // +0x0C
};

class Faction : public BaseObject {
public:
    Faction();                                           // 0x004acc20
    void CopyFrom(Faction* pFrom);                       // 0x004ad110: working name
    virtual ~Faction();                                  // 0x004accf0
    virtual bool SaveRecordSpecific(TES3File* pFile);    // 0x08 (override): 0x004acda0
    virtual bool LoadObjectSpecific(TES3File* pFile);    // 0x04 (override): 0x004aceb0
    // Turns the loaded faction ids into pointers. Working name.
    void ResolveReactions(NonDynamicData* pData);        // 0x004ad050
    bool GetPlayerJoined() { return (m_uiPlayerMembershipFlags & 1) != 0; }   // 0x0050fb30 out of line
    bool GetPlayerExpelled() { return (m_uiPlayerMembershipFlags >> 1) & 1; }   // 0x0050fb40 out of line
    int GetPlayerReputation() { return m_iPlayerReputation; }   // 0x0050fb50 out of line
    void SetPlayerJoined();                              // 0x0050fb20: sets bit 0
    void SetPlayerReputation(int iReputation);           // 0x0050fb60
    void ModPlayerReputation(int iDelta);                // 0x0050fb70
    // What the player meets for the next rank: 0 nothing, 1 the attributes
    // and skills, 2 the reputation, 3 both (MWSE AdvancementPotential).
    int GetAdvancementPotential();                       // 0x004ad420
    int GetLowestJoinedReaction(Faction** ppFaction);    // 0x004ad5e0
    int GetHighestJoinedReaction(Faction** ppFaction);   // 0x004ad650
    // Working names.
    void SetPlayerExpelled(bool bExpelled);              // 0x004ad2e0
    void PromotePlayer();                                // 0x004ad360: joins first
    void SetPlayerRank(int iRank);                       // 0x004ad3b0
    void DemotePlayer();                                 // 0x004ad400
    int GetReaction(Faction* pFaction);                  // 0x004ad6c0
    void SetReaction(Faction* pFaction, int iReaction);  // 0x004ad720
    void ModReaction(Faction* pFaction, int iDelta);     // 0x004ad7c0
    int GetEffectivePlayerRank();                        // 0x004ad880: -1 before joining
    void ClearPlayerData();                              // 0x004ad8a0
    void SavePlayerData(FactionPlayerData* pData);       // 0x004ad8c0
    void LoadPlayerData(const FactionPlayerData* pData); // 0x004ad910
    bool HasNoPlayerData();                              // 0x004ad950

    char m_acObjectID[32];                 // +0x010
    char m_acName[32];                     // +0x030
    char m_aacRankNames[10][32];           // +0x050
    int m_aiAttributes[2];                 // +0x190
    FactionRank m_akRanks[10];             // +0x198
    int m_aiSkills[7];                     // +0x260
    int m_iUnknown27C;                     // +0x27C
    IteratedList m_kReactions;             // +0x280: FactionReaction*
    int m_iPlayerRank;                     // +0x294
    int m_iPlayerReputation;               // +0x298
    unsigned int m_uiPlayerMembershipFlags;   // +0x29C: bit 0 joined, bit 1 expelled
};
MW_ASSERT_OFFSET(Faction, m_kReactions, 0x280);
MW_ASSERT_OFFSET(Faction, m_uiPlayerMembershipFlags, 0x29C);

#endif // GAME_FACTION_H
