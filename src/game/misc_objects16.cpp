// Faction reactions.
#include <mw/common.h>

class Faction;
struct FactionReaction {
    Faction* m_pFaction;   // +0x00
    int m_iReaction;       // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    FactionReaction* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};

class Faction {
public:
    bool GetPlayerJoined() { return (m_uiFlags & 1) != 0; }
    bool GetPlayerExpelled() { return (m_uiFlags >> 1) & 1; }
    int GetLowestJoinedReaction(Faction** ppFaction);
    int GetHighestJoinedReaction(Faction** ppFaction);
    char m_pad000[0x280];
    StlList m_kReactions;      // +0x280
    char m_pad284[0x29C - 0x284];
    unsigned int m_uiFlags;    // +0x29C: bit 0 joined, bit 1 expelled
};

int Faction::GetLowestJoinedReaction(Faction** ppFaction) {
    int iLowest = 0x7FFFFFFF;
    for (ListNode* p = m_kReactions.FUN_0047e710(); p; p = m_kReactions.FUN_0047e720()) {
        FactionReaction* pReaction = p->m_pData;
        Faction* pFaction = pReaction->m_pFaction;
        if (pFaction->GetPlayerJoined() && !pFaction->GetPlayerExpelled() && pReaction->m_iReaction < iLowest) {
            iLowest = pReaction->m_iReaction;
            if (ppFaction) *ppFaction = pFaction;
        }
    }
    if (iLowest == 0x7FFFFFFF) return 0;
    return iLowest;
}

int Faction::GetHighestJoinedReaction(Faction** ppFaction) {
    int iHighest = 0x80000000;
    for (ListNode* p = m_kReactions.FUN_0047e710(); p; p = m_kReactions.FUN_0047e720()) {
        FactionReaction* pReaction = p->m_pData;
        Faction* pFaction = pReaction->m_pFaction;
        if (pFaction->GetPlayerJoined() && !pFaction->GetPlayerExpelled() && pReaction->m_iReaction > iHighest) {
            iHighest = pReaction->m_iReaction;
            if (ppFaction) *ppFaction = pFaction;
        }
    }
    if (iHighest == 0x80000000) return 0;
    return iHighest;
}

