// TES3::DialogueInfo: load-time links and the condition list.
#include <stdlib.h>
#include <game/dialogue.h>
#include <string.h>
#include <windows.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

void DialogueInfo::UnloadId() {
    if (m_pLoadLinkNode) {
        free(m_pLoadLinkNode->m_pcName);
        m_pLoadLinkNode->m_pcName = 0;
        m_pLoadLinkNode->m_pcPrevious = 0;
        m_pLoadLinkNode->m_pcNext = 0;
        delete m_pLoadLinkNode;
        m_pLoadLinkNode = 0;
    }
}

DialogueCondition* DialogueInfo::FindCondition(int iType) {
    for (DialogueCondition* p = m_pConditions; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

// The one before it is found by type.
// NOT MATCHING YET (0x004aeb60): the original reloads the type (a dead
// `mov eax,[esi]`) before each delete (78 bytes vs 74). Tried: a destructor,
// an inline helper with an empty switch or if on the type, and `#include <new>`
// (the exception-state idiom; no change).
void DialogueInfo::RemoveCondition(DialogueCondition* pCondition) {
    int iType = pCondition->m_iType;
    DialogueCondition* pPrevious = 0;
    for (DialogueCondition* p = m_pConditions; p; p = p->m_pNext) {
        if (p->m_iType == iType) {
            if (pPrevious) {
                pPrevious->m_pNext = pCondition->m_pNext;
                delete pCondition;
                return;
            }
            break;
        }
        pPrevious = p;
    }
    m_pConditions = pCondition->m_pNext;
    delete pCondition;
}

inline void DialogueInfo::AppendCondition(DialogueCondition* pCondition) {
    DialogueCondition* pLast = m_pConditions;
    if (pLast) {
        while (pLast->m_pNext) pLast = pLast->m_pNext;
        pLast->m_pNext = pCondition;
    } else {
        m_pConditions = pCondition;
    }
}

DialogueCondition* DialogueInfo::SetActorCondition(Actor* pActor) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_ACTOR);
    if (pCondition) {
        pCondition->m_pValue = pActor;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_ACTOR, pActor);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetRaceCondition(Race* pRace) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_RACE);
    if (pCondition) {
        pCondition->m_pValue = pRace;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_RACE, pRace);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetClassCondition(Class* pClass) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CLASS);
    if (pCondition) {
        pCondition->m_pValue = pClass;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_CLASS, pClass);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetNPCFactionCondition(Faction* pFaction) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_NPC_FACTION);
    if (pCondition) {
        pCondition->m_pValue = pFaction;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_NPC_FACTION, pFaction);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetCellCondition(Cell* pCell) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CELL);
    if (pCondition) {
        pCondition->m_pValue = pCell;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_CELL, pCell);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetPCFactionCondition(Faction* pFaction) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_PC_FACTION);
    if (pCondition) {
        pCondition->m_pValue = pFaction;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_PC_FACTION, pFaction);
    AppendCondition(pCondition);
    return pCondition;
}

DialogueCondition* DialogueInfo::SetSoundPathCondition(char* pcPath) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_SOUND_PATH);
    if (pCondition) {
        pCondition->m_pValue = pcPath;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_SOUND_PATH, pcPath);
    AppendCondition(pCondition);
    return pCondition;
}

char* DialogueInfo::GetSoundPathCondition() {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_SOUND_PATH);
    if (pCondition) return (char*)pCondition->m_pValue;
    return 0;
}

DialogueCondition* DialogueInfo::SetConditional(const DialogueConditional* pConditional, int iIndex) {
    DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CONDITIONAL + iIndex);
    if (pCondition) {
        *(DialogueConditional*)pCondition->m_pValue = *pConditional;
        return pCondition;
    }
    pCondition = new DialogueCondition(DIALOGUE_CONDITION_CONDITIONAL + iIndex, pConditional);
    AppendCondition(pCondition);
    return pCondition;
}

// Only a response someone has given is saved.
bool DialogueInfo::SaveRecordSpecific(TES3File* pFile) {
    if (m_pFirstHeardFrom) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        WriteFileHeader(pFile);
        pFile->WriteChunkData('MANI', m_pLoadLinkNode->m_pcName, lstrlenA(m_pLoadLinkNode->m_pcName) + 1);
        strcpy(pcBuffer, m_pFirstHeardFrom->GetObjectID());
        pFile->WriteChunkData('TDCA', pcBuffer, lstrlenA(pcBuffer) + 1);
        pFile->EndRecord();
    }
    return true;
}

static inline Dialogue* FindOwningDialogue(DialogueInfo* pInfo) {
    IteratedList* pDialogues = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
    for (IteratedList::Node* pNode = pDialogues->GetFirst(); pNode; pNode = pDialogues->GetNext()) {
        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
        for (IteratedList::Node* pEntry = pDialogue->m_kInfos.GetFirst(); pEntry; pEntry = pDialogue->m_kInfos.GetNext()) {
            if (pEntry->m_pData == pInfo) return pDialogue;
        }
    }
    return 0;
}

void DialogueInfo::SetFirstHeardFrom(Actor* pActor) {
    if (pActor && pActor->IsActorInstance()) pActor = pActor->GetBaseActor();
    if (!m_pFirstHeardFrom || !pActor) {
        if (m_ucType == DIALOGUE_TOPIC) {
            Dialogue* pDialogue = FindOwningDialogue(this);
            if (pDialogue) pDialogue->SetObjectModified(true);
        }
        if (pActor) SetObjectModified(true);
        else SetObjectModified(false);
        m_pFirstHeardFrom = pActor;
    }
}

void FreeAllLoadLinks() {
    IteratedList* pDialogues = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
    for (IteratedList::Node* pNode = pDialogues->GetFirst(); pNode; pNode = pDialogues->GetNext()) {
        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
        if (pDialogue->GetModified()) {
            for (IteratedList::Node* pEntry = pDialogue->m_kInfos.GetFirst(); pEntry; pEntry = pDialogue->m_kInfos.GetNext()) {
                ((DialogueInfo*)pEntry->m_pData)->UnloadId();
            }
        }
    }
}
