// TES3::Faction: reactions towards the factions the player has joined.
#include <string.h>
#include <game/faction.h>
#include <game/world_controller.h>
#include <game/mobile.h>

int Faction::GetAdvancementPotential() {
    int iNextRank = m_iPlayerRank + 1;
    if (iNextRank < 10 && !GetPlayerExpelled()) {
        int iRank = 0;
        if (GetPlayerJoined()) iRank = iNextRank;
        if (strlen(m_aacRankNames[iRank])) {
            FactionRank* pRank = &m_akRanks[iRank];
            int iSkillCount = 0;
            int iSkillsMet = 0;
            bool bAttributes = false;
            bool bAttributesAndSkills = false;
            bool bFavouredSkill = false;
            bool bReputation = false;
            int iAttribute = m_aiAttributes[0];
            if (g_pWorldController->GetMobilePlayer()->m_akAttributes[iAttribute].GetBase() >= pRank->m_aiReqAttributes[0]) {
                iAttribute = m_aiAttributes[1];
                if (g_pWorldController->GetMobilePlayer()->m_akAttributes[iAttribute].GetBase() >= pRank->m_aiReqAttributes[1]) bAttributes = true;
            }
            for (int i = 0; i < 7; i++) {
                if (m_aiSkills[i] != -1) {
                    iSkillCount++;
                    SkillStatistic* pSkill = g_pWorldController->GetMobilePlayer()->GetSkillStatistic(m_aiSkills[i]);
                    if (pSkill->GetBase() >= pRank->m_aiReqSkills[0]) bFavouredSkill = true;
                    if (pSkill->GetBase() >= pRank->m_aiReqSkills[1]) iSkillsMet++;
                }
            }
            if (bFavouredSkill && ((iSkillCount >= 3 && iSkillsMet >= 3) || iSkillsMet == iSkillCount) && bAttributes) bAttributesAndSkills = true;
            if (m_iPlayerReputation >= pRank->m_iReqReputation) bReputation = true;
            if (bAttributesAndSkills && bReputation) return 3;
            if (bReputation) return 2;
            if (bAttributesAndSkills) return 1;
        }
    }
    return 0;
}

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
