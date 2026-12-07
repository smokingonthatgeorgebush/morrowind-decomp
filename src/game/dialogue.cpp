// TES3::Dialogue: the built-in entries by type.
#include <game/dialogue.h>
#include <game/mobile.h>
#include <game/world_controller.h>
#include <stdlib.h>
#include <string.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/data_handler.h>
#include <game/actor.h>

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

void __stdcall MarkHyperlink(int iStart, int iEnd) {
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
    m_ucType = ucType;
    m_iJournalIndex = 0;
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
