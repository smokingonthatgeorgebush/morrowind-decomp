// TES3File: a master, plugin or save file (MWSE TES3::GameFile).
#ifndef GAME_TES3_FILE_H
#define GAME_TES3_FILE_H

#include <mw/common.h>
#include <game/stl_list.h>

class Cell;
struct _SYSTEMTIME;

struct RecordHeader {        // MWSE GameFile::Header
    unsigned int m_uiTag;
    unsigned int m_uiSize;
    unsigned int m_uiUnknown;
    unsigned int m_uiFlags;
};

struct SubrecordHeader {     // MWSE GameFile::ChunkHeader
    unsigned int m_uiTag;
    unsigned int m_uiSize;
};

class FileStream {
public:
    virtual ~FileStream();     // vtable +0x00 (scalar deleting destructor)
    virtual void VirtualSlot4();
    virtual int Read(void* pBuffer, unsigned int uiSize);                  // +0x08
    virtual unsigned int Write(const void* pBuffer, unsigned int uiSize);  // +0x0C
    virtual void Seek(unsigned int uiPosition, int iOrigin);              // +0x10
    unsigned int GetPosition();   // 0x00475850
};

// The master-name and master-size lists use the same container as the
// rest of the game; GetCount is the folded first-field getter (0x004ee8b0).
typedef StlList MasterNameList;

// Seek origins by index: SEEK_SET, SEEK_CUR, SEEK_END.
extern int g_aiFileSeekOrigins[3];   // 0x0074f1e8

class TES3File {
public:
    int Reopen(int iMode, int iWritable);                                  // 0x004b4510
    int LoadByPath(char* pcPath, char* pcFileName, int iMode, int iWritable);   // 0x004b4530
    bool Close();                                                          // 0x004b47c0
    bool Delete();                                                         // 0x004b48f0
    void GetModifiedTime(_SYSTEMTIME* pTime);                              // 0x004b5ab0: working name
    bool SetFilePointer(unsigned int uiOffset);                            // 0x004b6520
    int WriteRecordCount();                                                // 0x004b5440: working name
    int Write(const void* pData, unsigned int uiSize);                     // 0x004b6cd0
    int WriteRecordHeader(int iTag);                                       // 0x004b6a70
    int WriteRecordHeader(int iTag, unsigned int uiFlags);                 // 0x004b6b00
    int EndRecord();                                                       // 0x004b6c50
    int WriteChunkData(unsigned int uiTag, const void* pData, unsigned int uiSize);   // 0x004b6ba0
    bool ReadRecordHeader();                                               // 0x004b6a40: clears it on failure
    bool HasNextSubrecord();                                               // 0x004b67f0
    unsigned int GetNextSubrecord();
    unsigned int GetFirstSubrecord();
    void StartRecord();                      // 0x004b6310: working name
    unsigned int GetSubrecordFileOffset();   // 0x004b6640: working name
    TES3File* GetMaster(unsigned int uiIndex);
    int GetMasterIndex(TES3File* pMaster);  // 0x004b5e40: 1-based, 0 if absent
    const char* GetMasterName(unsigned int uiIndex);  // 0x004b5d30: 1-based
    bool HasMaster(const char* pcName);               // 0x004b5dd0
    void ClearMasters();                              // 0x004b5ea0: working name
    void AddMaster(const char* pcName);               // 0x004b5f50: working name
    unsigned char GetFlag01();  // 0x004b6190: m_uiFlags bit 0
    unsigned char GetFlag08();  // 0x004b62b0: m_uiFlags bit 3
    unsigned char GetFlag10();  // 0x004b61d0: m_uiFlags bit 4
    unsigned char GetFlag20();  // 0x004b6200: m_uiFlags bit 5
    unsigned char GetFlag40();  // 0x004b6240: m_uiFlags bit 6
    unsigned char GetToLoad();  // 0x004b6250: m_uiFlags bit 2
    void SetToLoad(bool bLoad);

    int m_iErrorCode;                      // +0x000
    FileStream* m_pIOObjectBeforeSave;     // +0x004
    FileStream* m_pIOObject;               // +0x008
    char m_szFileName[260];                // +0x00C
    char m_szPath[260];                    // +0x110
    char m_pad214[0x224 - 0x214];
    Cell* m_pCell224;                      // +0x224
    int m_i228;                            // +0x228
    RecordHeader m_kCurrentFormHeader;     // +0x22C
    SubrecordHeader m_kCurrentChunkHeader; // +0x23C
    unsigned int m_uiFileSize;             // +0x244: upper bound checked by SetFilePointer
    unsigned int m_uiFileOffsetNextForm;   // +0x248
    unsigned int m_uiCountFormBytesRead;   // +0x24C
    unsigned int m_uiUnknown250;           // +0x250: cleared on each subrecord
    RecordHeader m_kWriteFormHeader;       // +0x254
    unsigned int m_uiFileOffsetCurrentForm;// +0x264
    unsigned int m_uiBytesWritten;         // +0x268
    char m_aFindData[0x140];               // +0x26C: WIN32_FIND_DATAA
    float m_fVersion;                      // +0x3AC
    char m_pad3B0[4];
    char m_szAuthor[32];                   // +0x3B4
    char m_szDescription[256];             // +0x3D4
    unsigned int m_uiCountRecords;         // +0x4D4
    unsigned int m_uiFlags;                // +0x4D8: bit 2 to load; bits 0, 3, 4, 5, 6 read by accessors
    int m_iLoadIndex;                      // +0x4DC
    MasterNameList* m_pMasterNames;        // +0x4E0
    MasterNameList* m_pMasterFileSizes;    // +0x4E4
    TES3File** m_ppMasters;                // +0x4E8
};
MW_ASSERT_OFFSET(TES3File, m_szPath, 0x110);
MW_ASSERT_OFFSET(TES3File, m_kCurrentFormHeader, 0x22C);
MW_ASSERT_OFFSET(TES3File, m_kCurrentChunkHeader, 0x23C);
MW_ASSERT_OFFSET(TES3File, m_uiFileOffsetNextForm, 0x248);
MW_ASSERT_OFFSET(TES3File, m_kWriteFormHeader, 0x254);
MW_ASSERT_OFFSET(TES3File, m_fVersion, 0x3AC);
MW_ASSERT_OFFSET(TES3File, m_uiCountRecords, 0x4D4);
MW_ASSERT_OFFSET(TES3File, m_pMasterNames, 0x4E0);
MW_ASSERT_OFFSET(TES3File, m_ppMasters, 0x4E8);

#endif // GAME_TES3_FILE_H
