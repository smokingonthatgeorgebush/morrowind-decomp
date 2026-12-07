// TES3File: opening a game file. Separate from tes3_file.cpp because Reopen
// calls LoadByPath.
#include <windows.h>
#include <errno.h>
#include <string.h>
#include <game/tes3_file.h>

// Opens the file, retrying for up to 20 seconds. A missing file whose ".tes"
// temp file exists reports error 12; the temp path then stays in szFilePath.
bool TES3File::LoadByPath(const char* pcPath, const char* pcFileName, int iMode, bool bWritable) {
    if (bWritable) iMode = 1;
    char szFilePath[MAX_PATH];
    lstrcpyA(szFilePath, pcPath);
    lstrcpyA(m_szPath, pcPath);
    lstrcatA(szFilePath, pcFileName);
    lstrcpyA(m_szFileName, pcFileName);
    DWORD dwStart = timeGetTime();
    while (!m_pIOObject && timeGetTime() - dwStart < 20000) {
        WIN32_FIND_DATAA kFindData;
        HANDLE hFind = FindFirstFileA(szFilePath, &kFindData);
        if (hFind == INVALID_HANDLE_VALUE) {
            lstrcpyA(szFilePath, m_szPath);
            char* pcDot = strchr(m_szFileName, '.');
            if (pcDot) {
                *pcDot = 0;
                lstrcatA(szFilePath, m_szFileName);
                lstrcatA(szFilePath, ".tes");
                *pcDot = '.';
            } else {
                lstrcatA(szFilePath, m_szFileName);
                lstrcatA(szFilePath, ".tes");
            }
            WIN32_FIND_DATAA kTempFindData;
            hFind = FindFirstFileA(szFilePath, &kTempFindData);
            if (hFind == INVALID_HANDLE_VALUE) {
                m_iErrorCode = 2;
                return false;
            }
            m_iErrorCode = 12;
            FindClose(hFind);
        } else {
            FindClose(hFind);
            if (memcmp(m_aFindData, &kFindData, sizeof(kFindData)) != 0) {
                m_uiFlags |= 2;
                memcpy(m_aFindData, &kFindData, sizeof(kFindData));
            }
            m_pIOObject = CreateFileStream(szFilePath, iMode);
            if (m_pIOObject) {
                m_pIOObject->VirtualSlot14();
                if (!m_pIOObject->IsGood()) {
                    switch (errno) {
                    case EACCES:
                        m_iErrorCode = 9;
                        break;
                    case ENOENT:
                        m_iErrorCode = 2;
                        break;
                    default:
                        return false;
                    }
                }
            }
        }
    }
    m_pIOObject->Seek(0, g_aiFileSeekOrigins[0]);
    m_uiFileOffsetNextForm = 0;
    m_uiCountFormBytesRead = 0;
    m_uiChunkBytesRead = 0;
    memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
    if (!iMode && !m_kCurrentFormHeader.m_uiTag) {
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
