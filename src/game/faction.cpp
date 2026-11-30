// TES3::Faction: reactions towards the factions the player has joined.
#include <game/faction.h>

int Faction::GetLowestJoinedReaction(Faction** ppFaction) {
    int iLowest = 0x7FFFFFFF;
    for (IteratedList::Node* p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
        FactionReaction* pReaction = (FactionReaction*)p->m_pData;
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
    for (IteratedList::Node* p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
        FactionReaction* pReaction = (FactionReaction*)p->m_pData;
        Faction* pFaction = pReaction->m_pFaction;
        if (pFaction->GetPlayerJoined() && !pFaction->GetPlayerExpelled() && pReaction->m_iReaction > iHighest) {
            iHighest = pReaction->m_iReaction;
            if (ppFaction) *ppFaction = pFaction;
        }
    }
    if (iHighest == 0x80000000) return 0;
    return iHighest;
}
