// TES3File: resolving master names against the loaded game files. Kept out of
// tes3_file.cpp because CheckActiveMasters calls CollectActiveMods2.
#include <string.h>
#include <game/debug.h>
#include <game/tes3_file.h>

// Points m_ppMasters at the files in pFiles that match the master names.
// NOT MATCHING YET (0x004b5bb0): only the register assignment differs; the
// original keeps the master-name node in ebp and the matched file in edi,
// ours swaps them (279 bytes vs 281). Tried: pointer cursor and indexed array,
// for, while, do-while and goto loops, node and name locals at several scopes,
// and split declarations. An inline search helper moves the node to ebp but
// merges the two stores the original keeps apart (291 bytes).
// Reading the node's name through an inline getter gives the right size with
// 26 bytes of swapped registers left.
bool TES3File::CollectActiveMods2(StlList* pFiles, bool bReport) {
    StlList::Node* pFileNode = pFiles->GetHead();
    StlList::Node* pNode = m_pMasterNames->GetHead();
    unsigned int uiCount = m_pMasterNames->GetCount();
    if (m_ppMasters) delete[] m_ppMasters;
    m_ppMasters = 0;
    if (!uiCount) return true;
    m_ppMasters = new TES3File*[uiCount];
    bool bResult = true;
    TES3File** ppMasters = m_ppMasters;
    for (int i = 0; pNode; i++) {
        pFileNode = pFiles->GetHead();
        while (pFileNode) {
            TES3File* pFile = (TES3File*)pFileNode->m_pData;
            if (!_stricmp((const char*)pNode->m_pData, pFile->m_szFileName)) {
                ppMasters[i] = pFile;
                break;
            }
            pFileNode = pFiles->GetNextNode(pFileNode);
            if (!pFileNode) {
                ppMasters[i] = 0;
                if (bReport || (m_uiFlags & 0x20)) ReportWarning("Missing Masterfile: %s", pNode->m_pData);
                bResult = false;
            }
        }
        pNode = m_pMasterNames->GetNextNode(pNode);
    }
    return bResult;
}
