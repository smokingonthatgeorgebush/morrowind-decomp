// TES3ArchiveFile: a file inside a BSA archive. All the files of an archive
// share its stream, so each puts it at its own position before it reads.
#include <game/archive_file.h>
#include <stdio.h>

int TES3ArchiveFile::Read(void* pBuffer, unsigned int uiSize) {   // 0x00494250
    m_pLock->Enter(m_pArchive->m_acName);
    if (m_pArchive->GetPosition() != m_iStart + m_iPosition) m_pArchive->Seek(m_iStart + m_iPosition, SEEK_SET);
    int iRead = m_pArchive->Read(pBuffer, uiSize);
    m_iPosition += iRead;
    m_pLock->Leave();
    return iRead;
}

void TES3ArchiveFile::Seek(unsigned int uiPosition, int iOrigin) {   // 0x004942d0
    m_pLock->Enter("TES3ArchiveFile::Seek");
    m_pArchive->VirtualSlot14();
    if (iOrigin == SEEK_CUR) {
        m_iPosition += uiPosition;
    } else if (iOrigin == SEEK_END) {
        m_iPosition = m_iSize + uiPosition;
    } else {
        m_iPosition = uiPosition;
    }
    m_pLock->Leave();
}
