// TES3File: opening and deleting, reading records and subrecords, ending a
// written record, masters and load flags.
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

bool TES3File::Reopen(int iMode, bool bWritable) {
    return LoadByPath(m_szPath, m_szFileName, iMode, bWritable);
}

bool TES3File::Delete() {
    char szPath[MAX_PATH];
    Close();
    lstrcpyA(szPath, m_szPath);
    lstrcatA(szPath, m_szFileName);
    return DeleteFileA(szPath) ? true : false;
}

// Reads the TES3 record at the start of the file: the header, the masters
// and, in a save, the save header. Returns 0, 2 (cannot open) or 11 (not a
// TES file).
// NOT MATCHING YET (0x004b4940): the original leaves the GetNextSubrecord
// inside the first record read as a call, yet inlines the one in the loop; ours
// inlines both (719 bytes vs 696). Tried: a signed switch (needed), definition
// order, writing the read out, SetFilePointer(0), an inline rewind helper, and
// that helper under #pragma inline_depth(2) and (3), which changed nothing.
int TES3File::ReadHeader() {
    StlList::Node* pNode;
    for (pNode = m_pMasterNames->GetHead(); pNode; pNode = m_pMasterNames->GetNextNode(pNode)) {
        if (pNode->m_pData) {
            operator delete(pNode->m_pData);
            pNode->m_pData = 0;
        }
    }
    m_pMasterNames->RemoveAll();
    for (pNode = m_pMasterFileSizes->GetHead(); pNode; pNode = m_pMasterFileSizes->GetNextNode(pNode)) {
        if (pNode->m_pData) {
            operator delete(pNode->m_pData);
            pNode->m_pData = 0;
        }
    }
    m_pMasterFileSizes->RemoveAll();

    if (!m_pIOObject) {
        if (!Reopen(0, false)) return 2;
    } else {
        m_pIOObject->Seek(0, g_aiFileSeekOrigins[0]);
        m_uiFileOffsetNextForm = 0;
        m_uiCountFormBytesRead = 0;
        m_uiChunkBytesRead = 0;
        memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
        GetFirstSubrecord();
    }
    m_uiFileSize = m_pIOObject->GetFileSize();
    if (m_kCurrentFormHeader.m_uiTag != '3SET') return 11;

    do {
        switch ((int)m_kCurrentChunkHeader.m_uiTag) {
        case 'RDEH':
            memset(&m_fVersion, 0, 300);
            if (m_kCurrentChunkHeader.m_uiSize != 300 && m_kCurrentChunkHeader.m_uiSize != 296) return 11;
            ReadChunkData(&m_fVersion, 0);
            break;
        case 'ATAD': {
            unsigned int* pSize = new unsigned int[2];
            ReadChunkData(pSize, 8);
            m_pMasterFileSizes->AddTail(pSize);
            break;
        }
        case 'TDMG':
            ReadChunkData(m_aSaveHeader, sizeof(m_aSaveHeader));
            break;
        case 'TSAM': {
            char* pcName = new char[m_kCurrentChunkHeader.m_uiSize];
            ReadChunkData(pcName, 0);
            m_pMasterNames->AddTail(pcName);
            break;
        }
        }
    } while (HasNextSubrecord());

    if (m_uiHeaderFlags & 1) m_uiFlags |= 1;
    else m_uiFlags &= ~1;
    if (m_uiHeaderFlags & 0x10) m_uiFlags |= 0x10;
    else m_uiFlags &= ~0x10;
    m_uiFlags = (m_uiFlags & 0x00FFFFFF) | (m_uiHeaderFlags & 0xFF000000);
    return 0;
}

// Deletes the stream; when a save temp file is open, deletes the previous
// file and renames the temp file over it.
bool TES3File::Close() {
    if (m_pIOObject) {
        delete m_pIOObject;
        m_pIOObject = 0;
    }
    if (m_pIOObjectBeforeSave) {
        char szFilePath[0x104];
        char szTempFile[0x104];
        lstrcpyA(szFilePath, m_szPath);
        lstrcatA(szFilePath, m_szFileName);
        lstrcpyA(szTempFile, m_szPath);
        char* pcDot = strchr(m_szFileName, '.');
        if (pcDot) {
            *pcDot = 0;
            lstrcatA(szTempFile, m_szFileName);
            lstrcatA(szTempFile, ".tes");
            *pcDot = '.';
        } else {
            lstrcatA(szTempFile, m_szFileName);
            lstrcatA(szTempFile, ".tes");
        }
        FileStream* pBeforeSave = m_pIOObjectBeforeSave;
        if (pBeforeSave) {
            delete pBeforeSave;
        }
        m_pIOObjectBeforeSave = 0;
        if (!DeleteFileA(szFilePath)) {
            m_iErrorCode = 9;
            ReportWarning("Unable to complete operation due to failure removing previous file.\r\nTemp file remains.");
            return false;
        }
        if (rename(szTempFile, szFilePath)) {
            m_iErrorCode = 9;
            ReportWarning("Unable to complete operation due to failure renaming temp file.\r\nTemp file remains.");
        }
    }
    return true;
}

// Seeks to a file position, resets the record state and primes the first
// subrecord header.
bool TES3File::SetFilePointer(unsigned int uiOffset) {
    m_uiFileOffsetNextForm = uiOffset;
    if (uiOffset >= m_uiFileSize) {
        memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
        return false;
    }
    m_pIOObject->Seek(uiOffset, g_aiFileSeekOrigins[0]);
    m_uiFileOffsetNextForm = m_pIOObject->GetPosition();
    if (m_uiFileOffsetNextForm == 0xFFFFFFFF) {
        char* pcMessage;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       0, GetLastError(), 0x400, (char*)&pcMessage, 0, 0);
        ReportWarning("SetFilePointer() in SetOffset failed with error:\n%s", pcMessage);
        LocalFree(pcMessage);
        return false;
    }
    m_uiCountFormBytesRead = 0;
    m_uiChunkBytesRead = 0;
    memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
    if (!m_kCurrentFormHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentFormHeader, sizeof(m_kCurrentFormHeader))) {
            memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
            return true;
        }
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        if (!m_kCurrentChunkHeader.m_uiTag) {
            if (!m_pIOObject->Read(&m_kCurrentChunkHeader, sizeof(m_kCurrentChunkHeader))) {
                memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
            }
        }
    }
    return true;
}

// Converts the cached last-write FILETIME to local SYSTEMTIME.
void TES3File::GetModifiedTime(_SYSTEMTIME* pTime) {
    FILETIME kLocalTime;
    FileTimeToLocalFileTime((FILETIME*)&m_aFindData[0x14], &kLocalTime);
    FileTimeToSystemTime(&kLocalTime, pTime);
}

// Writes the saved record count at offset 0x140.
int TES3File::WriteRecordCount() {
    m_pIOObject->Seek(0x140, g_aiFileSeekOrigins[0]);
    if (m_pIOObject->Write(&m_uiCountRecords, sizeof(m_uiCountRecords)) < sizeof(m_uiCountRecords)) {
        errno;
        m_iErrorCode = 10;
        ReportWarning("Write Error in TES file");
        return m_iErrorCode;
    }
    m_iErrorCode = 0;
    return 0;
}

unsigned int TES3File::GetSubrecordFileOffset() {
    return m_uiCountFormBytesRead + m_uiFileOffsetNextForm + sizeof(RecordHeader);
}

// Seeks to a subrecord by absolute file offset.
bool TES3File::SetSubrecordFileOffset(unsigned int uiOffset) {
    m_uiCountFormBytesRead = uiOffset - m_uiFileOffsetNextForm - sizeof(RecordHeader);
    if (m_uiCountFormBytesRead >= m_kCurrentFormHeader.m_uiSize) {
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
        return false;
    }
    m_pIOObject->Seek(uiOffset, g_aiFileSeekOrigins[0]);
    if (m_pIOObject->GetPosition() == 0xFFFFFFFF) {
        char* pcMessage;
        FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                       0, GetLastError(), 0x400, (char*)&pcMessage, 0, 0);
        ReportWarning("SetFilePointer() in SetOffsetChunk failed with error:\n%s", pcMessage);
        LocalFree(pcMessage);
        return false;
    }
    m_uiChunkBytesRead = 0;
    memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
    if (!m_kCurrentChunkHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentChunkHeader, sizeof(m_kCurrentChunkHeader))) {
            memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        }
    }
    return true;
}

unsigned int TES3File::GetNextSubrecord() {
    if (!m_kCurrentChunkHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentChunkHeader, 8)) {
            memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
            return 0;
        }
    }
    return m_kCurrentChunkHeader.m_uiTag;
}

// Advances to the next record, optionally skipping ones flagged deleted
// (header flag 0x1000).
bool TES3File::NextRecord(bool bSkipDeleted) {
    do {
        m_uiFileOffsetNextForm += m_kCurrentFormHeader.m_uiSize + sizeof(RecordHeader);
        if (m_uiFileOffsetNextForm >= m_uiFileSize) {
            memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
            return false;
        }
        m_pIOObject->Seek(m_uiFileOffsetNextForm, g_aiFileSeekOrigins[0]);
        m_uiFileOffsetNextForm = m_pIOObject->GetPosition();
        if (m_uiFileOffsetNextForm == 0xFFFFFFFF) {
            char* pcMessage;
            FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                           0, GetLastError(), 0x400, (char*)&pcMessage, 0, 0);
            ReportWarning("SetFilePointer() in NextForm failed with error:\n%s", pcMessage);
            LocalFree(pcMessage);
            return false;
        }
        m_uiCountFormBytesRead = 0;
        m_uiChunkBytesRead = 0;
        memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
        GetFirstSubrecord();
        if (!m_kCurrentFormHeader.m_uiTag || !m_kCurrentFormHeader.m_uiSize) {
            ReportWarning("Trying to load a bad form in TES3File::NextForm.\r\nFile = %s\r\nOffset = %d",
                          m_szFileName, m_uiFileOffsetNextForm);
            return false;
        }
    } while (bSkipDeleted && (m_kCurrentFormHeader.m_uiFlags & 0x1000));
    return true;
}

// Reads the current subrecord's data, rewinding first if part of it was
// already read. Data larger than the buffer is truncated and terminated.
bool TES3File::ReadChunkData(void* pData, unsigned int uiMaxSize) {
    if (m_uiChunkBytesRead > 0) {
        m_pIOObject->Seek(m_uiCountFormBytesRead + m_uiFileOffsetNextForm + sizeof(RecordHeader) + sizeof(SubrecordHeader),
                          g_aiFileSeekOrigins[0]);
        m_uiChunkBytesRead = 0;
    }
    if (uiMaxSize && m_kCurrentChunkHeader.m_uiSize > uiMaxSize) {
        ((char*)pData)[uiMaxSize - 1] = 0;
        m_uiChunkBytesRead = m_pIOObject->Read(pData, uiMaxSize - 1);
        if (m_uiChunkBytesRead != uiMaxSize - 1) {
            char* pcMessage;
            FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                           0, GetLastError(), 0x400, (char*)&pcMessage, 0, 0);
            ReportWarning("First ReadFile() in GetChunkData failed with error:\n%s", pcMessage);
            LocalFree(pcMessage);
            return false;
        }
        char szChunk[5];
        char szForm[5];
        szChunk[0] = (char)m_kCurrentChunkHeader.m_uiTag;
        szChunk[1] = (char)((int)m_kCurrentChunkHeader.m_uiTag >> 8);
        szChunk[2] = (char)((int)m_kCurrentChunkHeader.m_uiTag >> 16);
        szChunk[3] = (char)(m_kCurrentChunkHeader.m_uiTag >> 24);
        szChunk[4] = 0;
        szForm[0] = (char)m_kCurrentFormHeader.m_uiTag;
        szForm[1] = (char)((int)m_kCurrentFormHeader.m_uiTag >> 8);
        szForm[2] = (char)((int)m_kCurrentFormHeader.m_uiTag >> 16);
        szForm[3] = (char)(m_kCurrentFormHeader.m_uiTag >> 24);
        szForm[4] = 0;
        ReportWarning("Chunk size %d too big in chunk %s_ID in form %s_ID.\r\nMax size is %d, data truncated to \"%s\".\r\n",
                      m_kCurrentChunkHeader.m_uiSize, szChunk, szForm, uiMaxSize, pData);
    } else {
        m_uiChunkBytesRead = m_pIOObject->Read(pData, m_kCurrentChunkHeader.m_uiSize);
        if (m_uiChunkBytesRead != m_kCurrentChunkHeader.m_uiSize) {
            char* pcMessage;
            FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                           0, GetLastError(), 0x400, (char*)&pcMessage, 0, 0);
            ReportWarning("Second ReadFile() in GetChunkData failed with error:\n%s", pcMessage);
            LocalFree(pcMessage);
            return false;
        }
    }
    return true;
}

// Moves past the current subrecord; false at the end of the record.
bool TES3File::HasNextSubrecord() {
    m_uiCountFormBytesRead += m_kCurrentChunkHeader.m_uiSize + sizeof(SubrecordHeader);
    if (m_uiCountFormBytesRead >= m_kCurrentFormHeader.m_uiSize) {
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        return false;
    }
    m_pIOObject->Seek(m_uiFileOffsetNextForm + m_uiCountFormBytesRead + sizeof(RecordHeader), g_aiFileSeekOrigins[0]);
    m_uiChunkBytesRead = 0;
    memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
    GetNextSubrecord();
    return true;
}

// Rewinds to the first subrecord of the current form.
void TES3File::StartRecord() {
    m_uiCountFormBytesRead = 0;
    m_uiChunkBytesRead = 0;
    m_pIOObject->Seek(m_uiFileOffsetNextForm + sizeof(RecordHeader), g_aiFileSeekOrigins[0]);
    m_pIOObject->GetPosition();
    memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
    if (!m_kCurrentChunkHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentChunkHeader, sizeof(SubrecordHeader))) {
            memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        }
    }
}

// Reads the next record header if none is current; inlines GetNextSubrecord.
unsigned int TES3File::GetFirstSubrecord() {
    if (!m_kCurrentFormHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentFormHeader, sizeof(m_kCurrentFormHeader))) {
            memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
            return 0;
        }
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        GetNextSubrecord();
    }
    return m_kCurrentFormHeader.m_uiTag;
}

extern bool g_bSuppressWarningDialog;

// Resolves the masters with warnings suppressed, then reports every master
// that is missing or not set to load.
bool TES3File::CheckActiveMasters(StlList* pFiles) {
    bool bOldSuppress = g_bSuppressWarningDialog;
    g_bSuppressWarningDialog = true;
    if (!CollectActiveMods2(pFiles, false)) {
        g_bSuppressWarningDialog = bOldSuppress;
        return false;
    }
    if (!m_ppMasters) {
        ReportWarning("No master files selected.");
        g_bSuppressWarningDialog = bOldSuppress;
        return false;
    }
    bool bResult = true;
    int iCount = m_pMasterNames->GetCount();
    StlList::Node* pNode = m_pMasterNames->GetHead();
    for (int i = 0; i < iCount; i++) {
        if (!m_ppMasters[i] || !(m_ppMasters[i]->m_uiFlags & 4)) {
            bResult = false;
            ReportWarning("Required plugin / master file '%s' not found or not currently loaded.",
                          pNode->m_pData ? (const char*)pNode->m_pData : "UNKNOWN");
        }
        pNode = pNode->m_pNext;
    }
    g_bSuppressWarningDialog = bOldSuppress;
    return bResult;
}

// Master 0 is the file itself.
TES3File* TES3File::GetMaster(unsigned int uiIndex) {
    if (uiIndex <= m_pMasterNames->GetCount()) {
        if (uiIndex == 0) return this;
        return m_ppMasters[uiIndex - 1];
    }
    return 0;
}

// Returns the 1-based master slot for pMaster, or 0 if it is not a master.
int TES3File::GetMasterIndex(TES3File* pMaster) {
    unsigned int uiCount = m_pMasterNames->GetCount();
    for (unsigned int i = 0; i < uiCount; i++) {
        if (m_ppMasters[i] == pMaster) return i + 1;
    }
    return 0;
}

// Returns a master file's name; index 1 is the first master.
const char* TES3File::GetMasterName(unsigned int uiIndex) {
    StlList::Node* pNode = m_pMasterNames->GetHead();
    if (!pNode) return 0;
    if (uiIndex > m_pMasterNames->GetCount()) return 0;
    for (unsigned int i = 1; i < uiIndex; i++) {
        pNode = m_pMasterNames->GetNextNode(pNode);
    }
    if (!pNode) return 0;
    return (const char*)pNode->m_pData;
}

// Case-insensitive search of the master names.
bool TES3File::HasMaster(const char* pcName) {
    StlList::Node* pNode = m_pMasterNames->GetHead();
    if (pNode) {
        for (unsigned int i = 0; i < m_pMasterNames->GetCount(); i++) {
            if (_stricmp((const char*)pNode->m_pData, pcName) == 0) return true;
            pNode = m_pMasterNames->GetNextNode(pNode);
        }
    }
    return false;
}

// Frees the master names and master file sizes, then empties both lists.
void TES3File::ClearMasters() {
    StlList::Node* pNode = m_pMasterNames->GetHead();
    while (pNode) {
        if (pNode->m_pData) operator delete(pNode->m_pData);
        pNode->m_pData = 0;
        pNode = m_pMasterNames->GetNextNode(pNode);
    }
    m_pMasterNames->RemoveAll();

    pNode = m_pMasterFileSizes->GetHead();
    while (pNode) {
        if (pNode->m_pData) operator delete(pNode->m_pData);
        pNode->m_pData = 0;
        pNode = m_pMasterFileSizes->GetNextNode(pNode);
    }
    m_pMasterFileSizes->RemoveAll();
}

// Records a master name and its file size.
void TES3File::AddMaster(const char* pcName) {
    char* pcCopy = new char[lstrlenA(pcName) + 1];
    lstrcpyA(pcCopy, pcName);
    m_pMasterNames->AddTail(pcCopy);

    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "Data Files\\%s", pcName);
    WIN32_FIND_DATAA kFindData;
    HANDLE hFind = FindFirstFileA(pcBuffer, &kFindData);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
    } else {
        memset(&kFindData, 0, sizeof(kFindData));
    }
    unsigned int* pSize = new unsigned int[2];
    pSize[0] = kFindData.nFileSizeLow;
    pSize[1] = kFindData.nFileSizeHigh;
    m_pMasterFileSizes->AddTail(pSize);
}

// True when a master on disk no longer has the size recorded for it.
// NOT MATCHING YET (0x004b6040): the original calls GetCount on the name list
// first, holding that list in eax and the size list in edi (324 bytes); ours
// call the other first or swap registers (322-325). Tried: swapped comparison,
// cached counts, nested and early-return conditions, list pointer locals,
// assignment in the condition, and an inline same-count helper. Retried with
// helpers fixing the parameter and call order (322 or 327); writing the test as
// a difference against 0 leaves one byte (sub for cmp), so the order of the
// calls is right-hand first.
bool TES3File::HasAlteredMasters() {
    if (m_pMasterNames && m_pMasterFileSizes && m_pMasterNames->GetCount() == m_pMasterFileSizes->GetCount()) {
    StlList::Node* pName = m_pMasterNames->GetHead();
    StlList::Node* pSize = m_pMasterFileSizes->GetHead();
    bool bAltered = false;
    while (pName) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "Data Files\\%s", pName->m_pData);
        unsigned int* pRecorded = (unsigned int*)pSize->m_pData;
        WIN32_FIND_DATAA kFindData;
        HANDLE hFind = FindFirstFileA(pcBuffer, &kFindData);
        if (hFind != INVALID_HANDLE_VALUE) {
            FindClose(hFind);
            if (kFindData.nFileSizeLow != pRecorded[0] || kFindData.nFileSizeHigh != pRecorded[1]) {
                if (m_uiFlags & 0x20) {
                    bool bOldSuppress = g_bSuppressWarningDialog;
                    g_bSuppressWarningDialog = true;
                    ReportWarning("Required file '%s' has been altered since this file was saved.", pName->m_pData);
                    g_bSuppressWarningDialog = bOldSuppress;
                }
                bAltered = true;
            }
        } else if (pRecorded[0] || pRecorded[1]) {
            bAltered = true;
        }
        pName = m_pMasterNames->GetNextNode(pName);
        pSize = m_pMasterFileSizes->GetNextNode(pSize);
    }
    return bAltered;
    }
    return false;
}

// The original narrows to a byte before shifting; the local keeps the full
// dword load and lets VC6 use al for the shift and mask.
bool TES3File::GetFlag01() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags & 1) ? true : false;
}
unsigned char TES3File::GetFlag08() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags >> 3) & 1 ? true : false;
}
unsigned char TES3File::GetFlag10() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags >> 4) & 1 ? true : false;
}
unsigned char TES3File::GetFlag20() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags >> 5) & 1 ? true : false;
}
unsigned char TES3File::GetFlag40() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags >> 6) & 1 ? true : false;
}
unsigned char TES3File::GetToLoad() {
    unsigned int uiFlags = m_uiFlags;
    return ((unsigned char)uiFlags >> 2) & 1 ? true : false;
}

void TES3File::SetToLoad(bool bLoad) {
    if (bLoad) m_uiFlags |= 4;
    else m_uiFlags &= ~0xC;
}

// Writes a block through the stream and records the shared write error.
int TES3File::Write(const void* pData, unsigned int uiSize) {
    if (m_pIOObject->Write(pData, uiSize) < uiSize) {
        errno;
        m_iErrorCode = 10;
        ReportWarning("Write Error in TES file");
        return m_iErrorCode;
    }
    m_iErrorCode = 0;
    return 0;
}

// Starts a record with flags 0.
int TES3File::WriteRecordHeader(int iTag) {
    m_kWriteFormHeader.m_uiTag = iTag;
    m_kWriteFormHeader.m_uiFlags = 0;
    RecordHeader* pHeader = &m_kWriteFormHeader;
    m_kWriteFormHeader.m_uiSize = 0;
    m_kWriteFormHeader.m_uiUnknown = 0;
    m_pIOObject->Seek(0, g_aiFileSeekOrigins[2]);
    m_uiFileOffsetCurrentForm = m_pIOObject->GetPosition();
    m_uiBytesWritten = 0;
    if (m_pIOObject->Write(pHeader, sizeof(RecordHeader)) < sizeof(RecordHeader)) {
        errno;
        m_iErrorCode = 10;
        ReportWarning("Write Error in TES file");
        return m_iErrorCode;
    }
    m_iErrorCode = 0;
    return 0;
}

// Starts a record at the end of the file; its size is filled in by
// EndRecord.
int TES3File::WriteRecordHeader(int iTag, unsigned int uiFlags) {
    m_kWriteFormHeader.m_uiTag = iTag;
    m_kWriteFormHeader.m_uiFlags = uiFlags;
    RecordHeader* pHeader = &m_kWriteFormHeader;
    m_kWriteFormHeader.m_uiSize = 0;
    m_kWriteFormHeader.m_uiUnknown = 0;
    m_pIOObject->Seek(0, g_aiFileSeekOrigins[2]);
    m_uiFileOffsetCurrentForm = m_pIOObject->GetPosition();
    m_uiBytesWritten = 0;
    if (m_pIOObject->Write(pHeader, sizeof(RecordHeader)) < sizeof(RecordHeader)) {
        errno;
        m_iErrorCode = 10;
        ReportWarning("Write Error in TES file");
        return m_iErrorCode;
    }
    m_iErrorCode = 0;
    return 0;
}

// Writes a subrecord header and its data; both writes are Write() inlined.
int TES3File::WriteChunkData(unsigned int uiTag, const void* pData, unsigned int uiSize) {
    SubrecordHeader kHeader;
    kHeader.m_uiTag = uiTag;
    kHeader.m_uiSize = uiSize;
    m_uiBytesWritten += uiSize + sizeof(SubrecordHeader);
    int iError = Write(&kHeader, sizeof(kHeader));
    if (iError) return iError;
    return Write(pData, uiSize);
}

// Rewrites the record's header now that its size is known.
int TES3File::EndRecord() {
    m_uiCountRecords++;
    m_kWriteFormHeader.m_uiSize = m_uiBytesWritten;
    m_pIOObject->Seek(m_uiFileOffsetCurrentForm, g_aiFileSeekOrigins[0]);
    m_pIOObject->GetPosition();
    if (m_pIOObject->Write(&m_kWriteFormHeader, sizeof(m_kWriteFormHeader)) < sizeof(m_kWriteFormHeader)) {
        errno;
        m_iErrorCode = 10;
        ReportWarning("Write Error in TES file");
        return m_iErrorCode;
    }
    m_iErrorCode = 0;
    return 0;
}

bool TES3File::ReadRecordHeader() {
    if (!m_pIOObject->Read(&m_kCurrentFormHeader, sizeof(RecordHeader))) {
        memset(&m_kCurrentFormHeader, 0, sizeof(RecordHeader));
        return false;
    }
    return true;
}

// The load index lives in the top byte of the flags, sign extended.
int TES3File::GetModIndex() {
    return (int)m_uiFlags >> 24;
}
