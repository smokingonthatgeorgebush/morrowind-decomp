// TES3File: opening and deleting, reading records and subrecords, ending a
// written record, masters and load flags.
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

int TES3File::Reopen(int iMode, int iWritable) {
    return LoadByPath(m_szPath, m_szFileName, iMode, iWritable);
}

bool TES3File::Delete() {
    char szPath[MAX_PATH];
    Close();
    lstrcpyA(szPath, m_szPath);
    lstrcatA(szPath, m_szFileName);
    return DeleteFileA(szPath) ? true : false;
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
    m_uiUnknown250 = 0;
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

unsigned int TES3File::GetNextSubrecord() {
    if (!m_kCurrentChunkHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentChunkHeader, 8)) {
            memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
            return 0;
        }
    }
    return m_kCurrentChunkHeader.m_uiTag;
}

// Moves past the current subrecord; false at the end of the record.
bool TES3File::HasNextSubrecord() {
    m_uiCountFormBytesRead += m_kCurrentChunkHeader.m_uiSize + sizeof(SubrecordHeader);
    if (m_uiCountFormBytesRead >= m_kCurrentFormHeader.m_uiSize) {
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        return false;
    }
    m_pIOObject->Seek(m_uiFileOffsetNextForm + m_uiCountFormBytesRead + sizeof(RecordHeader), g_aiFileSeekOrigins[0]);
    m_uiUnknown250 = 0;
    memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
    GetNextSubrecord();
    return true;
}

// Rewinds to the first subrecord of the current form.
void TES3File::StartRecord() {
    m_uiCountFormBytesRead = 0;
    m_uiUnknown250 = 0;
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

// The original narrows to a byte before shifting; the local keeps the full
// dword load and lets VC6 use al for the shift and mask.
unsigned char TES3File::GetFlag01() {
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
