// DialogueInfo::LoadId: reads a response's id back from its source file.
#include <stdlib.h>
#include <game/data_handler.h>
#include <game/dialogue.h>
#include <game/tes3_file.h>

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
