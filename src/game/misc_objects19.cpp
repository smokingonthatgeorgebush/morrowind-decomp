// The alchemy menu, mouse hit-testing of menus, ending a record in a TES
// file, loading an object's mesh and an actor's spell list.
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>
#include <game/ui_id.h>

class Element {
public:
    ~Element();
    bool FUN_00587730(int iX, int iY);   // contains the point
    char m_pad00[0x1C];
    Element** m_ppChildrenBegin;   // +0x1C
    Element** m_ppChildrenEnd;     // +0x20
    char m_pad24[0x75 - 0x24];
    bool m_bVisible;               // +0x75
    char m_pad76[0x7F - 0x76];
    bool m_bConsumeMouseEvents;    // +0x7F
};
struct AlchemyState {
    char m_pad00[0x88];
    int m_i88;   // +0x88
};
class MenuController {
public:
    char m_pad00[0x10];
    AlchemyState* m_p10;   // +0x10
};
class WorldController {
public:
    char m_pad000[0x2E4];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;

extern UI_ID g_idMenuAlchemy;
Element* UI_FindMenu(UI_ID id);
bool FUN_00595270(UI_ID id);   // request menu mode off
void FUN_0059ba70();           // clear the alchemy selection
void FUN_005d1ad0(int iUnknown1, UI_ID id, int iUnknown2, int iUnknown3, int iUnknown4);
void FUN_005cc910();

bool UI_CloseAlchemyMenu() {
    FUN_0059ba70();
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    g_pWorldController->m_pMenuController->m_p10->m_i88 = 0;
    if (pMenu) delete pMenu;
    FUN_005d1ad0(0, (UI_ID)0x80C4, 0, 0, 0);
    FUN_00595270(g_idMenuAlchemy);
    FUN_005cc910();
    return true;
}

class MenuInputController {
public:
    Element* CheckMouseEventInChildren(Element* pParent, int iX, int iY);
};

// NOT MATCHING YET (0x0058ede0): 3 bytes; the original reads the first
// visibility flag into al (we use cl), so it reloads the parent before looping.
Element* MenuInputController::CheckMouseEventInChildren(Element* pParent, int iX, int iY) {
    for (Element** pp = pParent->m_ppChildrenEnd; pp != pParent->m_ppChildrenBegin; pp--) {
        Element* pChild = pp[-1];
        if (pChild->m_bVisible) {
            Element* pHit = CheckMouseEventInChildren(pChild, iX, iY);
            if (pHit) return pHit;
            if (pChild->m_bVisible && pChild->m_bConsumeMouseEvents && pChild->FUN_00587730(iX, iY)) return pChild;
        }
    }
    return 0;
}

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
