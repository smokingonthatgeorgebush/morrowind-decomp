// Small helpers for the DirectInput device, files and a few lists. Class and
// member names are working names unless a header already has the class.
#include <game/iterated_list.h>
#include <ni/NiRefObject.h>

typedef struct _iobuf FILE;

extern "C" {
__declspec(dllimport) int __cdecl _stricmp(const char* pcFirst, const char* pcSecond);
__declspec(dllimport) long __cdecl ftell(FILE* pFile);
__declspec(dllimport) int __cdecl fseek(FILE* pFile, long lOffset, int iOrigin);
__declspec(dllimport) int __cdecl rand();
__declspec(dllimport) void __cdecl free(void* pBlock);
}

struct DeviceObjectData {
    unsigned long m_uiOffset;
    unsigned long m_uiData;
    unsigned long m_uiTimeStamp;
    unsigned long m_uiSequence;
    void* m_pAppData;
};

struct InputDevice;
struct InputDeviceVtbl {
    void* m_apSlots00[10];
    long (__stdcall* GetDeviceData)(InputDevice*, unsigned long, DeviceObjectData*, unsigned long*, unsigned long);   // 0x28
};
struct InputDevice { InputDeviceVtbl* m_pVtbl; };

class InputReader {
public:
    void Flush();                               // 0x00406920
    int ReadKey(unsigned long* puiOffset);      // 0x00406950
    char m_pad00[0x28];
    InputDevice* m_pDevice;                     // +0x28
};

void InputReader::Flush() {
    if (m_pDevice) {
        unsigned long uiCount = 0xFFFFFFFF;
        m_pDevice->m_pVtbl->GetDeviceData(m_pDevice, sizeof(DeviceObjectData), 0, &uiCount, 0);
    }
}

// NOT MATCHING YET (0x00406950): (retried: dropping the data local and using a
// byte or masked local made no difference) the offset pointer and the key data are
// loaded in the other order.
int InputReader::ReadKey(unsigned long* puiOffset) {
    if (m_pDevice) {
        DeviceObjectData kData;
        unsigned long uiCount = 1;
        if (!m_pDevice->m_pVtbl->GetDeviceData(m_pDevice, sizeof(DeviceObjectData), &kData, &uiCount, 0) && uiCount) {
            unsigned long uiData = kData.m_uiData;
            *puiOffset = kData.m_uiOffset;
            return (uiData & 0x80) ? 1 : 2;
        }
    }
    return 0;
}

struct NamedEntry {
    char m_pad00[0x10];
    const char* m_pcName;                       // +0x10
};

class NamedList : public IteratedList {
public:
    NamedEntry* FindByName(const char* pcName);   // 0x00432300
};

// NOT MATCHING YET (0x00432300): registers only; `this` and the
// imported _stricmp pointer are allocated the other way round.
NamedEntry* NamedList::FindByName(const char* pcName) {
    for (Node* p = GetFirst(); p; p = GetNext()) {
        if (!_stricmp(pcName, ((NamedEntry*)p->m_pData)->m_pcName)) return (NamedEntry*)p->m_pData;
    }
    return 0;
}

class SizedFile {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10();
    virtual void Open();                        // 0x14
    long GetLength();                           // 0x00475670
    char m_pad04[0x10];
    FILE* m_pFile;                              // +0x14
};

long SizedFile::GetLength() {
    long lLength = 0;
    Open();
    if (m_pFile) {
        long lPosition = ftell(m_pFile);
        fseek(m_pFile, 0, 2);
        lLength = ftell(m_pFile);
        fseek(m_pFile, lPosition, 0);
    }
    return lLength;
}

class VariantPicker {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10();
    virtual void Refresh(int bAll);             // 0x14
    void PickRandom();                          // 0x004812a0
    void SetPicked(int iPicked) {
        if (iPicked >= 0 && iPicked < 10) m_iPicked = iPicked;
        Refresh(1);
    }
    char m_pad04[0x4C];
    char m_acChances[10];                       // +0x50
    char m_pad5A[0x1A];
    int m_iPicked;                              // +0x74
};

// NOT MATCHING YET (0x004812a0): registers and one loop branch differ.
void VariantPicker::PickRandom() {
    unsigned int uiRoll = rand() % 100;
    int iTotal = 0;
    for (unsigned int i = 0; i < 10; i++) {
        iTotal += m_acChances[i];
        if (uiRoll < (unsigned int)iTotal) {
            SetPicked(i);
            return;
        }
    }
    SetPicked(10);
}

struct Sleeper {
    char m_pad00[0x228];
    unsigned char m_ucState;                    // +0x228
};
void __stdcall WakeSleeper(Sleeper* pSleeper, unsigned char bForce);   // 0x00552290

// NOT MATCHING YET (0x00552de0): registers and push placement differ.
void __stdcall WakeIfSleeping(Sleeper* pSleeper, unsigned char bForce) {   // 0x00552de0
    if (bForce && pSleeper->m_ucState == 2) WakeSleeper(pSleeper, bForce);
}

struct Settings {
    char m_pad00[0xB376];
    bool m_bFrozen;                             // +0xB376
};
extern Settings** g_ppSettings;                 // 0x007c67e0

class CachedValue {
public:
    int Get();                                  // 0x004a9780
    void Update();                              // 0x004a97a0
    char m_pad00[0x14];
    int m_iValue;                               // +0x14
};

int CachedValue::Get() {
    if (!(*g_ppSettings)->m_bFrozen) Update();
    return m_iValue;
}

extern bool g_bFirstPending;                    // 0x007c9a88
extern bool g_bSecondPending;                   // 0x007c9c90

class PendingOwner {
public:
    void Cancel();                              // 0x0048f900
    void Apply(int iFirst, int iSecond);        // 0x0048f5f0
    char m_pad00[0xB518];
    volatile bool m_bCancelled;                 // +0xB518
};

void PendingOwner::Cancel() {
    m_bCancelled = true;
    Apply(0, 0);
    g_bFirstPending = false;
    g_bSecondPending = false;
}

struct Switchable {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void Enable(int bOn);               // 0x50
};
struct SwitchEntry {
    Switchable* m_pTarget;
    int m_iField4;
    int m_iField8;
};

class SwitchTable {
public:
    void EnableAll();                           // 0x0051c440
    char m_pad00[0x50];
    unsigned int m_uiCount;                     // +0x50
    SwitchEntry* m_pEntries;                    // +0x54
};

void SwitchTable::EnableAll() {
    if (m_pEntries) {
        for (unsigned int i = 0; i < m_uiCount; i++) m_pEntries[i].m_pTarget->Enable(1);
    }
}

struct OwnedPolymorphic { virtual ~OwnedPolymorphic(); };

class BufferSet {
public:
    void Destroy();                             // 0x0042dda0
    void DestroyRest();                         // 0x0042d410
    char m_pad00[0x64];
    void* m_pFirst;                             // +0x64
    char m_pad68[8];
    void* m_pSecond;                            // +0x70
    OwnedPolymorphic* m_pThird;                 // +0x74
    OwnedPolymorphic* m_pFourth;                // +0x78
};

void BufferSet::Destroy() {
    if (m_pSecond) operator delete(m_pSecond);
    delete m_pThird;
    delete m_pFourth;
    if (m_pFirst) operator delete(m_pFirst);
    DestroyRest();
}

struct DetachingNode {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37();
    virtual NiPointer<NiRefObject> DetachChild(NiRefObject* pChild);   // 0x98
};

class ChildHolder {
public:
    void DetachCurrent();                       // 0x00408940
    char m_pad00[0x40];
    DetachingNode* m_pParent;                   // +0x40
    NiRefObject* m_pChild;                      // +0x44
};

void ChildHolder::DetachCurrent() {
    m_pParent->DetachChild(m_pChild);
    m_pChild = 0;
}

struct ObjectTag {
    int Get();                                  // 0x004ee8b0
};
struct ContainerObject {
    int m_iField0;
    ObjectTag m_kTag;                           // +0x04
    void* FindActor();                          // 0x004e50c0
};

class ReferenceHolder {
public:
    bool Attach();                              // 0x004d9dd0
    void AttachReference(ContainerObject* pObject);   // 0x004d9e10
    char m_pad00[0x18];
    ContainerObject* m_pObject;                 // +0x18
};

bool ReferenceHolder::Attach() {
    ContainerObject* pObject = m_pObject;
    if (pObject) {
        if (pObject->m_kTag.Get() == 0x52464552 && pObject->FindActor()) AttachReference(pObject);
        return true;
    }
    return false;
}

class FoundTarget {
public:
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
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88(); virtual void V89();
    virtual void V90(); virtual void V91(); virtual void V92(); virtual void V93(); virtual void V94();
    virtual void Accept(int iValue, int iKey);  // 0x17C
};

class TargetFinder {
public:
    FoundTarget* Find(int iKey);                // 0x00496ff0
    void Send(int iValue, int iKey);            // 0x00497150
};

void TargetFinder::Send(int iValue, int iKey) {
    FoundTarget* pTarget = Find(iKey);
    if (pTarget) pTarget->Accept(iValue, iKey);
}

struct SharedValue {
    SharedValue(const SharedValue& kOther);     // 0x00405450
    ~SharedValue();
    void* m_pData;
};

class SharedValueOwner {
public:
    SharedValue GetValue();                     // 0x005370f0
    char m_pad00[0x1D4];
    SharedValue m_kValue;                       // +0x1D4
};

SharedValue SharedValueOwner::GetValue() {
    return m_kValue;
}
