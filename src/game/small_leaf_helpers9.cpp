// List-walking helpers on classes that are not identified yet; class and member names are
// working names.
#include <game/iterated_list.h>

struct KeyedEntry48 {
    char m_pad00[0x48];
    int m_iValue;                               // +0x48
};

struct KeyedRecord {
    KeyedEntry48* m_pEntry;                     // +0x00
    int m_iKey;                                 // +0x04
};

struct KeyedListOwnerA {
    char m_pad00[0x338];
    IteratedList* m_pList;                      // +0x338
    int FindValue(int iKey);                    // 0x0040fa30
};

int KeyedListOwnerA::FindValue(int iKey) {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        KeyedRecord* pRecord = (KeyedRecord*)p->m_pData;
        if (pRecord->m_iKey == iKey) {
            if (pRecord->m_pEntry) return pRecord->m_pEntry->m_iValue;
            break;
        }
    }
    return -1;
}

struct TaggedEntry {
    int m_iUnused;                              // +0x00
    int m_iTag;                                 // +0x04
    int m_iTarget;                              // +0x08
};

struct KeyedListOwnerB {
    char m_pad00[0x340];
    IteratedList* m_pList;                      // +0x340
    void RemoveByTarget(int iTarget);           // 0x00410740
};

void KeyedListOwnerB::RemoveByTarget(int iTarget) {
    if (!iTarget) return;
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        TaggedEntry* pEntry = (TaggedEntry*)p->m_pData;
        if (pEntry->m_iTarget == iTarget) {
            m_pList->RemoveData(pEntry);
            delete pEntry;
        }
    }
}

struct LinkOwner {
    char m_pad00[0xC];
    IteratedList* m_pLinks;                     // +0x0C
    void Link(LinkOwner* pOther, bool bSecond); // 0x004f3140
};

void LinkOwner::Link(LinkOwner* pOther, bool bSecond) {
    for (IteratedList::Node* p = m_pLinks->GetFirst(); p; p = m_pLinks->GetNext()) {
        if (*(LinkOwner**)p->m_pData == pOther) return;
    }
    LinkOwner** ppSlot = new LinkOwner*;
    *ppSlot = pOther;
    m_pLinks->AddTail(ppSlot);
    if (!bSecond) pOther->Link(this, true);
}

struct TripleOut {
    char m_pad00[0x5C];
    int m_iA;                                   // +0x5C
    int m_iB;                                   // +0x60
    int m_iC;                                   // +0x64
    void Get(int* piA, int* piB, int* piC);     // 0x00660c40
};

void TripleOut::Get(int* piA, int* piB, int* piC) {
    *piA = m_iA;
    *piB = m_iB;
    *piC = m_iC;
}

struct ChainNode {
    char m_pad00[0x20];
    ChainNode* m_pNext;                         // +0x20
    void Append(ChainNode* pNode);              // 0x004928c0
};

void ChainNode::Append(ChainNode* pNode) {
    ChainNode* pLast = this;
    while (pLast->m_pNext) pLast = pLast->m_pNext;
    pLast->m_pNext = pNode;
}

struct IntTable88 {
    int m_aiData[1];                            // +0x00
    int GetEntry(int iIndex);                   // 0x004068e0
};

int IntTable88::GetEntry(int iIndex) {
    return m_aiData[iIndex * 11 + 0x5D8];
}
