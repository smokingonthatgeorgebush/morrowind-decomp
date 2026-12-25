// TES3File: construction, destruction and name aliases. Separate from the
// other TES3File units because these call Close and LoadByPath.
#include <string.h>
#include <game/debug.h>
#include <game/tes3_file.h>

TES3File::TES3File(const char* pcPath, const char* pcFileName, int iMode) {
    memset(m_aSaveHeader, 0, sizeof(m_aSaveHeader));
    m_spScreenShot = 0;
    m_i21C = 0;
    m_uiCellRecordOffset = 0;
    m_pCellOfRecord = 0;
    m_iErrorCode = 0;
    m_uiFileSize = 0;
    m_uiFileOffsetNextForm = 0;
    m_uiCountFormBytesRead = 0;
    m_uiChunkBytesRead = 0;
    m_uiFlags = 0;
    m_iLoadIndex = 0;
    g_pcAnimGroupListName = "TES3FileList";
    m_pMasterNames = new StlList();
    m_pMasterFileSizes = new StlList();
    m_ppMasters = 0;
    m_i4EC = 0;
    m_pIOObjectBeforeSave = 0;
    m_pIOObject = 0;
    m_uiCellSearchOffset = 0;
    m_uiFileOffsetCurrentForm = 0;
    m_uiBytesWritten = 0;
    m_pBuffer = 0;
    m_uiBufferSize = g_uiFileStreamBufferSize;
    memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
    memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
    memset(&m_fVersion, 0, 300);
    memset(m_aFindData, 0, sizeof(m_aFindData));
    m_pAliases = new IteratedList();
    if (LoadByPath(pcPath, pcFileName, iMode, false)) {
        // nFileSizeHigh and nFileSizeLow of the cached find data
        if ((*(unsigned int*)&m_aFindData[0x1C] || *(unsigned int*)&m_aFindData[0x20]) && ReadHeader()) {
            ReportWarning("File '%s' is not a valid TES file.", pcFileName);
        }
        if (!Close()) ReportWarning("Could not close file '%s'.", pcFileName);
    }
}

TES3File::~TES3File() {
    Close();
    if (m_pMasterNames) {
        for (StlList::Node* pNode = m_pMasterNames->GetHead(); pNode; pNode = pNode->m_pNext) {
            delete pNode->m_pData;
        }
        delete m_pMasterNames;
    }
    if (m_pMasterFileSizes) {
        for (StlList::Node* pNode = m_pMasterFileSizes->GetHead(); pNode; pNode = pNode->m_pNext) {
            delete pNode->m_pData;
        }
        delete m_pMasterFileSizes;
    }
    delete m_pBuffer;
    delete m_ppMasters;
    m_ppMasters = 0;
    while (m_pAliases->m_uiCount) {
        void* pAlias = m_pAliases->GetFirst()->m_pData;
        m_pAliases->RemoveData(pAlias);
        delete pAlias;
    }
    delete m_pAliases;
    m_spScreenShot = 0;
}

// The text replacing pcName, or pcName itself when it has no alias.
const char* TES3File::FindAlias(const char* pcName) {
    for (IteratedList::Node* pNode = m_pAliases->GetFirst(); pNode; pNode = m_pAliases->GetNext()) {
        TES3FileAlias* pAlias = (TES3FileAlias*)pNode->m_pData;
        if (!_stricmp(pAlias->m_szName, pcName)) return pAlias->m_szAlias;
    }
    return pcName;
}
