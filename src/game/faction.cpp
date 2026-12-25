// TES3::Faction: reactions towards the factions the player has joined.
#include <game/debug.h>
#include <game/data_handler.h>
#include <stdlib.h>
#include <string.h>
#include <game/faction.h>
#include <game/world_controller.h>
#include <game/mobile.h>
#include <stdio.h>
#include <game/game_setting.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <windows.h>
#include <game/tes3_file.h>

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

void Faction::SetPlayerExpelled(bool bExpelled) {
    char* pcMessage = g_kThreadSafeStringBuffer.Get();
    if (bExpelled) {
        m_uiPlayerMembershipFlags |= 2;
        sprintf(pcMessage, "%s%s", (const char*)g_pWorldController->GetGameSettingValue(GMST_sExpelledMessage), GetObjectID());
        UI_ShowMessageBox(pcMessage, 0, true);
    } else {
        m_uiPlayerMembershipFlags &= ~2;
    }
    UI_UpdateStatsPane();
}

void Faction::PromotePlayer() {
    if (!GetPlayerJoined()) {
        m_uiPlayerMembershipFlags |= 1;
        return;
    }
    int iRank = m_iPlayerRank;
    if (iRank < 9 && strlen(m_aacRankNames[iRank + 1])) m_iPlayerRank = iRank + 1;
}

void Faction::SetPlayerRank(int iRank) {
    if (!GetPlayerJoined()) m_uiPlayerMembershipFlags |= 1;
    if (iRank < 10 && strlen(m_aacRankNames[iRank])) m_iPlayerRank = iRank;
}

void Faction::DemotePlayer() {
    if (GetPlayerJoined() && m_iPlayerRank) m_iPlayerRank--;
}

int Faction::GetReaction(Faction* pFaction) {
    if (pFaction) {
        for (IteratedList::Node* p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
            FactionReaction* pReaction = (FactionReaction*)p->m_pData;
            if (pReaction->m_pFaction == pFaction) return pReaction->m_iReaction;
        }
    }
    return 0;
}

// A reaction of 0 removes the entry.
// NOT MATCHING YET (0x004ad720): the original copies this to ebp and branches
// before pushing esi and edi; here the pushes come first. Tried: early return,
// several loop and declaration shapes, the body in an inline helper behind the
// null check, the search as a helper, and the list through a pointer or getter.
void Faction::SetReaction(Faction* pFaction, int iReaction) {
    if (pFaction) {
        for (IteratedList::Node* p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
            FactionReaction* pReaction = (FactionReaction*)p->m_pData;
            if (pReaction->m_pFaction == pFaction) {
                if (!iReaction) {
                    m_kReactions.RemoveNode(p);
                    delete pReaction;
                } else {
                    pReaction->m_iReaction = iReaction;
                }
                SetObjectModified(true);
                return;
            }
        }
        if (iReaction) {
            FactionReaction* pReaction = new FactionReaction;
            pReaction->m_pFaction = pFaction;
            pReaction->m_iReaction = iReaction;
            m_kReactions.AddTail(pReaction);
        }
        SetObjectModified(true);
    }
}

// Original bug: when the faction has no entry but the list is not empty, the
// last entry is changed instead.
void Faction::ModReaction(Faction* pFaction, int iDelta) {
    if (pFaction && iDelta) {
        FactionReaction* pReaction = 0;
        IteratedList::Node* p;
        for (p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
            pReaction = (FactionReaction*)p->m_pData;
            if (pReaction->m_pFaction == pFaction) break;
        }
        if (!pReaction) {
            pReaction = new FactionReaction;
            pReaction->m_pFaction = pFaction;
            pReaction->m_iReaction = iDelta;
            m_kReactions.AddTail(pReaction);
        } else {
            pReaction->m_iReaction += iDelta;
            if (!pReaction->m_iReaction) {
                m_kReactions.RemoveNode(p);
                delete pReaction;
            }
        }
        SetObjectModified(true);
    }
}

int Faction::GetEffectivePlayerRank() {
    if (!GetPlayerJoined()) return -1;
    return m_iPlayerRank;
}

void Faction::ClearPlayerData() {
    m_iPlayerRank = 0;
    m_iPlayerReputation = 0;
    m_uiPlayerMembershipFlags = 0;
}

void Faction::SavePlayerData(FactionPlayerData* pData) {
    if (pData) {
        pData->m_iRank = m_iPlayerRank;
        pData->m_iReputation = m_iPlayerReputation;
        pData->m_uiFlags = m_uiPlayerMembershipFlags;
        strcpy(pData->m_szID, m_acObjectID);
    }
}

void Faction::LoadPlayerData(const FactionPlayerData* pData) {
    if (pData) {
        m_iPlayerRank = pData->m_iRank;
        m_iPlayerReputation = pData->m_iReputation;
        m_uiPlayerMembershipFlags = pData->m_uiFlags;
        if (m_iPlayerRank < 0) m_iPlayerRank = 0;
    }
}

bool Faction::HasNoPlayerData() {
    if (m_iPlayerRank) return false;
    if (m_iPlayerReputation) return false;
    return m_uiPlayerMembershipFlags ? false : true;
}

Faction::Faction() {
    memset(m_acObjectID, 0, sizeof(m_acObjectID));
    memset(m_acName, 0, sizeof(m_acName));
    memset(m_aacRankNames, 0, sizeof(m_aacRankNames));
    memset(m_aiAttributes, 0, 0xF0);   // up to the reactions
    memset(m_aiSkills, 0xFF, sizeof(m_aiSkills));
    m_iPlayerRank = 0;
    m_iPlayerReputation = 0;
    m_uiPlayerMembershipFlags = 0;
    m_kObjectType.m_iType = 'TCAF';
}

// Until the ids are resolved (shared strings clear), each reaction owns the
// other faction's id.
Faction::~Faction() {
    while (m_kReactions.m_uiCount) {
        FactionReaction* pReaction = (FactionReaction*)m_kReactions.GetFirst()->m_pData;
        m_kReactions.RemoveData(pReaction);
        if (!GetSharedStrings()) free(pReaction->m_pFaction);
        delete pReaction;
    }
}

// An ANAM and INTV pair for each reaction to a faction that still exists.
bool Faction::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_acObjectID, lstrlenA(m_acObjectID) + 1);
    pFile->WriteChunkData('MANF', m_acName, lstrlenA(m_acName) + 1);
    for (int i = 0; i < 10; i++) {
        if (strlen(m_aacRankNames[i])) pFile->WriteChunkData('MANR', m_aacRankNames[i], 32);
    }
    pFile->WriteChunkData('TDAF', m_aiAttributes, 0xF0);
    for (IteratedList::Node* p = m_kReactions.GetFirst(); p; p = m_kReactions.GetNext()) {
        FactionReaction* pReaction = (FactionReaction*)p->m_pData;
        if (!pReaction->m_pFaction->GetDeleted() && strlen(pReaction->m_pFaction->m_acObjectID)) {
            pFile->WriteChunkData('MANA', pReaction->m_pFaction->m_acObjectID, strlen(pReaction->m_pFaction->m_acObjectID));
            pFile->WriteChunkData('VTNI', &pReaction->m_iReaction, 4);
        }
    }
    pFile->EndRecord();
    return true;
}

// An ANAM waits in the string buffer until the INTV that goes with it.
bool Faction::LoadObjectSpecific(TES3File* pFile) {
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (pFile->GetFirstSubrecord() != 'TCAF') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iRank = 0;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
            switch (iTag) {
            case 'MANA':
                memset(pcBuffer, 0, 0x200);
                pFile->ReadChunkData(pcBuffer, 32);
                break;
            case 'EMAN':
                pFile->ReadChunkData(m_acObjectID, 32);
                break;
            case 'ELED':
                SetDeleted(true);
                break;
            case 'MANF':
                pFile->ReadChunkData(m_acName, 32);
                break;
            case 'VTNI': {
                FactionReaction* pReaction = new FactionReaction;
                pFile->ReadChunkData(&pReaction->m_iReaction, 0);
                pReaction->m_pFaction = (Faction*)calloc(1, strlen(pcBuffer) + 1);
                strcpy((char*)pReaction->m_pFaction, pcBuffer);
                m_kReactions.AddTail(pReaction);
                break;
            }
            case 'TDAF':
                memset(m_aiAttributes, 0, 0xF0);
                pFile->ReadChunkData(m_aiAttributes, 0xF0);
                break;
            case 'MANR':
                pFile->ReadChunkData(m_aacRankNames[iRank++], 32);
                break;
            }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

// FindFaction walks the same list the caller is part way through, so its
// position is put back afterwards. Unknown factions are dropped.
void Faction::ResolveReactions(NonDynamicData* pData) {
    SetSharedStrings(true);
    IteratedList::Node* pCurrent = pData->m_pFactions->m_pCursor;
    for (IteratedList::Node* pNode = m_kReactions.GetFirst(); pNode; pNode = m_kReactions.GetNext()) {
        FactionReaction* pReaction = (FactionReaction*)pNode->m_pData;
        char* pcID = (char*)pReaction->m_pFaction;
        Faction* pFaction = pData->FindFaction(pcID);
        if (!pFaction) ReportWarning("Faction \"%s\" not found for reaction of faction \"%s\".\r\n", pcID, m_acObjectID);
        free(pReaction->m_pFaction);
        if (pFaction) {
            pReaction->m_pFaction = pFaction;
        } else {
            m_kReactions.RemoveData(pReaction);
            delete pReaction;
        }
    }
    pData->m_pFactions->m_pCursor = pCurrent;
}
