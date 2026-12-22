// TES3::DialogueInfo: load-time links and the condition list.
#include <stdlib.h>
#include <game/dialogue.h>
#include <string.h>
#include <windows.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>
#include <game/ui.h>
#include <game/script.h>
#include <game/mobile.h>
#include <game/reference.h>

DialogueInfo::DialogueInfo() {
    m_pLoadLinkNode = new DialogueLoadLinkNode;
    m_pLoadLinkNode->m_pcName = (char*)calloc(3, 32);
    m_pLoadLinkNode->m_pcPrevious = m_pLoadLinkNode->m_pcName + 32;
    m_pLoadLinkNode->m_pcNext = m_pLoadLinkNode->m_pcName + 64;
    memset(&m_ucType, 0, 12);
    memset(g_akDialogueLoadConditionals, 0, sizeof(g_akDialogueLoadConditionals));
    m_cNPCRank = -1;
    m_cPCRank = -1;
    m_cNPCSex = -1;
    g_pDialogueLoadActor = 0;
    g_pDialogueLoadRace = 0;
    g_pDialogueLoadClass = 0;
    g_pDialogueLoadNPCFaction = 0;
    g_pDialogueLoadCell = 0;
    g_pcDialogueLoadSoundPath = 0;
    g_pDialogueLoadPCFaction = 0;
    m_lFileOffset = 0;
    m_pFirstHeardFrom = 0;
    m_pConditions = 0;
    m_kObjectType.m_iType = 'OFNI';
}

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

void DialogueInfo::ConditionInfoToMemberVars() {
    for (int i = 0; i < 13; i++) {
        DialogueCondition* pCondition = FindCondition(i);
        switch (i) {
        case DIALOGUE_CONDITION_ACTOR:
            g_pDialogueLoadActor = pCondition ? (Actor*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_RACE:
            g_pDialogueLoadRace = pCondition ? (Race*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_CLASS:
            g_pDialogueLoadClass = pCondition ? (Class*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_NPC_FACTION:
            g_pDialogueLoadNPCFaction = pCondition ? (Faction*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_CELL:
            g_pDialogueLoadCell = pCondition ? (Cell*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_PC_FACTION:
            g_pDialogueLoadPCFaction = pCondition ? (Faction*)pCondition->m_pValue : 0;
            break;
        case DIALOGUE_CONDITION_SOUND_PATH:
            g_pcDialogueLoadSoundPath = pCondition ? (char*)pCondition->m_pValue : 0;
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            if (pCondition) {
                g_akDialogueLoadConditionals[i - 7] = *(DialogueConditional*)pCondition->m_pValue;
            } else {
                memset(&g_akDialogueLoadConditionals[i - 7], 0, sizeof(DialogueConditional));
            }
            break;
        default:
            ReportWarning("Need to add case statement for this condition in TES3TopicInfo ConditionInfoToMemberVars.");
        }
    }
}

// The conditionals look for type i + 7 when clearing, not i: an original slip.
// NOT MATCHING YET (0x004aed30): VC6 inlines RemoveCondition (860 bytes
// against 548), as in RemoveAllConditionData; the setters stay out of line
// as in the original.
void DialogueInfo::MemberVarsToConditionInfo() {
    for (int i = 0; i < 13; i++) {
        switch (i) {
        case DIALOGUE_CONDITION_ACTOR:
            if (g_pDialogueLoadActor) {
                SetActorCondition(g_pDialogueLoadActor);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_ACTOR);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_RACE:
            if (g_pDialogueLoadRace) {
                SetRaceCondition(g_pDialogueLoadRace);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_RACE);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_CLASS:
            if (g_pDialogueLoadClass) {
                SetClassCondition(g_pDialogueLoadClass);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CLASS);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_NPC_FACTION:
            if (g_pDialogueLoadNPCFaction) {
                SetNPCFactionCondition(g_pDialogueLoadNPCFaction);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_NPC_FACTION);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_CELL:
            if (g_pDialogueLoadCell) {
                SetCellCondition(g_pDialogueLoadCell);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CELL);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_PC_FACTION:
            if (g_pDialogueLoadPCFaction) {
                SetPCFactionCondition(g_pDialogueLoadPCFaction);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_PC_FACTION);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case DIALOGUE_CONDITION_SOUND_PATH:
            if (g_pcDialogueLoadSoundPath) {
                SetSoundPathCondition(g_pcDialogueLoadSoundPath);
            } else {
                DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_SOUND_PATH);
                if (pCondition) RemoveCondition(pCondition);
            }
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            if (g_akDialogueLoadConditionals[i - 7].m_ucType) {
                SetConditional(&g_akDialogueLoadConditionals[i - 7], i - 7);
            } else {
                DialogueCondition* pCondition = FindCondition(i + 7);
                if (pCondition) {
                    delete pCondition->m_pValue;
                    RemoveCondition(pCondition);
                }
            }
            break;
        default:
            ReportWarning("Need to add case statement for this condition in TES3TopicInfo MemberVarsToConditionInfo.");
        }
    }
}

// NOT MATCHING YET (0x004aea20): VC6 inlines RemoveCondition into every case
// (572 bytes against 320), where the original calls it and inlines only
// FindCondition (out of line again from the sound path case on). Defining
// this before RemoveCondition does not stop it; RemoveCondition itself does
// not match yet, and its real form is probably what keeps it out of line.
void DialogueInfo::RemoveAllConditionData() {
    while (m_pConditions) {
        int iType = m_pConditions->m_iType;
        switch (iType) {
        case DIALOGUE_CONDITION_ACTOR: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_ACTOR);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_RACE: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_RACE);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_CLASS: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CLASS);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_NPC_FACTION: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_NPC_FACTION);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_CELL: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_CELL);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_PC_FACTION: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_PC_FACTION);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case DIALOGUE_CONDITION_SOUND_PATH: {
            DialogueCondition* pCondition = FindCondition(DIALOGUE_CONDITION_SOUND_PATH);
            if (pCondition) RemoveCondition(pCondition);
            break;
        }
        case 7: case 8: case 9: case 10: case 11: case 12: {
            DialogueCondition* pCondition = FindCondition(iType);
            if (pCondition) {
                delete pCondition->m_pValue;
                RemoveCondition(pCondition);
            }
            break;
        }
        default:
            ReportWarning("Need to add case statement for this condition in TES3TopicInfo RemoveAllConditionData.");
        }
    }
}

// The one before it is found by type.
// NOT MATCHING YET (0x004aeb60): the original reloads the type (a dead
// `mov eax,[esi]`) before each delete (78 bytes vs 74). The original is
// never inlined into its callers (RemoveAllConditionData and
// MemberVarsToConditionInfo) where ours always is, so the real form is
// probably something VC6 will not inline. Tried: a destructor,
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

void DialogueInfo::RunScript(Reference* pReference) {
    if (pReference && pReference->GetAttachedMobileObject()) {
        unsigned int uiType = pReference->m_pBaseObject->m_kObjectType.Get();
        if (uiType == 0x41455243 || uiType == 0x5F43504E) {   // CREA, NPC_
            SetFirstHeardFrom((Actor*)pReference->m_pBaseObject);
        }
    }
    if (g_pcDialogueResultScript) {
        void* pCompiler = g_pWorldController->m_pMenuController->m_pScriptCompiler;
        g_pWorldController->m_pScriptCompileAndRun->DoCommand(pCompiler, g_pcDialogueResultScript, 2, pReference,
            pReference->GetScriptVariables(), this, FindOwningDialogue(this));
    }
}

bool Dialogue::AddToJournal(int iIndex, MobileActor* pActor) {
    bool bAdded = false;
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        if (pInfo->m_iDispositionOrJournalIndex == iIndex) {
            g_pWorldController->m_pJournalController->AddActiveInfo(this, pInfo);
            if (pInfo->m_ucType == DIALOGUE_JOURNAL && pInfo->GetText() && !pInfo->m_pFirstHeardFrom) {
                pInfo->SetFirstHeardFrom((Actor*)pActor->m_pReference->m_pBaseObject);
                g_pWorldController->m_pJournalHTML->UpdateJournal(pInfo, pActor);
            }
            bAdded = true;
            break;
        }
    }
    if (iIndex > m_iJournalIndex) m_iJournalIndex = iIndex;
    SetObjectModified(true);
    return bAdded;
}

// Whether position iPos of g_pcHyperlinkText is inside a marked link.
static inline bool IsInsideHyperlink(int iPos) {
    for (int j = iPos - 1; j >= 0; j--) {
        if (g_pcHyperlinkText[j] == '@') return true;
        if (g_pcHyperlinkText[j] == '#') break;
    }
    return false;
}

// NOT MATCHING YET (0x004b1fc0): same size; only the register choice
// differs (the original keeps the index in ebx, the topic length in ebp and
// the text length in edi; ours permutes them). Tried: all six declaration
// orders, an iEnd temporary (fixed the size), indexing instead of a pointer
// local, and inline helpers for the character classes.
void DialogueInfo::MarkTopicHyperlinks(const char* pcTopic) {
    if (!pcTopic || !g_pcHyperlinkText || !strlen(pcTopic)) return;
    int iTopicLength = strlen(pcTopic);
    int iTextLength = strlen(g_pcHyperlinkText);
    for (int i = 0; i <= iTextLength - iTopicLength; i++) {
        char* pc = g_pcHyperlinkText + i;
        unsigned char c = *pc;
        // Apostrophes (0x92, 0xB4) never start a topic.
        if (c == 0x92 || c == 0xB4) continue;
        if (!(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z') && c <= 0x80) continue;
        if (i) {
            unsigned char cPrevious = pc[-1];
            if (cPrevious != '"' && cPrevious != '\'' && cPrevious != ' ' && cPrevious != '\n'
                && cPrevious != 0x92 && cPrevious != 0xB4) continue;
        }
        if (_strnicmp(pc, pcTopic, iTopicLength)) continue;
        if (IsInsideHyperlink(i)) continue;
        int iEnd = i + iTopicLength;
        MarkHyperlink(i, iEnd);
        iTextLength = strlen(g_pcHyperlinkText);
        i = iEnd;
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
