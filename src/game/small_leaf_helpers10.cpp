// More helpers over lists of records; class and member names are working names.
#include <game/iterated_list.h>
#include <game/object.h>

// A record whose own IteratedList sits at +0x28 (after the BaseObject part).
struct RecordWithList {
    char m_pad00[0x14];
    IteratedList m_kFirstList;                  // +0x14
    IteratedList m_kList;                       // +0x28
};

class RecordList : public IteratedList {
public:
    void ResetAll();                            // 0x004323f0
};

void RecordList::ResetAll() {
    for (Node* p = GetFirst(); p; p = GetNext()) {
        BaseObject* pRecord = (BaseObject*)p->m_pData;
        pRecord->SetFlag80(false);
        pRecord->SetFlag100(false);
        ((RecordWithList*)pRecord)->m_kList.RemoveAll();
    }
}

#include <stdlib.h>

struct StringOwner {
    char m_pad00[0x14];
    char* m_pcString;                           // +0x14
    void* m_pExtra;                             // +0x18
    void FreeStringIfOwned();                   // 0x004a9960
};

void StringOwner::FreeStringIfOwned() {
    if (m_pcString && ((BaseObject*)this)->GetSourceMod() && m_pExtra) {
        free(m_pcString);
        m_pcString = 0;
    }
}

struct TwoBuffers {
    char m_pad00[4];
    char* m_pcFirst;                            // +0x04
    char* m_pcSecond;                           // +0x08
    void FreeBuffers();                         // 0x004277d0
};

void TwoBuffers::FreeBuffers() {
    if (m_pcFirst) {
        delete m_pcFirst;
        m_pcFirst = 0;
    }
    if (m_pcSecond) delete m_pcSecond;
}

struct BigBuffer {
    int m_iUsed;                                // +0x00
    char* m_pcData;                             // +0x04
    BigBuffer();                                // 0x0045c8c0
};

BigBuffer::BigBuffer() {
    m_pcData = (char*)operator new(0x900);
    m_iUsed = 0;
}

#include <ni/NiRefObject.h>

struct ResettableBuffers {
    char m_pad00[4];
    int m_iField4;                              // +0x04
    NiPointer<NiRefObject> m_spObject;          // +0x08
    char m_pad0C[0x20];
    int m_iField2C;                             // +0x2C
    short m_sField30;                           // +0x30
    char m_pad32[2];
    char* m_pcBuffer34;                         // +0x34
    short m_sField38;                           // +0x38
    char m_pad3A[2];
    int m_iField3C;                             // +0x3C
    char* m_pcBuffer40;                         // +0x40
    bool m_bOwnsBuffers;                        // +0x44
    char m_pad45[3];
    char* m_pcBuffer48;                         // +0x48
    void Reset(bool bKeep);                     // 0x00436500
};

void ResettableBuffers::Reset(bool bKeep) {
    m_spObject = 0;
    m_iField3C = 0;
    if (m_bOwnsBuffers && !bKeep) {
        delete m_pcBuffer34;
        m_pcBuffer34 = 0;
        delete m_pcBuffer48;
        m_pcBuffer48 = 0;
    } else if (!m_bOwnsBuffers) {
        m_pcBuffer34 = 0;
        m_pcBuffer48 = 0;
    }
    if (m_pcBuffer40 && !bKeep) {
        delete m_pcBuffer40;
        m_pcBuffer40 = 0;
    }
    m_iField2C = 0;
    m_iField4 = 0;
    m_sField30 = 0;
    m_sField38 = 0;
}
