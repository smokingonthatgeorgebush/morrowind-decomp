// Ending a record in a TES file, loading an object's mesh and an actor's
// spell list.
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>

#define MW_VSLOT(n) virtual void V##n();
class FileStream {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2)
    virtual unsigned int Write(const void* pBuffer, unsigned int uiSize);   // vtable +0x0C
    virtual void Seek(unsigned int uiPosition, int iOrigin);              // vtable +0x10
    void FUN_00475850();   // flush
};
struct RecordHeader {
    unsigned int m_uiTag;
    unsigned int m_uiSize;
    unsigned int m_uiUnknown;
    unsigned int m_uiFlags;
};
extern int DAT_0074f1e8;   // the seek origin used for headers
void FUN_00477400(const char* pcFormat, ...);   // log

class TES3File {
public:
    int EndRecord();
    int m_iError;                       // +0x000
    char m_pad004[4];
    FileStream* m_pStream;              // +0x008
    char m_pad00C[0x254 - 0xC];
    RecordHeader m_kWriteHeader;        // +0x254
    unsigned int m_uiRecordStart;       // +0x264
    unsigned int m_uiRecordSize;        // +0x268
    char m_pad26C[0x4D4 - 0x26C];
    int m_iRecordCount;                 // +0x4D4
};

int TES3File::EndRecord() {
    m_iRecordCount++;
    m_kWriteHeader.m_uiSize = m_uiRecordSize;
    m_pStream->Seek(m_uiRecordStart, DAT_0074f1e8);
    m_pStream->FUN_00475850();
    if (m_pStream->Write(&m_kWriteHeader, sizeof(m_kWriteHeader)) < sizeof(m_kWriteHeader)) {
        errno;
        m_iError = 10;
        FUN_00477400("Write Error in TES file");
        return m_iError;
    }
    m_iError = 0;
    return 0;
}

class NiNode : public NiRefObject {
};
class MeshData {
public:
    NiNode* FUN_004ee0a0(const char* pcPath);   // load a mesh
};
class NonDynamicData {
public:
    char m_pad00[0x14];
    MeshData* m_pMeshData;   // +0x14
};
class DataHandler {
public:
    NonDynamicData* m_pNonDynamicData;
};
extern DataHandler* g_pDataHandler;

#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class Object {
public:
    MW_VSLOT8(0) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15) MW_VSLOT(16) MW_VSLOT(17)
    MW_VSLOT(18) MW_VSLOT(19)
    virtual const char* GetModelPath();   // vtable +0x48
    bool LoadMesh();
    char m_pad04[0x10 - 4];
    NiPointer<NiNode> m_spMesh;           // +0x10
};

bool Object::LoadMesh() {
    char szPath[MAX_PATH];
    sprintf(szPath, "%s\\%s", "Meshes", GetModelPath());
    MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
    m_spMesh = pMeshData->FUN_004ee0a0(szPath);
    return m_spMesh != 0;
}
