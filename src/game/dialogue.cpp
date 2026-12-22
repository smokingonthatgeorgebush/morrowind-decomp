// TES3::Dialogue: the built-in entries by type.
#include <game/dialogue.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/data_handler.h>
#include <game/actor.h>
#include <windows.h>
#include <game/debug.h>
#include <game/tes3_file.h>

Dialogue* GetDialogue(int iType, int iIndex) {
    if (iType >= 1 && iType <= 3 && iIndex >= 0 && iIndex < g_aiDialogueEntryCounts[iType]) return g_apDialogueEntries[iType][iIndex].m_pDialogue;
    return 0;
}

// For the player, anything but a voice line returns the first response already
// heard, without filtering.
DialogueInfo* Dialogue::GetFilteredInfo(Object* pActor, Reference* pReference, bool bUnknown) {
    if (m_kInfos.m_uiCount) {
        if (g_pWorldController && g_pWorldController->GetMobilePlayer() &&
            pReference == g_pWorldController->GetMobilePlayer()->m_pReference) {
            if (m_ucType != DIALOGUE_VOICE) {
                for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
                    DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
                    if (pInfo->m_pFirstHeardFrom) return pInfo;
                }
                return 0;
            }
            bUnknown = false;
        }
        if (!GetDeleted()) {
            for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
                DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
                if (pInfo->Filter(pActor, pReference, bUnknown, this)) return pInfo;
            }
        }
    }
    return 0;
}

void DialogueInfo::MarkHyperlink(int iStart, int iEnd) {
    int iLength = strlen(g_pcHyperlinkText);
    char* pcText = new char[iLength + 3];
    pcText[iLength + 2] = 0;
    strncpy(pcText, g_pcHyperlinkText, iStart);
    pcText[iStart] = '@';
    strncpy(pcText + iStart + 1, g_pcHyperlinkText + iStart, iEnd - iStart);
    pcText[iEnd + 1] = '#';
    strncpy(pcText + iEnd + 2, g_pcHyperlinkText + iEnd, iLength - iEnd);
    delete g_pcHyperlinkText;
    g_pcHyperlinkText = pcText;
}

Dialogue::Dialogue(unsigned char ucType) {
    m_pcName = 0;
    TES3_SetStringSlot(&m_pcName, 0);
    memset(&m_ucType, 0, sizeof(m_ucType));
    m_iJournalIndex = 0;
    m_ucType = ucType;
    m_kObjectType.m_iType = 'LAID';
}

void Dialogue::LoadInfoIDs() {
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        ((DialogueInfo*)pNode->m_pData)->LoadId();
    }
}

void Dialogue::FreeLoadLinks(int iUnused) {
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        pInfo->SetSharedStrings(true);
        if (pInfo->m_pLoadLinkNode) {
            free(pInfo->m_pLoadLinkNode->m_pcName);
            pInfo->m_pLoadLinkNode->m_pcName = 0;
            pInfo->m_pLoadLinkNode->m_pcPrevious = 0;
            pInfo->m_pLoadLinkNode->m_pcNext = 0;
            delete pInfo->m_pLoadLinkNode;
            pInfo->m_pLoadLinkNode = 0;
        }
    }
}

DialogueInfo* Dialogue::FindInfo(const char* pcID) {
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        if (pInfo && pInfo->m_pLoadLinkNode && pInfo->m_pLoadLinkNode->m_pcName &&
            !_stricmp(pcID, pInfo->m_pLoadLinkNode->m_pcName)) {
            return pInfo;
        }
    }
    return 0;
}

IteratedList::Node* Dialogue::FindInfoNode(const char* pcID) {
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        if (pInfo && pInfo->m_pLoadLinkNode && pInfo->m_pLoadLinkNode->m_pcName &&
            !_stricmp(pcID, pInfo->m_pLoadLinkNode->m_pcName)) {
            return pNode;
        }
    }
    return 0;
}

void ClearDialogueEntries() {
    for (int iType = 1; iType <= 3; iType++) {
        for (int i = 0; i < g_aiDialogueEntryCounts[iType]; i++) g_apDialogueEntries[iType][i].m_pDialogue = 0;
    }
}

// NOT MATCHING YET (0x004b2c30): right size; the mark count and first loop
// index are swapped between esi and edi. Tried: declaration order, a function
// scope index, a switch, and reusing or dropping the new-length local.
void StripHyperlinkMarks(char* pcText) {
    int iLength = strlen(pcText);
    int iMarks = 0;
    for (int i = 0; i < iLength; i++) {
        if (pcText[i] == '@' || pcText[i] == '#') iMarks++;
    }
    if (iMarks) {
        int iNewLength = iLength - iMarks;
        char* pcSource = pcText;
        for (int j = 0; j < iNewLength; j++) {
            while (*pcSource == '@' || *pcSource == '#') pcSource++;
            pcText[j] = *pcSource++;
        }
        pcText[iNewLength] = 0;
    }
}

// NOT MATCHING YET (0x004b2f00): the topic list and the actor are swapped
// between ebx and ebp. Tried: a player local, a reference local, a function
// scope dialogue pointer and two forms of the clearing loop.
int CollectTopics(MobileObject* pActor, IteratedList* pTopics) {
    while (pTopics->m_uiCount) pTopics->RemoveNode(pTopics->GetFirst());
    IteratedList* pList = g_pWorldController->GetMobilePlayer()->m_pDialogueList;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
        if (pDialogue->GetFilteredInfo(pActor->m_pReference, pActor->m_pReference, false)) pTopics->AddTail(pDialogue);
    }
    return pTopics->m_uiCount;
}

bool Dialogue::HasBeenHeard() {
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        if (((DialogueInfo*)pNode->m_pData)->m_pFirstHeardFrom) return true;
    }
    return false;
}

Dialogue::~Dialogue() {
    while (m_kInfos.m_uiCount) {
        DialogueInfo* pInfo = (DialogueInfo*)m_kInfos.GetFirst()->m_pData;
        m_kInfos.RemoveData(pInfo);
        delete pInfo;
    }
    m_kInfos.Clear();
    TES3_SetStringSlot(&m_pcName, 0);
}

void UI_SetLoadingBarPosition(float fPercent);   // moves the loading bar

static inline const char* TopicName(Dialogue* pDialogue) {
    return pDialogue->m_pcName ? pDialogue->m_pcName : g_szEmptyString;
}

// The topic's record, then one for each modified response.
bool Dialogue::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', TopicName(this), lstrlenA(TopicName(this)) + 1);
    pFile->WriteChunkData('XDIX', &m_iJournalIndex, 4);
    pFile->EndRecord();
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        if (pInfo->GetModified()) {
            if (pInfo->LoadId()) g_pDataHandler->m_pNonDynamicData->SaveObjectRecord(pInfo, 0);
            if (pInfo->m_pLoadLinkNode) {
                free(pInfo->m_pLoadLinkNode->m_pcName);
                pInfo->m_pLoadLinkNode->m_pcName = 0;
                pInfo->m_pLoadLinkNode->m_pcPrevious = 0;
                pInfo->m_pLoadLinkNode->m_pcNext = 0;
                delete pInfo->m_pLoadLinkNode;
                pInfo->m_pLoadLinkNode = 0;
            }
        }
    }
    return true;
}

// "Inital" is corrected; the built-in "Initial" and "General" are dropped.
bool Dialogue::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'LAID') return false;
    char acBuffer[64];
    int iData;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'ELED':
            SetDeleted(true);
            break;
        case 'ATAD':
            switch (pFile->m_kCurrentChunkHeader.m_uiSize) {
            default:
                ReportWarning("Unrecognized DIALOGUE_DATA data struct in file '%s'!\r\n", pFile->m_szFileName);
                break;
            case 4:
                pFile->ReadChunkData(&iData, 4);
                m_ucType = iData;
                break;
            case 1:
                pFile->ReadChunkData(&m_ucType, 1);
                break;
            }
            if ((signed char)m_ucType >= 5) SetDeleted(true);
            break;
        case 'EMAN':
            pFile->ReadChunkData(acBuffer, 64);
            TES3_SetStringSlot(&m_pcName, acBuffer);
            if (!strcmp("Inital", TopicName(this))) TES3_SetStringSlot(&m_pcName, "Initial");
            if (!strcmp("Initial", TopicName(this)) || !strcmp("General", TopicName(this))) {
                SetObjectModified(true);
                SetDeleted(true);
            }
            break;
        case 'XDIX':
            pFile->ReadChunkData(&m_iJournalIndex, 4);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Dialogue::Copy(Dialogue* pFrom) {
    if ((signed char)pFrom->m_ucType >= 5) return;
    if (pFrom->m_ucType != m_ucType) {
        ReportWarning("Dialogue \"%s\" type \"%s\" tried to become type \"%s\".\r\n", TopicName(this),
                      g_apcDialogueTypeNames[(signed char)m_ucType], g_apcDialogueTypeNames[(signed char)pFrom->m_ucType]);
        return;
    }
    TES3_SetStringSlot(&m_pcName, TopicName(pFrom));
    if (pFrom->GetDeleted()) SetDeleted(true);
    m_ucType = pFrom->m_ucType;
    for (IteratedList::Node* pNode = pFrom->m_kInfos.GetFirst(); pNode; pNode = pFrom->m_kInfos.GetNext()) {
        AddInfo((DialogueInfo*)pNode->m_pData, false);
    }
}

void Dialogue::AddInfo(DialogueInfo* pInfo, bool bAppend) {
    int iIndex = 0;
    if (!strlen(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0)) {
        m_kInfos.InsertAt(pInfo, 0);
        return;
    }
    if (!bAppend) {
        for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
            DialogueInfo* pOther = (DialogueInfo*)pNode->m_pData;
            iIndex++;
            if (!strlen(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0) ||
                !_stricmp(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0,
                          pOther->m_pLoadLinkNode ? pOther->m_pLoadLinkNode->m_pcName : 0)) {
                m_kInfos.InsertAt(pInfo, iIndex);
                return;
            }
        }
    }
    m_kInfos.AddTail(pInfo);
}

// Adds the built-in topics that no file has supplied.
void CreateBuiltInDialogues() {
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    for (int iType = 1; iType <= 3; iType++) {
        for (int i = 0; i < g_aiDialogueEntryCounts[iType]; i++) {
            if (!g_apDialogueEntries[iType][i].m_pDialogue) {
                g_apDialogueEntries[iType][i].m_pDialogue = new Dialogue(iType);
                TES3_SetStringSlot(&g_apDialogueEntries[iType][i].m_pDialogue->m_pcName, g_apDialogueEntries[iType][i].m_pcName);
                pData->AddDialogue(g_apDialogueEntries[iType][i].m_pDialogue);
            }
        }
    }
}

// Longest names first, so that hyperlinks prefer the longer topic.
void SortDialoguesByNameLength() {
    IteratedList* pList = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
    for (int i = pList->m_uiCount - 1; i > 0; i--) {
        for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
            IteratedList::Node* pNext = pNode->m_pNext;
            if (pNext) {
                Dialogue* pThis = (Dialogue*)pNode->m_pData;
                Dialogue* pThat = (Dialogue*)pNext->m_pData;
                if (pThis && pThat) {
                    int iLength = strlen(TopicName(pThis));
                    if ((int)strlen(TopicName(pThat)) > iLength) pList->SwapNodes(pNode, pNext);
                }
            }
        }
        g_pDataHandler->IncrementLoadedRecords(1);
        UI_SetLoadingBarPosition(g_pDataHandler->GetTotalLoadedRecordsFraction() * 100.0f);
    }
}

// Redraws the loading bar only when the whole percentage changes.
static inline void StepLoadingBar(int& iLastPercent) {
    g_pDataHandler->IncrementLoadedRecords(1);
    int iPercent = (int)(g_pDataHandler->GetTotalLoadedRecordsFraction() * 100.0f);
    if (iPercent != iLastPercent) {
        UI_SetLoadingBarPosition((float)iPercent);
        iLastPercent = iPercent;
    }
}

void ResetModifiedDialogues() {
    IteratedList* pList = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
    int iLastPercent = 0;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
        if (pDialogue->GetModified()) {
            StepLoadingBar(iLastPercent);
            pDialogue->ResetResponses();
            pDialogue->SetObjectModified(false);
        }
    }
}

static inline Dialogue* FindOwningDialogue(DialogueInfo* pInfo) {
    IteratedList* pList = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
        for (IteratedList::Node* p = pDialogue->m_kInfos.GetFirst(); p; p = pDialogue->m_kInfos.GetNext()) {
            if (p->m_pData == pInfo) return pDialogue;
        }
    }
    return 0;
}

void Dialogue::ResetResponses() {
    m_iJournalIndex = 0;
    int iLastPercent = 0;
    for (IteratedList::Node* pNode = m_kInfos.GetFirst(); pNode; pNode = m_kInfos.GetNext()) {
        DialogueInfo* pInfo = (DialogueInfo*)pNode->m_pData;
        StepLoadingBar(iLastPercent);
        if (pInfo->GetModified()) {
            if (pInfo->m_ucType == DIALOGUE_TOPIC) {
                Dialogue* pOwner = FindOwningDialogue(pInfo);
                if (pOwner) pOwner->SetObjectModified(true);
            }
            pInfo->SetObjectModified(false);
            pInfo->m_pFirstHeardFrom = 0;
            pInfo->SetObjectModified(false);
        }
    }
}

int __stdcall Dialogue_SortsAfter(Dialogue* pA, Dialogue* pB, int iUnknown) {
    if ((unsigned char)TopicName(pA)[0] < 0x80 && (unsigned char)TopicName(pB)[0] < 0x80) {
        return _stricmp(TopicName(pA), TopicName(pB)) >= 0;
    }
    char szB[64];
    char szA[64];
    strcpy(szA, TopicName(pA));
    strcpy(szB, TopicName(pB));
    if ((unsigned char)szA[0] >= 0x80 && (unsigned char)szB[0] >= 0x80) {
        szA[0] = g_aucTopicSortChars[(unsigned char)szA[0]] + 1;
        szB[0] = g_aucTopicSortChars[(unsigned char)szB[0]] + 1;
    } else {
        if ((unsigned char)szA[0] >= 0x80) {
            if (tolower(g_aucTopicSortChars[(unsigned char)szA[0]] + 1) != tolower((unsigned char)szB[0])) {
                szA[0] = g_aucTopicSortChars[(unsigned char)szA[0]] + 1;
            } else {
                szA[0] = g_aucTopicSortChars[(unsigned char)szA[0]];
            }
        }
        if ((unsigned char)szB[0] >= 0x80) {
            if (tolower(g_aucTopicSortChars[(unsigned char)szB[0]] + 1) != tolower((unsigned char)szA[0])) {
                szB[0] = g_aucTopicSortChars[(unsigned char)szB[0]] + 1;
            } else {
                szB[0] = g_aucTopicSortChars[(unsigned char)szB[0]];
            }
        }
    }
    return _stricmp(szA, szB) >= 0;
}
