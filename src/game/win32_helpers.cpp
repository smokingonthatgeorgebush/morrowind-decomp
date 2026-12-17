// Small helpers around the C library, Win32 and the Direct3D device. Class and
// member names are working names unless a header already has the class.
#include <new>
#include <ni/NiRefObject.h>

extern "C" {
__declspec(dllimport) void* __cdecl calloc(unsigned int uiCount, unsigned int uiSize);
__declspec(dllimport) void __cdecl free(void* pBlock);
__declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);
__declspec(dllimport) int __stdcall DeleteFileA(const char* pcName);
__declspec(dllimport) void* __stdcall CreateFileA(const char* pcName, unsigned long uiAccess, unsigned long uiShare,
    void* pSecurity, unsigned long uiCreation, unsigned long uiFlags, void* hTemplate);
__declspec(dllimport) unsigned long __stdcall GetFileSize(void* hFile, unsigned long* puiHigh);
__declspec(dllimport) int __stdcall CloseHandle(void* hObject);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char* pcSection, const char* pcKey,
    const char* pcValue, const char* pcFile);
__declspec(dllimport) long __stdcall SendMessageA(void* hWnd, unsigned int uiMessage, unsigned int wParam, long lParam);
__declspec(dllimport) int __stdcall DestroyWindow(void* hWnd);
__declspec(dllimport) int __stdcall ImageList_Destroy(void* hImageList);
}

struct ScratchBuffers {
    char* Get();                                // 0x004d51b0
    char* GetForThread();                       // 0x004d5220
    char m_pad00[0x400];
    char m_acShared[0x1400];                    // +0x400
    char m_acMain[1];                           // +0x1800
};
extern ScratchBuffers g_kScratchBuffers;        // 0x007cb478

struct ThreadInfo {
    char m_pad00[0xB4FC];
    unsigned long m_uiThreadId;                 // +0xB4FC
};
extern ThreadInfo* g_pDataHandler;              // 0x007c67e0

// NOT MATCHING YET (0x004d5220): tried an && condition, a ternary, a local
// pointer and two early returns; all are 46 to 56 bytes against 52.
char* ScratchBuffers::GetForThread() {
    if (!g_pDataHandler) return m_acShared;
    if (GetCurrentThreadId() != g_pDataHandler->m_uiThreadId) return m_acShared;
    return m_acMain;
}

struct MessageLog {
    MessageLog();                               // 0x00414f60
    bool m_bDirty;                              // +0x00
    char* m_pcText;                             // +0x04
    int m_iSize;                                // +0x08
};

MessageLog::MessageLog() {
    m_bDirty = false;
    m_iSize = 0x400;
    m_pcText = (char*)calloc(1, 0x400);
    DeleteFileA("Journal.htm");
}

void DeleteEmptyWarningsFile() {                // 0x00476dd0
    void* hFile = CreateFileA("Warnings.txt", 0x80000000, 1, 0, 3, 0x80, 0);
    if (hFile) {
        unsigned long uiSize = GetFileSize(hFile, 0);
        CloseHandle(hFile);
        if (uiSize == 0x46) DeleteFileA("Warnings.txt");
    }
}

class TreeWindow {
public:
    void Destroy();                             // 0x0047f830
    char m_pad00[8];
    void* m_hParent;                            // +0x08
    void* m_hTree;                              // +0x0C
    int m_iField10;
    void* m_hImages;                            // +0x14
    int m_iField18;
    void* m_pItems;                             // +0x1C
};

void TreeWindow::Destroy() {
    operator delete(m_pItems);
    SendMessageA(m_hTree, 0x1101, 0, 0xFFFF0000);
    ImageList_Destroy(m_hImages);
    DestroyWindow(m_hTree);
    DestroyWindow(m_hParent);
}

struct GameOptions {
    void SetSubtitles(unsigned char bShow);     // 0x00411970
    char m_pad00[0x344];
    unsigned char m_bSubtitles;                 // +0x344
};

void GameOptions::SetSubtitles(unsigned char bShow) {
    char* pcValue = g_kScratchBuffers.Get();
    m_bSubtitles = bShow;
    sprintf(pcValue, "%d", bShow);
    WritePrivateProfileStringA("General", "Subtitles", pcValue, ".\\Morrowind.ini");
}

struct MusicPlayer {
    void Play(const char* pcPath, int iLoop, float fVolume);   // 0x00403ac0
};
struct Game {
    char m_pad00[0x34];
    MusicPlayer* m_pMusic;                      // +0x34
};
extern Game* g_pGame;                           // 0x007c67dc

void PlayMusicFile(const char* pcName) {   // 0x0045c930
    char* pcPath = g_kScratchBuffers.Get();
    sprintf(pcPath, "data files/music/%s", pcName);
    g_pGame->m_pMusic->Play(pcPath, 0, 1.0f);
}

struct D3DDevice;
struct D3DDeviceVtbl {
    void* m_apSlots00[31];
    long (__stdcall* SetRenderTarget)(D3DDevice*, void*, void*);   // 0x7C
};
struct D3DDevice { D3DDeviceVtbl* m_pVtbl; };

class TargetSwitcher {
public:
    void UseBackBuffer();                       // 0x00651cf0
    void UseSavedTarget();                      // 0x00651d10
    char m_pad00[0x214];
    D3DDevice* m_pDevice;                       // +0x214
    char m_pad218[0x70];
    void* m_pSavedColor;                        // +0x288
    void* m_pSavedDepth;                        // +0x28C
    char m_pad290[0x10];
    void* m_apBackBuffers[5];                   // +0x2A0
    int m_iBackBuffer;                          // +0x2B4
};

void TargetSwitcher::UseBackBuffer() {
    m_pDevice->m_pVtbl->SetRenderTarget(m_pDevice, m_apBackBuffers[m_iBackBuffer], 0);
}

void TargetSwitcher::UseSavedTarget() {
    m_pDevice->m_pVtbl->SetRenderTarget(m_pDevice, m_pSavedColor, m_pSavedDepth);
}

class SampleBuffers {
public:
    void Release();                             // 0x00657cc0
    void* m_pVtbl;
    bool m_bLocked;                             // +0x04
    char m_pad05[3];
    void* m_pFirst;                             // +0x08
    unsigned short m_usFirstCount;              // +0x0C
    char m_pad0E[2];
    void* m_pSecond;                            // +0x10
    unsigned short m_usSecondCount;             // +0x14
    char m_pad16[2];
    int m_iKind;                                // +0x18
};

void SampleBuffers::Release() {
    if (m_pFirst) free(m_pFirst);
    if (m_pSecond) free(m_pSecond);
    m_pFirst = 0;
    m_pSecond = 0;
    m_usFirstCount = 0;
    m_usSecondCount = 0;
    m_bLocked = false;
    m_iKind = 4;
}

void __cdecl ForwardWithState(int iFirst, int iSecond, int iState, int iOther, int iThird);   // 0x004d2c20

class StateForwarder {
public:
    void Forward(int iFirst, int iSecond, int iThird);   // 0x004d2bf0
    char m_pad00[0x64];
    int m_iState;                               // +0x64
    char m_pad68[4];
    int m_iOther;                               // +0x6C
};

void StateForwarder::Forward(int iFirst, int iSecond, int iThird) {
    ForwardWithState(iFirst, iSecond, m_iState, m_iOther, iThird);
}

struct PackedSettings {
    void Set(const PackedSettings& kOther);     // 0x00539ce0
    int m_iField0;
    char m_cField4;
    short m_sField6;
    char m_cField8;
    char m_cField9;
    short m_sFieldA;
    short m_sFieldC;
    char m_cFieldE;
};

void PackedSettings::Set(const PackedSettings& kOther) {
    m_iField0 = kOther.m_iField0;
    m_cField4 = kOther.m_cField4;
    m_sField6 = kOther.m_sField6;
    m_cField8 = kOther.m_cField8;
    m_cField9 = kOther.m_cField9;
    m_sFieldA = kOther.m_sFieldA;
    m_sFieldC = kOther.m_sFieldC;
    m_cFieldE = kOther.m_cFieldE;
}

struct NodeSource {
    void* Detach();                             // 0x006e9910
};
void __cdecl ReleaseDetached(void* pNode);      // 0x0048e960

class DetachHelper {
public:
    void* DetachAndRelease(NodeSource* pSource);   // 0x0048e930
};

void* DetachHelper::DetachAndRelease(NodeSource* pSource) {
    void* pNode = 0;
    if (pSource) {
        pNode = pSource->Detach();
        ReleaseDetached(pNode);
    }
    return pNode;
}

struct SharedReceiver {
    void Receive(NiPointer<NiRefObject> spObject);   // 0x00413910
};

class SharedReceiverOwner {
public:
    void Pass(NiRefObject* pObject);            // 0x00430610
    char m_pad00[0x88];
    SharedReceiver m_kReceiver;                 // +0x88
};

void SharedReceiverOwner::Pass(NiRefObject* pObject) {
    m_kReceiver.Receive(pObject);
}

struct LoadedFile {
    void Init(const char* pcName);              // 0x00427800
    bool Load();                                // 0x004278c0
    LoadedFile(const char* pcName);             // 0x00427780
    void* m_pField00;
    void* m_pBuffer;                            // +0x04
    int m_iField08;
    int m_iField0C;
    int m_iField10;
    int m_iField14;
    bool m_bLoaded;                             // +0x18
};

LoadedFile::LoadedFile(const char* pcName) {
    Init(pcName);
    m_iField14 = 0;
    m_iField10 = 0;
    m_pBuffer = operator new(0xD0);
    if (Load()) m_bLoaded = true;
    else m_bLoaded = false;
}
