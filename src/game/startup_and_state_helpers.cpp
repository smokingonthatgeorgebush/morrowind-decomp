// Startup, render-state and small recursive helpers. Class and member names
// are working names unless a header already has the class.
#include <ni/NiRefObject.h>

extern "C" {
__declspec(dllimport) void* __cdecl calloc(unsigned int uiCount, unsigned int uiSize);
__declspec(dllimport) void __cdecl free(void* pBlock);
__declspec(dllimport) int __stdcall DeleteFileA(const char* pcName);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char* pcSection, const char* pcKey,
    int iDefault, const char* pcFile);
}
extern "C" void* __cdecl memset(void* pDest, int iValue, unsigned int uiSize);
#pragma intrinsic(memset)

typedef void (*WarningHandler)(const char* pcText, const char* pcTitle);
void SetWarningHandler(WarningHandler pfnHandler);          // 0x00694450
void ShowTitledWarning(const char* pcText, const char* pcTitle);   // 0x00476c40

extern bool g_bSkipProgramFlows;                // 0x007c8f73
extern char g_acProgramFlowText[260];           // 0x007c8b7c
extern char g_acProgrammerText[260];            // 0x007c8e58
extern char g_acWarningText[260];               // 0x007c8d14

void InitialiseLogs() {                         // 0x00476c70
    SetWarningHandler(ShowTitledWarning);
    DeleteFileA("Warnings.txt");
    DeleteFileA("ProgramFlow.txt");
    DeleteFileA("ProgrammerOutput.txt");
    g_bSkipProgramFlows = GetPrivateProfileIntA("General", "SkipProgramFlows", 0, ".\\Morrowind.ini") != 0;
    memset(g_acProgramFlowText, 0, sizeof(g_acProgramFlowText));
    memset(g_acProgrammerText, 0, sizeof(g_acProgrammerText));
    memset(g_acWarningText, 0, sizeof(g_acWarningText));
}

struct D3DDevice;
struct D3DDeviceVtbl {
    void* m_apSlots00[63];
    long (__stdcall* SetTextureStageState)(D3DDevice*, int, int, unsigned long);   // 0xFC
};
struct D3DDevice { D3DDeviceVtbl* m_pVtbl; };

class FilterSetter {
public:
    void SetFilters();                          // 0x00653ca0
    char m_pad00[0x214];
    D3DDevice* m_pDevice;                       // +0x214
};

void FilterSetter::SetFilters() {
    for (int i = 0; i < 4; i++) {
        m_pDevice->m_pVtbl->SetTextureStageState(m_pDevice, i, 0x10, 2);
        m_pDevice->m_pVtbl->SetTextureStageState(m_pDevice, i, 0x11, 2);
        m_pDevice->m_pVtbl->SetTextureStageState(m_pDevice, i, 0x12, 0);
    }
}

struct DeviceThing;
struct DeviceThingVtbl {
    void* m_apSlots00[2];
    unsigned long (__stdcall* Release)(DeviceThing*);   // 0x08
    void* m_apSlots0C[5];
    long (__stdcall* Unacquire)(DeviceThing*);          // 0x20
};
struct DeviceThing { DeviceThingVtbl* m_pVtbl; };

class InputDevices {
public:
    void ReleaseAll();                          // 0x004063c0
    void* m_pField00;
    DeviceThing* m_pInput;                      // +0x04
    DeviceThing* m_apSticks[8];                 // +0x08
    DeviceThing* m_pKeyboard;                   // +0x28
    DeviceThing* m_pMouse;                      // +0x2C
    char m_pad30[0x18C0];
    int m_iStickCount;                          // +0x18F0
};

void InputDevices::ReleaseAll() {
    for (int i = 0; i < m_iStickCount; i++) {
        m_apSticks[i]->m_pVtbl->Unacquire(m_apSticks[i]);
        m_apSticks[i]->m_pVtbl->Release(m_apSticks[i]);
    }
    if (m_pKeyboard) {
        m_pKeyboard->m_pVtbl->Unacquire(m_pKeyboard);
        m_pKeyboard->m_pVtbl->Release(m_pKeyboard);
    }
    if (m_pMouse) {
        m_pMouse->m_pVtbl->Unacquire(m_pMouse);
        m_pMouse->m_pVtbl->Release(m_pMouse);
    }
    m_pInput->m_pVtbl->Release(m_pInput);
}

class CountedWriter {
public:
    int WriteRaw(const void* pData, int iSize); // 0x006942c0
    int Write(const void* pData, int iSize);    // 0x00475830
    char m_pad00[0x128];
    int m_iWritten;                             // +0x128
};

int CountedWriter::Write(const void* pData, int iSize) {
    int iCount = WriteRaw(pData, iSize);
    m_iWritten += iCount;
    return iCount;
}

struct CountedPair {
    void* m_pItem;
    CountedPair* m_pNext;                       // +0x04
    int Count();                                // 0x004534a0
};

int CountedPair::Count() {
    int iCount = m_pItem != 0;
    if (m_pNext) iCount += m_pNext->Count();
    return iCount;
}

class SampleObject;
class SampleSlots {
public:
    void Set(class SampleObject* pObject);      // 0x0042dc80
    char m_pad00[8];
    NiPointer<NiRefObject> m_aspSlots[12];      // +0x08
};

class SampleObject : public NiRefObject {
public:
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual int GetSlot();                      // 0x2C
};

void SampleSlots::Set(SampleObject* pObject) {
    if (pObject && pObject->GetSlot() < 12) {
        m_aspSlots[pObject->GetSlot()] = pObject;
    }
}

class SampleBuffer {
public:
    void Resize(unsigned short usCount);        // 0x00657d10
    char m_pad00[0x10];
    void* m_pData;                              // +0x10
    unsigned short m_usCount;                   // +0x14
};
void __cdecl ReportAllocationFailure(const char* pcName);   // 0x00657d80
extern const char g_acSampleBufferName[];       // 0x007be798

void SampleBuffer::Resize(unsigned short usCount) {
    m_usCount = 0;
    if (m_pData) {
        free(m_pData);
        m_pData = 0;
    }
    if (usCount > 0) {
        m_pData = calloc(usCount, 2);
        if (!m_pData) ReportAllocationFailure(g_acSampleBufferName);
    } else {
        m_pData = 0;
    }
    m_usCount = usCount;
}

struct PlayerState {
    bool IsBusy();                              // 0x005567d0
    bool IsResting();                           // 0x00527580
    char m_pad00[0x348];
    int m_iTimer;                               // +0x348
};
struct MainState {
    PlayerState* GetPlayer();                   // 0x0040ff20
    char m_pad00[0xE0];
    bool m_bFlagE0;                             // +0xE0
    bool m_bFlagE1;                             // +0xE1
    char m_padE2[4];
    bool m_bQuickStart;                         // +0xE6
};
extern MainState* g_pMain;                      // 0x007c67dc
extern void* g_apPendingEffects[4];             // 0x007d5598
void __cdecl DeletePendingEffect(void* pEffect);   // 0x006085c0

void ClearPendingEffects() {                    // 0x00608b30
    if (!g_pMain->GetPlayer()->IsBusy() && g_pMain->GetPlayer()->m_iTimer <= 0 && g_pMain->GetPlayer()->IsResting()) {
        for (int i = 0; i < 4; i++) {
            if (g_apPendingEffects[i]) {
                DeletePendingEffect(g_apPendingEffects[i]);
                g_apPendingEffects[i] = 0;
            }
        }
    }
}

struct ScaledItem {
    char m_pad00[0x34];
    float m_fValue;                             // +0x34
};

class SliderBank {
public:
    void ResetValues();                         // 0x0040e8a0
    char m_pad00[0xA8];
    ScaledItem* m_apItems[8];                   // +0xA8
};

void SliderBank::ResetValues() {
    m_apItems[0]->m_fValue = 12.0f;
    m_apItems[1]->m_fValue = 427.0f;
    m_apItems[2]->m_fValue = 7.0f;
    m_apItems[3]->m_fValue = 17.0f;
    m_apItems[4]->m_fValue = 1.0f;
    m_apItems[5]->m_fValue = 30.0f;
    m_apItems[6]->m_fValue = 0.0f;
    m_apItems[7]->m_fValue = 1.0f;
    g_pMain->m_bFlagE1 = false;
    g_pMain->m_bFlagE0 = false;
}

class BodyPartManager {
public:
    ~BodyPartManager();                         // 0x00472b40
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
};

BodyPartManager::~BodyPartManager() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 27; j++) RemoveActiveBodyPart(i, j, true, 0);
    }
}
