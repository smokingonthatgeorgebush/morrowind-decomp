// Small lookups and scene-node helpers. Class and member names are working
// names unless a header already has the class.
#include <new>
#include <game/iterated_list.h>

extern "C" {
__declspec(dllimport) int __stdcall lstrlenA(const char* pcString);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int uiCodePage, unsigned long uiFlags,
    const char* pcSource, int iSourceLength, unsigned short* pwDest, int iDestLength);
__declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);
}

struct RecordQuery {
    char m_pad00[0x18];
    int m_iGroup;                               // +0x18
    char m_pad1C[0x10];
    unsigned int m_uiIndex;                     // +0x2C
    char m_pad30[0x20];
};

struct RecordGroup {
    char m_pad00[0x94];
    void** m_apItems;                           // +0x94
    char m_pad98[4];
    unsigned int m_uiCount;                     // +0x9C
};

class RecordTable {
public:
    bool Find(RecordQuery* pQuery, const char* pcName, int iFlags);   // 0x004cc750
    void* GetItem(const char* pcName);          // 0x004cd000
    bool Apply(RecordQuery* pQuery, int iValue);    // 0x004cd0a0
    bool ApplyByName(const char* pcName, int iValue);   // 0x004cd060
    void Revert(RecordQuery* pQuery, int iValue);   // 0x004cd460
    void RevertByName(const char* pcName, int iValue);  // 0x004cd420
    char m_pad00[0x1C];
    RecordGroup** m_apGroups;                   // +0x1C
};

void* RecordTable::GetItem(const char* pcName) {
    RecordQuery kQuery;
    if (!Find(&kQuery, pcName, 0)) return 0;
    RecordGroup* pGroup = m_apGroups[kQuery.m_iGroup];
    if (pGroup->m_uiCount <= kQuery.m_uiIndex) return 0;
    return pGroup->m_apItems[kQuery.m_uiIndex];
}

bool RecordTable::ApplyByName(const char* pcName, int iValue) {
    RecordQuery kQuery;
    if (!Find(&kQuery, pcName, 0)) return false;
    return Apply(&kQuery, iValue);
}

void RecordTable::RevertByName(const char* pcName, int iValue) {
    RecordQuery kQuery;
    if (Find(&kQuery, pcName, 0)) Revert(&kQuery, iValue);
}

struct TypedObject {
    int GetType();                              // 0x006b6e20
};

class TypedOwner {
public:
    int IsTypeTwoOrThree();                     // 0x0050fc90
    void* m_pField00;
    TypedObject* m_pObject;                     // +0x04
};

int TypedOwner::IsTypeTwoOrThree() {
    if (m_pObject && (m_pObject->GetType() == 2 || m_pObject->GetType() == 3)) return 1;
    return 0;
}

void AppendWideString(unsigned short** ppwOut, const char* pcSource) {   // 0x004f7070
    int iLength = lstrlenA(pcSource);
    unsigned short* pwOut = *ppwOut;
    if (iLength) iLength = MultiByteToWideChar(0, 0, pcSource, iLength, pwOut, iLength);
    pwOut[iLength] = 0;
    *ppwOut += iLength + 1;
}

struct FixedName {
    FixedName(const char* pcName);              // 0x006e7cd0
    FixedName(const FixedName& kOther);
    void* m_pData;
};
extern const char g_acNoName[];                 // 0x007de664

struct NamedTarget {
    char m_pad00[0x2C];
    const char* m_pcName;                       // +0x2C
};
struct NamedLink {
    char m_pad00[0x10];
    NamedTarget* m_pTarget;                     // +0x10
};

class NameSource {
public:
    FixedName GetName();                        // 0x00561920
    char m_pad00[0x14];
    NamedLink* m_pLink;                         // +0x14
};

// NOT MATCHING YET (0x00561920): one byte long.
FixedName NameSource::GetName() {
    if (!m_pLink) return FixedName(g_acNoName);
    return FixedName(m_pLink->m_pTarget->m_pcName);
}

struct SceneNode {
    virtual void Slot00();
    void SetProperty(void* pProperty);          // 0x006ea1a0
    void UpdateProperties();                    // 0x006eb0e0
    void UpdateEffects();                       // 0x006eb380
    void Update(float fTime, int iControllers, int iBounds);   // 0x006eb000
};

class NodeOwner {
public:
    bool Rebuild(void* pProperty);              // 0x004f1850
    void ResetNode(int iMode);                  // 0x004f1670
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76();
    virtual void Release();                     // 0x134
    char m_pad04[0x0C];
    SceneNode* m_pNode;                         // +0x10
};

bool NodeOwner::Rebuild(void* pProperty) {
    Release();
    ResetNode(0);
    m_pNode->SetProperty(pProperty);
    m_pNode->UpdateProperties();
    m_pNode->UpdateEffects();
    m_pNode->Update(0.0f, 0, 1);
    return true;
}

struct Offset3 {
    Offset3() {}
    Offset3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
};
struct OffsetNode {
    char m_pad00[0xB8];
    Offset3 m_kOffset;                          // +0xB8
};

class OffsetSource {
public:
    Offset3 GetOffset();                        // 0x0051a8a0
    char m_pad00[0x78];
    OffsetNode** m_ppNode;                      // +0x78
};

// NOT MATCHING YET (0x0051a8a0): the copy uses an extra register.
Offset3 OffsetSource::GetOffset() {
    return *(m_ppNode ? &(*m_ppNode)->m_kOffset : &Offset3(0.0f, 0.0f, 0.0f));
}

class IndexedRecords {
public:
    void* Lookup(const struct CellKey* pKey);   // 0x004ccfb0
    char m_pad00[0x2C];
    short m_aasIndex[1][16];                    // +0x2C
};
struct CellKey {
    char m_pad00[0x18];
    int m_iRow;                                 // +0x18
    char m_pad1C[0x10];
    int m_iColumn;                              // +0x2C
};
struct FlaggedRecord {
    char m_pad00[8];
    unsigned int m_uiFlags;                     // +0x08
};
struct RecordHolder {
    char m_pad00[0x20];
    IteratedList* m_pRecords;                   // +0x20
};
struct DataRoot {
    RecordHolder* m_pHolder;
};
extern DataRoot* g_pDataRoot;                   // 0x007c67e0

static inline FlaggedRecord* RecordAt(int iIndex) {
    return (FlaggedRecord*)g_pDataRoot->m_pHolder->m_pRecords->GetAt(iIndex)->m_pData;
}

// NOT MATCHING YET (0x004ccfb0): one byte short; the global is
// loaded before the index is pushed, so ours uses eax for it.
void* IndexedRecords::Lookup(const CellKey* pKey) {
    int iIndex = m_aasIndex[pKey->m_iRow][pKey->m_iColumn];
    if (iIndex != -1) {
        FlaggedRecord* pRecord = RecordAt(iIndex);
        bool bDeleted = (pRecord->m_uiFlags >> 5) & 1;
        return bDeleted ? 0 : pRecord;
    }
    return 0;
}

struct NamedNode {
    void SetName(const char* pcName);           // 0x006ea1a0
};
struct NodeList {
    char m_pad00[0x94];
    NamedNode** m_apChildren;                   // +0x94
    char m_pad98[4];
    unsigned int m_uiCount;                     // +0x9C
    NamedNode* GetAt(int i) { return m_uiCount > (unsigned int)i ? m_apChildren[i] : 0; }
};
struct NameBuffers {
    char* Get();                                // 0x004d51b0
};
extern NameBuffers g_kNameBuffers;              // 0x007cb478
extern const char g_acNumberedName[];           // 0x007a8e98

class NumberedNodes {
public:
    void SetNumber(int iNumber);                // 0x004f3240
    char m_pad00[0x18];
    NodeList* m_pRoot;                          // +0x18
};

void NumberedNodes::SetNumber(int iNumber) {
    if (m_pRoot) {
        char* pcName = g_kNameBuffers.Get();
        sprintf(pcName, g_acNumberedName, iNumber);
        ((NamedNode*)m_pRoot)->SetName(pcName);
        for (int i = 0; i < 3; i++) {
            NamedNode* pChild = m_pRoot->GetAt(i);
            if (pChild) pChild->SetName(pcName);
        }
    }
}

struct ShapeData {
    char m_pad00[0x2C];
    const char* m_pcName;                       // +0x2C
};
struct ShapeOwner {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual ShapeData* GetData();               // 0x2C
};
struct ShapeLink;
struct ShapeNode {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual ShapeLink* GetLink();               // 0xCC
    char m_pad04[0x10];
    ShapeOwner* m_pData;                        // +0x14
};
struct NameString {
    void Assign(const char* pcName);            // 0x006e7cd0
};

class ShapeHolder {
public:
    void SetShape(ShapeNode* pNode);            // 0x0053de70
    char m_pad00[0x38];
    ShapeNode* m_pNode;                         // +0x38
    ShapeLink* m_pLink;                         // +0x3C
    char m_pad40[0x0C];
    NameString m_kName;                         // +0x4C
};

void ShapeHolder::SetShape(ShapeNode* pNode) {
    if (pNode) {
        m_pNode = pNode;
        m_pLink = pNode->GetLink();
        m_kName.Assign(m_pNode->m_pData->GetData()->m_pcName);
    }
}
