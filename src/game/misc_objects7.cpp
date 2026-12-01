// The random seed and kill counts.
#include <stdlib.h>
#include <time.h>
#include <mw/common.h>
#include <game/ui_id.h>

extern bool DAT_00789cac;   // no seed set yet

int TES3_Rand(unsigned int uiSeed) {
    if (uiSeed) {
        srand(uiSeed);
        DAT_00789cac = false;
    } else if (DAT_00789cac) {
        srand(time(0));
        DAT_00789cac = false;
    }
    return rand();
}

struct KillCount {
    void* m_pActorBase;
    int m_iCount;
};
class KillList {
public:
    KillList();
    virtual ~KillList();
    struct Node {
        char m_pad00[8];
        KillCount* m_pData;   // +0x08
    };
    Node* FUN_0047e710();   // first
    Node* FUN_0047e720();   // next
    void FUN_0047e610(Node* pNode);   // remove
    char m_pad04[0x14 - 4];
};

class KillCounter {
public:
    KillCounter();
    ~KillCounter();
    void Clear();
    int m_iUnknown0;      // +0x00
    int m_iUnknown4;      // +0x04
    KillList* m_pKills;   // +0x08
};

// NOT MATCHING YET (0x0055d750): the original gives the successful "new" its
// own copy of the epilogue.
KillCounter::KillCounter() {
    m_iUnknown0 = 0;
    m_iUnknown4 = 0;
    m_pKills = new KillList;
}

void KillCounter::Clear() {
    for (KillList::Node* p = m_pKills->FUN_0047e710(); p; p = m_pKills->FUN_0047e720()) {
        if (p->m_pData) delete p->m_pData;
        m_pKills->FUN_0047e610(p);
    }
}

KillCounter::~KillCounter() {
    Clear();
    delete m_pKills;
}

