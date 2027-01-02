// More helpers over lists of records; class and member names are working names.
#include <game/object.h>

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
