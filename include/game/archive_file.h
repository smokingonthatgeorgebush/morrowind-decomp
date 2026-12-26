// TES3ArchiveFile: one file inside a BSA archive, read as a stream (the class
// name is in the game's own strings).
#ifndef GAME_ARCHIVE_FILE_H
#define GAME_ARCHIVE_FILE_H

#include <game/critical_section.h>
#include <game/tes3_file.h>

// The archive itself. Working names.
class ArchiveStream : public FileStream {
public:
    char m_pad04[0x1D];
    char m_acName[1];                   // +0x21: who holds the lock, while it reads
};

class TES3ArchiveFile : public FileStream {
public:
    virtual int Read(void* pBuffer, unsigned int uiSize);     // 0x08 (override): 0x00494250
    virtual void Seek(unsigned int uiPosition, int iOrigin);  // 0x10 (override): 0x004942d0

    // Working names.
    char m_pad04[0x12C];
    CriticalSection* m_pLock;           // +0x130: of the archive, which its files share
    ArchiveStream* m_pArchive;          // +0x134
    int m_iStart;                       // +0x138: in the archive
    int m_iSize;                        // +0x13C
    int m_iPosition;                    // +0x140: in this file
};
MW_ASSERT_OFFSET(TES3ArchiveFile, m_iPosition, 0x140);

#endif // GAME_ARCHIVE_FILE_H
