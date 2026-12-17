// Small release, delete and lookup helpers. Class and member names are working
// names unless a header already has the class.
#include <game/iterated_list.h>

extern "C" __declspec(dllimport) void __cdecl free(void* pBlock);

struct ComObject;
struct ComObjectVtbl {
    long (__stdcall* QueryInterface)(ComObject*, const void*, void**);
    unsigned long (__stdcall* AddRef)(ComObject*);
    unsigned long (__stdcall* Release)(ComObject*);
};
struct ComObject { ComObjectVtbl* m_pVtbl; };

#define SAFE_RELEASE(p) if (p) { (p)->m_pVtbl->Release(p); (p) = 0; }

class ComHolder {
public:
    void ReleaseTargets();                      // 0x00650360
    char m_pad00[0x21C];
    ComObject* m_pFirst;                        // +0x21C
    ComObject* m_pSecond;                       // +0x220
};

void ComHolder::ReleaseTargets() {
    SAFE_RELEASE(m_pFirst);
    SAFE_RELEASE(m_pSecond);
}

class VertexSet {
public:
    long Reset();                               // 0x0065b1a0
    void* m_pVtbl;
    ComObject* m_pThird;                        // +0x04
    bool m_bFlag;                               // +0x08
    char m_pad09[3];
    int m_iKind;                                // +0x0C
    int m_iField10;
    ComObject* m_pFirst;                        // +0x14
    unsigned short m_usFirstCount;              // +0x18
    char m_pad1A[2];
    ComObject* m_pSecond;                       // +0x1C
    unsigned short m_usSecondCount;             // +0x20
};

long VertexSet::Reset() {
    SAFE_RELEASE(m_pFirst);
    SAFE_RELEASE(m_pSecond);
    SAFE_RELEASE(m_pThird);
    m_usFirstCount = 0;
    m_usSecondCount = 0;
    m_bFlag = false;
    m_iKind = 5;
    return 0;
}

struct TextureGrid {
    void* m_pField00;
    ComObject* m_apTextures[2][4];              // +0x04
    char m_pad24[4];
    void* m_pBuffer;                            // +0x28
};

void DestroyTextureGrid(TextureGrid* pGrid) {   // 0x0064f770
    if (pGrid) {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 4; j++) {
                SAFE_RELEASE(pGrid->m_apTextures[i][j]);
            }
        }
        free(pGrid->m_pBuffer);
        free(pGrid);
    }
}

struct DeletableObject {
    virtual ~DeletableObject();
};

extern DeletableObject* g_pFirstWindow;         // 0x007d57b4
extern DeletableObject* g_pSecondWindow;        // 0x007d57e0
void ShutdownWindowsFirst();                    // 0x0060b5a0
void ShutdownWindowsSecond();                   // 0x0060b670

void DeleteWindows() {                          // 0x0060b130
    delete g_pFirstWindow;
    g_pFirstWindow = 0;
    delete g_pSecondWindow;
    g_pSecondWindow = 0;
    ShutdownWindowsFirst();
    ShutdownWindowsSecond();
}

struct KeyedTable {
    void* m_pField00;
    void** m_apItems;                           // +0x04
};
struct KeyedEntry {
    void* m_pField00;
    int m_iKey;                                 // +0x04
    KeyedTable* m_pTable;                       // +0x08
};

class KeyedLookup {
public:
    void* Find(int iKey, int iIndex);           // 0x004997a0
    void* m_pField00;
    IteratedList m_kEntries;                    // +0x04
};

// NOT MATCHING YET (0x004997a0): 2 bytes short; the original keeps the zero
// result in a register from before the walk.
void* KeyedLookup::Find(int iKey, int iIndex) {
    void* pResult = 0;
    for (IteratedList::Node* p = m_kEntries.GetFirst(); p; p = m_kEntries.GetNext()) {
        if (((KeyedEntry*)p->m_pData)->m_iKey == iKey) {
            KeyedEntry* pEntry = (KeyedEntry*)p->m_pData;
            if (pEntry->m_pTable) return pEntry->m_pTable->m_apItems[iIndex];
            break;
        }
    }
    return pResult;
}

struct ListOwnerObject {
    virtual ~ListOwnerObject();
};

class DataListOwner {
public:
    void Clear();                               // 0x004f30c0
    void AfterClear();                          // 0x004f31a0
    char m_pad00[0x0C];
    IteratedList* m_pList;                      // +0x0C
};

void DataListOwner::Clear() {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        delete p->m_pData;
        m_pList->RemoveNode(p);
    }
    delete m_pList;
    m_pList = 0;
    AfterClear();
}

struct ChainedObject {
    virtual ~ChainedObject();
    char m_pad04[0x1C];
    ChainedObject* m_pNext;                     // +0x20
};

void DeleteChain(ChainedObject* pObject) {   // 0x004c3ae0
    while (pObject) {
        ChainedObject* pNext = pObject->m_pNext;
        delete pObject;
        pObject = pNext;
    }
}

struct OwnedRecord { ~OwnedRecord(); };         // 0x0051b880

class RecordOwner {
public:
    void DeleteRecord();                        // 0x00484740
    char m_pad00[0xB4EC];
    OwnedRecord* m_pRecord;                     // +0xB4EC
};

void RecordOwner::DeleteRecord() {
    delete m_pRecord;
}
