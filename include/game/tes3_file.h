// TES3File: a master, plugin or save file (MWSE TES3::GameFile).
#ifndef GAME_TES3_FILE_H
#define GAME_TES3_FILE_H

#include <mw/common.h>
#include <game/stl_list.h>
#include <game/iterated_list.h>
#include <ni/NiRefObject.h>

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
    virtual void VirtualSlot14();
    virtual unsigned int GetFileSize();                                    // +0x18: working name
    unsigned int GetPosition();   // 0x00475850
    bool IsGood();                // 0x00694100
};

// The master-name and master-size lists use the same container as the
// rest of the game; GetCount is the folded first-field getter (0x004ee8b0).
typedef StlList MasterNameList;

// Stream factory and buffer size used when opening a game file.
extern FileStream* (*g_pfnCreateFileStream)(const char* pcPath, int iMode, unsigned int uiBufferSize);  // 0x007c29e4
extern unsigned int g_uiFileStreamBufferSize;   // 0x00793eb8

inline FileStream* CreateFileStream(const char* pcPath, int iMode, unsigned int uiBufferSize = g_uiFileStreamBufferSize) {
    return g_pfnCreateFileStream(pcPath, iMode, uiBufferSize);
}

// Seek origins by index: SEEK_SET, SEEK_CUR, SEEK_END.
extern int g_aiFileSeekOrigins[3];   // 0x0074f1e8

extern const char* g_pcAnimGroupListName;   // 0x007c952c: names the list being built

// An entry of m_pAliases: a name and the text that replaces it.
struct TES3FileAlias {
    char m_szName[32];   // +0x00
    char m_szAlias[1];   // +0x20
};

class TES3File {
public:
    TES3File(const char* pcPath, const char* pcFileName, int iMode);   // 0x004b3f10
    ~TES3File();                                                       // 0x004b4140
    int ReadHeader();                                                  // 0x004b4940: working name; 0 on success
    const char* FindAlias(const char* pcName);                         // 0x004b6d20: working name
    bool IsOpen();                                                         // 0x004b4500 (folded)
    bool Reopen(int iMode, bool bWritable);                                  // 0x004b4510
    bool LoadByPath(const char* pcPath, const char* pcFileName, int iMode, bool bWritable);   // 0x004b4530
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
    bool SetSubrecordFileOffset(unsigned int uiOffset);  // 0x004b6660: working name
    TES3File* GetMaster(unsigned int uiIndex);
    int GetMasterIndex(TES3File* pMaster);  // 0x004b5e40: 1-based, 0 if absent
    bool HasAlteredMasters();                // 0x004b6040: working name
    bool NextRecord(bool bSkipDeleted);      // 0x004b6380
    bool ReadChunkData(void* pData, unsigned int uiMaxSize);   // 0x004b6880
    bool CheckActiveMasters(StlList* pFiles);            // 0x004b5ae0: working name
    bool CollectActiveMods2(StlList* pFiles, bool bReport);  // 0x004b5bb0
    const char* GetMasterName(unsigned int uiIndex);  // 0x004b5d30: 1-based
    unsigned int GetMasterCount();                    // 0x004b5dc0: working name
    bool HasMaster(const char* pcName);               // 0x004b5dd0
    void ClearMasters();                              // 0x004b5ea0: working name
    void AddMaster(const char* pcName);               // 0x004b5f50: working name
    bool GetFlag01();           // 0x004b6190: m_uiFlags bit 0
    unsigned char GetFlag08();  // 0x004b62b0: m_uiFlags bit 3
    // The size of the subrecord being read.
    unsigned int GetChunkSize() { return m_kCurrentChunkHeader.m_uiSize; }
    unsigned char GetFlag10();  // 0x004b61d0: m_uiFlags bit 4
    unsigned char GetFlag20();  // 0x004b6200: m_uiFlags bit 5
    unsigned char GetFlag40();  // 0x004b6240: m_uiFlags bit 6
    unsigned char GetToLoad();  // 0x004b6250: m_uiFlags bit 2
    void SetToLoad(bool bLoad);
    int GetModIndex();          // 0x004b6d70: working name; top byte of m_uiFlags

    int m_iErrorCode;                      // +0x000
    FileStream* m_pIOObjectBeforeSave;     // +0x004
    FileStream* m_pIOObject;               // +0x008
    char m_szFileName[260];                // +0x00C
    char m_szPath[260];                    // +0x110
    char* m_pBuffer;                       // +0x214: working name
    unsigned int m_uiBufferSize;           // +0x218
    int m_i21C;                            // +0x21C
    // Where a cell was last read from this file. Working names.
    unsigned int m_uiCellRecordOffset;     // +0x220
    Cell* m_pCellOfRecord;                 // +0x224
    unsigned int m_uiCellSearchOffset;     // +0x228: where to go on looking for a reference, or 0
    RecordHeader m_kCurrentFormHeader;     // +0x22C
    SubrecordHeader m_kCurrentChunkHeader; // +0x23C
    unsigned int m_uiFileSize;             // +0x244: upper bound checked by SetFilePointer
    unsigned int m_uiFileOffsetNextForm;   // +0x248
    unsigned int m_uiCountFormBytesRead;   // +0x24C
    unsigned int m_uiChunkBytesRead;           // +0x250: bytes read from the current subrecord
    RecordHeader m_kWriteFormHeader;       // +0x254
    unsigned int m_uiFileOffsetCurrentForm;// +0x264
    unsigned int m_uiBytesWritten;         // +0x268
    char m_aFindData[0x140];               // +0x26C: WIN32_FIND_DATAA
    float m_fVersion;                      // +0x3AC
    unsigned int m_uiHeaderFlags;          // +0x3B0: HEDR flags
    char m_szAuthor[32];                   // +0x3B4
    char m_szDescription[256];             // +0x3D4
    unsigned int m_uiCountRecords;         // +0x4D4
    unsigned int m_uiFlags;                // +0x4D8: bit 2 to load; bits 0, 3, 4, 5, 6 read by accessors
    int m_iLoadIndex;                      // +0x4DC
    MasterNameList* m_pMasterNames;        // +0x4E0
    MasterNameList* m_pMasterFileSizes;    // +0x4E4
    TES3File** m_ppMasters;                // +0x4E8
    int m_i4EC;                            // +0x4EC
    char m_aSaveHeader[0x7C];              // +0x4F0: working name
    NiPointer<NiRefObject> m_spScreenShot; // +0x56C: working name
    IteratedList* m_pAliases;              // +0x570: of TES3FileAlias; working name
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
MW_ASSERT_OFFSET(TES3File, m_pAliases, 0x570);

#endif // GAME_TES3_FILE_H
