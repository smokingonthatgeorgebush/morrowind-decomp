// DialogueInfo::LoadId: reads a response's id back from its source file.
#include <stdlib.h>
#include <game/data_handler.h>
#include <game/dialogue.h>
#include <game/iterated_list.h>
#include <game/tes3_file.h>
#include <game/util.h>

// NOT MATCHING YET (0x004b1a10): VC6 moves the new file into esi after the
// master list call instead of before it (360 bytes against 359).
bool DialogueInfo::LoadId() {
    m_pLoadLinkNode = new DialogueLoadLinkNode;
    m_pLoadLinkNode->m_pcName = (char*)malloc(32);
    m_pLoadLinkNode->m_pcName[0] = 0;
    if (m_lFileOffset && GetSourceMod()) {
        TES3File* pSource = GetSourceMod();
        TES3File* pFile = pSource;
        bool bOwnsFile = false;
        if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
            pFile = new TES3File(pSource->m_szPath, pSource->m_szFileName, 0);
            pFile->CollectActiveMods2(g_pDataHandler->m_pNonDynamicData->m_pGameFiles, false);
            bOwnsFile = true;
        }
        if (pFile->Reopen(0, false)) {
            if (!pFile->SetFilePointer(m_lFileOffset)) {
                pFile->Close();
                return false;
            }
            if (pFile->GetFirstSubrecord() != 'OFNI') {
                pFile->Close();
                return false;
            }
            do {
                if (pFile->GetNextSubrecord() == 'MANI') pFile->ReadChunkData(m_pLoadLinkNode->m_pcName, 32);
            } while (pFile->HasNextSubrecord());
            if (bOwnsFile) delete pFile;
            return true;
        }
    }
    return false;
}

// Bit 13 of the flags: the response continues past its NAME. Working name.
static inline bool GetFlag2000(BaseObject* pObject) { return (pObject->m_uiObjectFlags >> 13) & 1; }

// NOT MATCHING YET (0x004b1b80): 2 bytes short. The flow, the switch and
// the flag tests match; left are register choices (the original loads the
// values it pushes into eax, ecx or edx where ours picks another) and the
// topic list, which the original fetches before the deleted test. Tried:
// if/else in both orders, the switch with a goto out of the NAME case, a
// bool local and an inline for bit 13, and the list fetched before the
// tests or through a NonDynamicData local.
char* DialogueInfo::GetText() {
    if (g_pcHyperlinkText) delete g_pcHyperlinkText;
    g_pcHyperlinkText = 0;
    if (g_pcDialogueResultScript) delete g_pcDialogueResultScript;
    g_pcDialogueResultScript = 0;
    if (m_lFileOffset && GetSourceMod()) {
        TES3File* pSource = GetSourceMod();
        TES3File kFile(pSource->m_szPath, pSource->m_szFileName, 0);
        kFile.CollectActiveMods2(g_pDataHandler->m_pNonDynamicData->m_pGameFiles, false);
        if (!kFile.Reopen(0, false)) return 0;
        if (!kFile.SetFilePointer(m_lFileOffset)) {
            kFile.Close();
            return 0;
        }
        if (kFile.GetFirstSubrecord() != 'OFNI') {
            kFile.Close();
            return 0;
        }
        do {
            switch (kFile.GetNextSubrecord()) {
            case 'MANB': {
                unsigned int uiSize = kFile.m_kCurrentChunkHeader.m_uiSize;
                g_pcDialogueResultScript = new char[uiSize + 1];
                g_pcDialogueResultScript[uiSize] = 0;
                kFile.ReadChunkData(g_pcDialogueResultScript, 0);
                break;
            }
            case 'EMAN': {
                unsigned int uiSize = kFile.m_kCurrentChunkHeader.m_uiSize;
                g_pcHyperlinkText = new char[uiSize + 1];
                g_pcHyperlinkText[uiSize] = 0;
                kFile.ReadChunkData(g_pcHyperlinkText, 0);
                if (m_ucType != DIALOGUE_VOICE && !GetMovedReference()
                    && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading && !GetDeleted()) {
                    IteratedList* pDialogues = g_pDataHandler->m_pNonDynamicData->m_pDialogues;
                    for (IteratedList::Node* pNode = pDialogues->GetFirst(); pNode; pNode = pDialogues->GetNext()) {
                        Dialogue* pDialogue = (Dialogue*)pNode->m_pData;
                        if (!pDialogue->GetDeleted() && pDialogue->m_ucType != DIALOGUE_VOICE) {
                            MarkTopicHyperlinks(pDialogue->m_pcName ? pDialogue->m_pcName : g_szEmptyString);
                        }
                    }
                }
                if (!GetFlag2000(this)) goto done;
                break;
            }
            }
        } while (kFile.HasNextSubrecord());
    done:
        kFile.Close();
    }
    return g_pcHyperlinkText;
}
