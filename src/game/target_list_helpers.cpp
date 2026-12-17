// A list of target trackers, two scene-graph walks and a few related helpers.
// Class and member names are working names unless a header already has the
// class.
#include <game/iterated_list.h>
#include <ni/NiRefObject.h>

extern "C" void* __cdecl memset(void* pDest, int iValue, unsigned int uiSize);
#pragma intrinsic(memset)

struct SubEntry {
    char m_pad00[0x24];
    bool m_bMarked;                             // +0x24
};

class Tracker {
public:
    ~Tracker();                                 // 0x00438370
    NiPointer<NiRefObject> GetTarget();         // 0x00439790
    char m_pad00[8];
    IteratedList* m_pEntries;                   // +0x08
    int m_iGroup;                               // +0x0C
    char m_pad10[0x11];
    bool m_bMarked;                             // +0x21
};

struct TrackerGame {
    char m_pad00[0x58];
    struct { char m_pad00[0xAC]; int m_iValue; }* m_pState;   // +0x58
};
extern TrackerGame* g_pTrackerGame;             // 0x007c67dc

class TrackerSet {
public:
    Tracker* Find(NiRefObject* pTarget);        // 0x00435020
    void Remove(NiRefObject* pTarget);          // 0x00434f60
    void Unmark();                              // 0x004350a0
    void Refresh(int iFirst, int iSecond, int iThird);   // 0x00435de0
    void* m_pField00;
    IteratedList* m_pList;                      // +0x04
    char m_pad08[8];
    int m_iCurrent;                             // +0x10
    char m_pad14[0x58];
    bool m_bDirty;                              // +0x6C
};

Tracker* TrackerSet::Find(NiRefObject* pTarget) {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        Tracker* pTracker = (Tracker*)p->m_pData;
        if (pTracker) {
            bool bFound = pTracker->GetTarget().m_pObject == pTarget;
            if (bFound) return (Tracker*)p->m_pData;
        }
    }
    return 0;
}

void TrackerSet::Remove(NiRefObject* pTarget) {
    if (pTarget) {
        Tracker* pTracker = Find(pTarget);
        if (pTracker) {
            m_pList->RemoveData(pTracker);
            delete pTracker;
        }
    } else if (m_pList->m_uiCount > 0) {
        for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
            m_pList->RemoveNode(p);
            Tracker* pTracker = (Tracker*)p->m_pData;
            delete pTracker;
        }
    }
}

void TrackerSet::Unmark() {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        Tracker* pTracker = (Tracker*)p->m_pData;
        if (pTracker) {
            pTracker->m_bMarked = false;
            Tracker* pAgain = (Tracker*)p->m_pData;
            for (IteratedList::Node* q = pAgain->m_pEntries->GetFirst(); q; q = pAgain->m_pEntries->GetNext()) {
                SubEntry* pEntry = (SubEntry*)q->m_pData;
                if (pEntry) pEntry->m_bMarked = false;
            }
        }
    }
    Refresh(m_iCurrent, g_pTrackerGame->m_pState->m_iValue, 0);
    m_bDirty = false;
}

class TrackerCursor {
public:
    int NextGroup(bool bRestart);               // 0x00438f40
    IteratedList::Node* m_pNode;                // +0x00
    void* m_pField04;
    IteratedList* m_pList;                      // +0x08
};

int TrackerCursor::NextGroup(bool bRestart) {
    int iGroup;
    if (bRestart) {
        m_pNode = m_pList->GetFirst();
        iGroup = 0;
    } else {
        m_pList->m_pCursor = m_pNode;
        if (!m_pNode) return 0;
        iGroup = ((Tracker*)m_pNode->m_pData)->m_iGroup;
        m_pNode = m_pList->GetNext();
    }
    while (m_pNode) {
        if (((Tracker*)m_pNode->m_pData)->m_iGroup != iGroup) return ((Tracker*)m_pNode->m_pData)->m_iGroup;
        m_pNode = m_pList->GetNext();
    }
    m_pNode = 0;
    return 0;
}

struct WalkRTTI {
    const char* m_pcName;
    const WalkRTTI* m_pBase;                    // +0x04
};
extern const WalkRTTI g_kNodeRTTI;              // 0x007ddeb8

class WalkObject {
public:
    virtual void V00();
    virtual const WalkRTTI* GetRTTI();          // 0x04
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06();
    virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void SetFlag(int iValue);           // 0x58

    bool IsNode() {
        for (const WalkRTTI* p = GetRTTI(); p; p = p->m_pBase) {
            if (p == &g_kNodeRTTI) return true;
        }
        return false;
    }
};

class WalkNode : public WalkObject {
public:
    char m_pad04[0x90];
    WalkObject** m_apChildren;                  // +0x94
    int m_iField98;
    unsigned int m_uiFilled;                    // +0x9C
    int m_iChildCount;                          // +0xA0
    WalkObject* GetAt(int i) { return m_uiFilled <= (unsigned int)i ? 0 : m_apChildren[i]; }
};

static inline WalkNode* AsNode(WalkObject* pObject) {
    return (WalkNode*)(pObject->IsNode() ? pObject : 0);
}

#pragma auto_inline(off)
// NOT MATCHING YET (0x00405600): 118 bytes against 120; the original tests the
// cast result again after masking it. Tried casts through helpers and locals.
void SetFlagRecursive(WalkObject* pObject, int iValue) {   // 0x00405600
    if (pObject) {
        pObject->SetFlag(iValue);
        WalkNode* pNode = AsNode(pObject);
        if (pNode) {
            int iCount = pNode->m_iChildCount;
            for (int i = 0; i < iCount; i++) SetFlagRecursive(pNode->GetAt(i), iValue);
        }
    }
}

#pragma auto_inline(on)

void SetFlagOnAll(WalkObject* pObject) {        // 0x00405680
    if (pObject) {
        pObject->SetFlag(1);
        WalkNode* pNode = AsNode(pObject);
        if (pNode) {
            int iCount = pNode->m_iChildCount;
            for (int i = 0; i < iCount; i++) SetFlagRecursive(pNode->GetAt(i), 1);
        }
    }
}

struct SlotPair { int m_iFirst; int m_iSecond; };
struct SlotTable {
    char m_pad00[0x5C];
    SlotPair m_akPairs[5];                      // +0x5C
};
class SlotOwner {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual SlotTable* GetTable();              // 0x64
};
struct SlotPlayer {
    char m_pad00[0x560];
    SlotOwner* m_pOwner;                        // +0x560
};
struct SlotGame {
    SlotPlayer* GetPlayer();                    // 0x0040ff20
};
extern SlotGame* g_pSlotGame;                   // 0x007c67dc
extern int g_aiFreeSlotsFirst[27];              // 0x007d6a08
extern int g_aiFreeSlotsSecond[27];             // 0x007d7098

// NOT MATCHING YET (0x006265c0): the original walks the pairs with a pointer at
// +0x5C and its twin 0x0062cdf0 does the same; indexed, copied, reference and
// int-pointer loops all differ.
static inline void CollectFreeSlots(int* piOut) {
    SlotTable* pTable = g_pSlotGame->GetPlayer()->m_pOwner->GetTable();
    bool abFree[27];
    memset(abFree, 1, sizeof(abFree));
    SlotPair* pPair = pTable->m_akPairs;
    for (int i = 0; i < 5; i++, pPair++) {
        abFree[pPair->m_iFirst] = false;
        abFree[pPair->m_iSecond] = false;
    }
    for (int j = 0; j < 27; j++) {
        if (abFree[j]) *piOut++ = j;
    }
}

void CollectFirstFreeSlots() {                  // 0x006265c0
    CollectFreeSlots(g_aiFreeSlotsFirst);
}

void CollectSecondFreeSlots() {                 // 0x0062cdf0
    CollectFreeSlots(g_aiFreeSlotsSecond);
}

struct ChainData {
    ~ChainData();                               // 0x0040a880
    int m_iField0;
    ChainData* m_pNext;                         // +0x04
};

class ChainHolder {
public:
    void Clear();                               // 0x004534c0
    NiPointer<NiRefObject> m_spObject;          // +0x00
    ChainData* m_pHead;                         // +0x04
};

void ChainHolder::Clear() {
    if (m_pHead) {
        do {
            ChainData* pNext = m_pHead->m_pNext;
            delete m_pHead;
            m_pHead = pNext;
        } while (m_pHead);
    }
    m_spObject = 0;
}

struct RestPlayer;
struct RestReference {
    void* GetMobile();                          // 0x004e5750
};
struct RestGame {
    void* GetPlayer();                          // 0x0040ff20
};
struct RestSettings {
    const char* GetSettingText(int iID);        // 0x0040f930
};
extern RestSettings* g_pRestSettings;           // 0x007c67dc
extern RestGame* g_pRestGame;                   // 0x007c67dc
bool __cdecl CanEndWaterWalking(void* pMobile); // 0x00466a60
void* __cdecl ShowMessage(const char* pcText, const char* pcButton, bool bFlag);   // 0x005f90c0

bool CheckWaterWalkingEnd(int iFirst, RestReference** ppReference) {   // 0x00466a10
    void* pMobile = (*ppReference)->GetMobile();
    bool bCan = CanEndWaterWalking(pMobile);
    if (bCan && pMobile == g_pRestGame->GetPlayer()) {
        ShowMessage(g_pRestSettings->GetSettingText(0x5DA), 0, true);
    }
    return bCan;
}
