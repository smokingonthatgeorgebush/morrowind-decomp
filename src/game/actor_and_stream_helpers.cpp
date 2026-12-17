// A locked stream and a few scene and actor helpers. Class and member names are working names unless a header already
// has the class.
#include <game/critical_section.h>

class StreamTarget {
public:
    virtual void V00(); virtual void V01();
    virtual int Read(void* pData, int iSize);   // 0x08
    virtual void V03();
    virtual void Seek(int iPosition, int iOrigin);   // 0x10
    virtual void Flush();                       // 0x14
    int GetPosition();                          // 0x00475850
    char m_pad04[0x1D];
    char m_szName[1];                           // +0x21: passed as the lock's owner name
};

class LockedStream {
public:
    int Read(void* pData, int iSize);           // 0x00494250
    void SetPosition(int iOffset, int iOrigin); // 0x004942d0
    char m_pad00[0x130];
    CriticalSection* m_pLock;                   // +0x130
    StreamTarget* m_pTarget;                    // +0x134
    int m_iStart;                               // +0x138
    int m_iSize;                                // +0x13C
    int m_iPosition;                            // +0x140
};
extern const char g_acStreamLockName[];         // 0x00791bac

int LockedStream::Read(void* pData, int iSize) {
    m_pLock->Enter(m_pTarget->m_szName);
    if (m_pTarget->GetPosition() != m_iStart + m_iPosition) m_pTarget->Seek(m_iStart + m_iPosition, 0);
    int iRead = m_pTarget->Read(pData, iSize);
    m_iPosition += iRead;
    m_pLock->Leave();
    return iRead;
}

void LockedStream::SetPosition(int iOffset, int iOrigin) {
    m_pLock->Enter(g_acStreamLockName);
    m_pTarget->Flush();
    if (iOrigin == 1) {
        m_iPosition += iOffset;
    } else if (iOrigin == 2) {
        m_iPosition = m_iSize + iOffset;
    } else {
        m_iPosition = iOffset;
    }
    m_pLock->Leave();
}

struct AnimatedSlot {
    bool IsBusy();                              // 0x00510b80
    void Stop();                                // 0x00510bc0
};
struct SlotHost {
    char m_pad00[0x14];
    void* m_pTarget;                            // +0x14
    void Halt();                                // 0x00562510
};
struct SlotRegistry {
    void Return(AnimatedSlot* pSlot, void* pTarget);   // 0x0048c0d0
};
extern SlotRegistry* g_pSlotRegistry;           // 0x007c67e0

class SlotUser {
public:
    void ReleaseSlots();                        // 0x00516d00
    char m_pad00[0x9C];
    SlotHost* m_pHost;                          // +0x9C
    char m_padA0[0x14];
    int m_iState;                               // +0xB4
    char m_padB8[0x4C];
    AnimatedSlot* m_apSlots[8];                 // +0x104
};

void SlotUser::ReleaseSlots() {
    if (m_pHost && m_pHost->m_pTarget) m_pHost->Halt();
    for (int i = 0; i < 8; i++) {
        if (m_apSlots[i]) {
            if (m_apSlots[i]->IsBusy()) m_apSlots[i]->Stop();
            g_pSlotRegistry->Return(m_apSlots[i], m_pHost->m_pTarget);
        }
        m_apSlots[i] = 0;
    }
    m_pHost = 0;
    if (m_iState == 1) m_iState = 7;
}

struct KeyNode {
    KeyNode* m_pNext;                           // +0x00
    int m_iField04;
    int m_iKey;                                 // +0x08
    unsigned char m_ucKind;                     // +0x0C
};
struct KeyCursor {
    KeyNode* m_pNode;
    KeyCursor(KeyNode* pNode) : m_pNode(pNode) {}
};

class KeySource {
public:
    KeyCursor Find(int iKey, unsigned char ucKind);   // 0x0055ca30
    int m_iField00;
    KeyNode* m_pHead;                           // +0x04: sentinel
    int m_iCount;                               // +0x08
};

KeyCursor KeySource::Find(int iKey, unsigned char ucKind) {
    if (!m_iCount) return m_pHead;
    KeyNode* p;
    for (p = m_pHead->m_pNext; p != m_pHead; p = p->m_pNext) {
        if (p->m_iKey == iKey && p->m_ucKind == ucKind) return p;
    }
    return m_pHead;
}

class SceneModel {
public:
    virtual void V00();
};
bool __cdecl VisitChild(SceneModel* pChild, int iFirst, int iSecond, int iThird);   // 0x0053af90
class SearchNode {
public:
    bool Overlaps(int iFirst, int iSecond, int iFlags);   // 0x006eb930
    char m_pad00[0x94];
    SearchNode** m_apChildren;                  // +0x94
    int m_iField98;
    unsigned int m_uiFilled;                    // +0x9C
    SearchNode* GetAt(unsigned int i) { return m_uiFilled <= i ? 0 : m_apChildren[i]; }
};

bool SearchTree(SearchNode* pNode, int iFirst, int iSecond, int iThird) {   // 0x0053b190
    if (pNode && pNode->Overlaps(iFirst, iSecond, 0)) {
        int i = pNode->m_uiFilled;
        while (i--) {
            if (VisitChild((SceneModel*)pNode->GetAt(i), iFirst, iSecond, iThird)) return true;
        }
    }
    return false;
}

struct DebugOptions {
    char m_pad00[0x24];
    unsigned char m_ucFlags;                    // +0x24
};
struct LinkGame {
    char m_pad00[0x2E4];
    DebugOptions* m_pDebug;                     // +0x2E4
};
extern LinkGame* g_pLinkGame;                   // 0x007c67dc
struct TypeHolder {
    char m_pad00[4];
    int m_iType;                                // +0x04
};
struct LinkReference {
    char m_pad00[0x10];
    void* m_pLinks;                             // +0x10
    char m_pad14[0x14];
    TypeHolder* m_pBase;                        // +0x28
};
void __cdecl LinkNodes(void* pFirst, void* pSecond, int iThird, unsigned char ucFlags, int iZero, int iFourth);   // 0x004d2f40

class WalkKind {
public:
    int Get();                                  // 0x004ee8b0
};

void LinkIfAllowed(void* pNode, LinkReference* pReference, int iThird, unsigned char ucFlags, int iFourth) {   // 0x004d32f0
    if (!pNode || !pReference) return;
    if (g_pLinkGame->m_pDebug && (g_pLinkGame->m_pDebug->m_ucFlags & 2)) return;
    void* pLinks = pReference->m_pLinks;
    if (!pLinks) return;
    if (!(ucFlags & 1)) {
        int iType = ((WalkKind*)&pReference->m_pBase->m_iType)->Get();
        if (iType == 'AERC' || iType == '_CPN') return;
    }
    LinkNodes(pNode, pLinks, iThird, ucFlags, 0, iFourth);
}

class ActorAnimator {
public:
    void Reset(int iValue);                     // 0x00524c40
};
struct CameraControl {
    void Refresh();                             // 0x00542e60
};
struct ActorWorld {
    void Simulate();                            // 0x00563ce0
};
struct ActorGame {
    char m_pad00[0x5C];
    ActorWorld* m_pWorld;                       // +0x5C
};
extern ActorGame* g_pActorGame;                 // 0x007c67dc

class PlayerMover {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void SetActive(int iValue);         // 0x78
    void MoveTo(int iValue);                    // 0x00568700
    char m_pad04[0x240];
    CameraControl* m_pCamera;                   // +0x244
};

void PlayerMover::MoveTo(int iValue) {
    SetActive(1);
    ((ActorAnimator*)this)->Reset(iValue);
    m_pCamera->Refresh();
    if (g_pActorGame && g_pActorGame->m_pWorld && this) g_pActorGame->m_pWorld->Simulate();
}

struct SavedRecordFile {
    void Write(unsigned int uiTag, const void* pData, int iSize);   // 0x004b6ba0
};
struct SavedBlock { unsigned char m_ucFlags; int m_aiValues[3]; };
class SavedObject {
public:
    void Save(SavedRecordFile* pFile);          // 0x00576a50
    char m_pad00[0x14];
    unsigned char m_ucFlags;                    // +0x14
    char m_pad15[0x13];
    int m_iFirst;
    int m_iSecond;
    int m_iThird;
};
void __cdecl SaveRest(SavedRecordFile* pFile, SavedObject* pObject);   // 0x00576aa0

void SavedObject::Save(SavedRecordFile* pFile) {
    SavedBlock kBlock;
    kBlock.m_ucFlags = m_ucFlags;
    kBlock.m_aiValues[0] = m_iFirst;
    kBlock.m_aiValues[1] = m_iSecond;
    kBlock.m_aiValues[2] = m_iThird;
    pFile->Write('TDRP', &kBlock, sizeof(kBlock));
    SaveRest(pFile, this);
}

struct EquippedItem {
    int m_iField00;
    int m_iType;                                // +0x04
};

class BodyPartManager {
public:
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
    void SetCarriedLight(EquippedItem* pItem);  // 0x00473930
    char m_pad00[0x97C];
    EquippedItem* m_pLight;                     // +0x97C
    EquippedItem* m_pShownLight;                // +0x980
};

void BodyPartManager::SetCarriedLight(EquippedItem* pItem) {
    if (pItem && ((WalkKind*)&pItem->m_iType)->Get() == 'HGIL') {
        RemoveActiveBodyPart(2, 10, true, 0);
        m_pLight = pItem;
        m_pShownLight = pItem;
    }
}

class PointerArray {
public:
    void SetSize(unsigned int uiSize);          // 0x0047c5a0
    void* m_pVtbl;
    void** m_ppItems;                           // +0x04
    unsigned int m_uiAllocated;                 // +0x08
    unsigned int m_uiUsed;                      // +0x0C
    unsigned int m_uiFilled;                    // +0x10
};

void PointerArray::SetSize(unsigned int uiSize) {
    if (uiSize == m_uiAllocated) return;
    if (uiSize < m_uiUsed) {
        for (unsigned int i = uiSize; i < m_uiUsed; i++) {
            if (m_ppItems[i]) {
                m_ppItems[i] = 0;
                m_uiFilled--;
            }
        }
        m_uiUsed = uiSize;
    }
    void** ppOld = m_ppItems;
    m_uiAllocated = uiSize;
    m_ppItems = (void**)operator new(uiSize * sizeof(void*));
    for (unsigned int j = 0; j < m_uiUsed; j++) m_ppItems[j] = ppOld[j];
    operator delete(ppOld);
}
