// Destructor, constructor and update helpers for a few small classes. Class and
// member names are working names unless a header already has the class.
#include <new>

struct OwnedPart { ~OwnedPart(); };             // 0x0070f720
struct PartChain;
void DeleteChain(PartChain* pChain);            // 0x004c3ae0

class PartSet {
public:
    void Destroy();                             // 0x004edcd0
    char* m_pcName;                             // +0x00
    OwnedPart* m_apParts[3];                    // +0x04
    PartChain* m_pChain;                        // +0x10
};

// NOT MATCHING YET (0x004edcd0): 2 bytes short; the original loop ends with
// `test ebx,ebx; ja` where ours ends with `jne`.
void PartSet::Destroy() {
    operator delete(m_pcName);
    for (unsigned int i = 3; i > 0; i--) {
        delete m_apParts[i - 1];
    }
    DeleteChain(m_pChain);
}

class BaseWindow {
public:
    BaseWindow(int iHandle);                    // 0x006b33a0
    virtual ~BaseWindow();
    char m_pad04[0x2C00];
    int m_iField2C04;                           // +0x2C04
    char m_pad2C08[0x10];
};

class OwnedWindow : public BaseWindow {
public:
    OwnedWindow(int iHandle, void* pOwner);     // 0x00654420
    void* m_pOwner;                             // +0x2C18
    int m_iHandle;                              // +0x2C1C
    int m_iCopy;                                // +0x2C20
};

OwnedWindow::OwnedWindow(int iHandle, void* pOwner) : BaseWindow(iHandle) {
    m_iHandle = iHandle;
    m_pOwner = pOwner;
    m_iCopy = m_iField2C04;
}

struct WornObject {
    void* FindActor();                          // 0x004e50c0
};
struct PlayerView {
    char m_pad00[0x660];
    WornObject* m_pObject;                      // +0x660
};
struct ListVisitor {
    void VisitAll(int iValue);                  // 0x00434fe0
    char m_pad00[0xC];
    bool m_bActive;                             // +0x0C
};
class Game {
public:
    PlayerView* GetPlayer();                    // 0x0040ff20
    char m_pad00[0x2DC];
    ListVisitor* m_pVisitor;                    // +0x2DC
};
extern Game* g_pGameState;                           // 0x007c67dc

struct OwnerTag {
    char m_pad00[0x18];
    int m_iValue;                               // +0x18
};

class BodyPartManager {
public:
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
    void RemoveHairAndNotify();                 // 0x00473100
    OwnerTag* m_pOwner;                         // +0x00
};

void BodyPartManager::RemoveHairAndNotify() {
    RemoveActiveBodyPart(2, 0x19, true, 0);
    if (g_pGameState->m_pVisitor && g_pGameState->m_pVisitor->m_bActive && g_pGameState->GetPlayer()
        && g_pGameState->GetPlayer()->m_pObject->FindActor() != this) {
        g_pGameState->m_pVisitor->VisitAll(m_pOwner->m_iValue);
    }
}

struct DeferredCall {
    int m_iElement;
    void (*m_pfnHandler)();
    int m_iUnused;                              // left unset by the callers below
};
int __cdecl FindMenuElement(unsigned short usID);   // 0x00595370
void DeferredHandler();                         // 0x005d2400
extern unsigned short g_usDeferredMenuID;       // 0x007d3988

struct CallSink {
    void Push(DeferredCall kCall);              // 0x0058e560
    void Remove(DeferredCall kCall);            // 0x0058e7d0
};
struct CallOwner {
    char m_pad00[0x10];
    CallSink* m_pSink;                          // +0x10
};
struct CallGame {
    char m_pad00[0x2E4];
    CallOwner* m_pCalls;                        // +0x2E4
};
extern CallGame* g_pCallGame;                   // 0x007c67dc

bool QueueDeferredCall() {                      // 0x005d2560
    DeferredCall kCall;
    kCall.m_pfnHandler = DeferredHandler;
    kCall.m_iElement = FindMenuElement(g_usDeferredMenuID);
    g_pCallGame->m_pCalls->m_pSink->Push(kCall);
    return true;
}

bool CancelDeferredCall(int iA, int iB, int iC, int iD, int iE) {   // 0x005d25b0
    DeferredCall kCall;
    kCall.m_pfnHandler = DeferredHandler;
    kCall.m_iElement = FindMenuElement(g_usDeferredMenuID);
    g_pCallGame->m_pCalls->m_pSink->Remove(kCall);
    return true;
}
