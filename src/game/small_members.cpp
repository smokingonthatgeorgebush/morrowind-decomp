// Small member functions whose classes are otherwise unknown. Class and
// member names are working names unless a header already has the class.
#include <ni/NiRefObject.h>
#include <game/iterated_list.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long uiMilliseconds);

class Toggle {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
    virtual void SetOn(int bOn);                // 0x50
    virtual bool IsOn();                        // 0x54
};

class ToggleGroup {
public:
    void SaveAndEnableAll();                    // 0x00421450
    void RestoreAll();                          // 0x004214b0
    char m_pad00[0x20];
    Toggle* m_apToggles[4];                     // +0x20
    char m_pad30[4];
    unsigned char m_abSaved[4];                 // +0x34
};

void ToggleGroup::SaveAndEnableAll() {
    m_abSaved[0] = m_apToggles[0]->IsOn();
    m_abSaved[1] = m_apToggles[1]->IsOn();
    m_abSaved[2] = m_apToggles[2]->IsOn();
    m_abSaved[3] = m_apToggles[3]->IsOn();
    m_apToggles[0]->SetOn(1);
    m_apToggles[1]->SetOn(1);
    m_apToggles[2]->SetOn(1);
    m_apToggles[3]->SetOn(1);
}

void ToggleGroup::RestoreAll() {
    m_apToggles[0]->SetOn(m_abSaved[0]);
    m_apToggles[1]->SetOn(m_abSaved[1]);
    m_apToggles[2]->SetOn(m_abSaved[2]);
    m_apToggles[3]->SetOn(m_abSaved[3]);
}

class FourSetter {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void SetFirst(int iValue);          // 0x08
    virtual void SetSecond(int iValue);         // 0x0C
    virtual void SetThird(int iValue);          // 0x10
    virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28();
    virtual void SetSixth(int iValue);          // 0x2C
    void Apply();                               // 0x00429870
    void Set(int iFirst, int iSecond, int iThird, int iFourth, int iFifth, int iSixth);   // 0x00429830
};

void FourSetter::Set(int iFirst, int iSecond, int iThird, int iFourth, int iFifth, int iSixth) {
    SetFirst(iFirst);
    SetSecond(iSecond);
    SetThird(iThird);
    SetSixth(iSixth);
    Apply();
}

struct Releasable {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Release();                     // 0x08
};

class ReleasablePair {
public:
    void ReleaseBoth();                         // 0x004408e0
    char m_pad00[0x3C];
    Releasable* m_pFirst;                        // +0x3C
    Releasable* m_pSecond;                       // +0x40
    char m_pad44[0x12C];
    int m_iField170;                            // +0x170
    char m_pad174[0x24];
    bool m_bReleased;                           // +0x198
    char m_pad199[0x37];
    int m_iField1D0;                            // +0x1D0
};

void ReleasablePair::ReleaseBoth() {
    if (m_pFirst) m_pFirst->Release();
    if (m_pSecond) m_pSecond->Release();
    m_pFirst = 0;
    m_pSecond = 0;
    m_iField170 = 0;
    m_iField1D0 = 0;
    m_bReleased = true;
}

struct OwnedFirst { ~OwnedFirst(); };           // 0x00404380
struct OwnedThird { ~OwnedThird(); };           // 0x0045c8e0

class ThreeOwned {
public:
    void DeleteAll();                           // 0x00425e60
    char m_pad00[4];
    OwnedFirst* m_pFirst;                       // +0x04
    char* m_pcSecond;                           // +0x08
    OwnedThird* m_pThird;                       // +0x0C
};

void ThreeOwned::DeleteAll() {
    if (m_pFirst) {
        delete m_pFirst;
        m_pFirst = 0;
    }
    if (m_pcSecond) {
        delete m_pcSecond;
        m_pcSecond = 0;
    }
    if (m_pThird) {
        delete m_pThird;
        m_pThird = 0;
    }
}

struct RefReceiver {
    void Receive(NiPointer<NiRefObject> spObject);   // 0x00405840
};

class ReceiverOwner {
public:
    void Pass(NiRefObject* pObject);            // 0x00411dd0
    char m_pad00[0x88];
    RefReceiver m_kReceiver;                    // +0x88
};

void ReceiverOwner::Pass(NiRefObject* pObject) {
    m_kReceiver.Receive(pObject);
}

struct ListItem {
    void Visit(int iValue);                     // 0x00438df0
};

class ListVisitor {
public:
    void VisitAll(int iValue);                  // 0x00434fe0
    char m_pad00[4];
    IteratedList* m_pList;                      // +0x04
};

void ListVisitor::VisitAll(int iValue) {
    if (m_pList) {
        for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
            ((ListItem*)p->m_pData)->Visit(iValue);
        }
    }
}

struct ChainNode {
    int m_iField0;
    ChainNode* m_pNext;                         // +0x04
};

class ChainOwner {
public:
    virtual void Slot00();
    virtual ChainNode* GetChain();              // 0x04
    bool Contains(ChainNode* pNode);            // 0x004113d0
};

bool ChainOwner::Contains(ChainNode* pNode) {
    for (ChainNode* p = GetChain(); p; p = p->m_pNext) {
        if (p == pNode) return true;
    }
    return false;
}

class ThreadWorker {
public:
    virtual void Slot00();
    virtual void Step(int iFirst, int iSecond); // 0x04
    char m_pad04[0x48];
    int m_iState;                               // +0x4C
};

unsigned long __stdcall RunThreadWorker(ThreadWorker* pWorker) {   // 0x004244a0
    while (pWorker->m_iState == 2 || pWorker->m_iState == 3) {
        pWorker->Step(1, 1);
        Sleep(1);
    }
    return 0;
}

class CountingStream {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10();
    virtual void Open();                        // 0x14
    int WriteBytes(const void* pData, int iSize);   // 0x006941a0
    int Write(const void* pData, int iSize);    // 0x00475800
    char m_pad04[0x10];
    void* m_pHandle;                            // +0x14
    char m_pad18[0x110];
    int m_iWritten;                             // +0x128
};

int CountingStream::Write(const void* pData, int iSize) {
    if (!m_pHandle) Open();
    int iCount = WriteBytes(pData, iSize);
    m_iWritten += iCount;
    return iCount;
}

void __cdecl ShowWarning(const char* pcFormat, ...);   // 0x00477400

void ShowTitledWarning(const char* pcText, const char* pcTitle) {   // 0x00476c40
    if (pcTitle) ShowWarning("%s: %s", pcTitle, pcText);
    else ShowWarning(pcText);
}

class GrowingArray {
public:
    int SetAtGrow(int iIndex, int iValue);      // 0x00459e00
    void SetSize(int iSize);                    // 0x00459e70
    void SetAt(int iIndex, int iValue);         // 0x00431180
    char m_pad00[8];
    unsigned int m_uiSize;                      // +0x08
    char m_pad0C[8];
    int m_iGrowBy;                              // +0x14
};

int GrowingArray::SetAtGrow(int iIndex, int iValue) {
    if ((unsigned int)iIndex >= m_uiSize) SetSize(iIndex + m_iGrowBy);
    SetAt(iIndex, iValue);
    return iIndex;
}

class OwningList {
public:
    void DeleteAll();                           // 0x0040f9f0
    char m_pad00[0x338];
    IteratedList* m_pList;                      // +0x338
};

void OwningList::DeleteAll() {
    while (m_pList->m_uiCount) {
        void* pData = m_pList->GetFirst()->m_pData;
        m_pList->RemoveData(pData);
        delete pData;
    }
}

struct OwnedObject { ~OwnedObject(); };         // 0x004934a0

extern OwnedObject* g_pOwnedObject;             // 0x007c9f74
extern void (*g_pfnOwnedObjectHandler)();       // 0x007c29e4
void DefaultOwnedObjectHandler();               // 0x00693f80

void DeleteOwnedObject() {                      // 0x0047a7e0
    if (g_pOwnedObject) {
        delete g_pOwnedObject;
    }
    g_pfnOwnedObjectHandler = DefaultOwnedObjectHandler;
}

struct Attachable;
struct Target;
void __cdecl FinishAttach(Target* pTarget);     // 0x0047c180

class AttachSource {
public:
    void AttachTo(Target* pTarget);             // 0x00410c30
    char m_pad00[0x36C];
    Attachable* m_pAttachable;                  // +0x36C
};

struct Target {
    void Attach(Attachable* pAttachable);       // 0x006c9220
};

void AttachSource::AttachTo(Target* pTarget) {
    if (m_pAttachable) pTarget->Attach(m_pAttachable);
    FinishAttach(pTarget);
}
