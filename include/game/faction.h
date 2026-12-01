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

class Faction : public BaseObject {
public:
    bool GetPlayerJoined() { return (m_uiPlayerMembershipFlags & 1) != 0; }
    bool GetPlayerExpelled() { return (m_uiPlayerMembershipFlags >> 1) & 1; }
    // What the player meets for the next rank: 0 nothing, 1 the attributes
    // and skills, 2 the reputation, 3 both (MWSE AdvancementPotential).
    int GetAdvancementPotential();                       // 0x004ad420
    int GetLowestJoinedReaction(Faction** ppFaction);    // 0x004ad5e0
    int GetHighestJoinedReaction(Faction** ppFaction);   // 0x004ad650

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
