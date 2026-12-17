// Constructors and destructors of small classes. Class and member names are
// working names unless a header already has the class.
#include <stdlib.h>
#include <ni/NiRefObject.h>
#include <game/object.h>

// A COM interface pointer, released in the destructor.
struct ComObject {
    virtual long __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class ComHolder {
public:
    ComHolder();                                // 0x0065b0a0
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual ~ComHolder();                       // 0x0065b140

    ComObject* m_pFirst;                        // +0x04
    bool m_bFlag;                               // +0x08
    int m_iState;                               // +0x0C
    int m_iSize;                                // +0x10
    ComObject* m_pSecond;                       // +0x14
    short m_sFirst;                             // +0x18
    ComObject* m_pThird;                        // +0x1C
    short m_sSecond;                            // +0x20
};

// Kept out of line: the derived constructors call it.
#pragma auto_inline(off)
ComHolder::ComHolder() {
    m_pSecond = 0;
    m_sFirst = 0;
    m_pThird = 0;
    m_sSecond = 0;
    m_iState = 5;
    m_bFlag = false;
    m_pFirst = 0;
}
#pragma auto_inline(on)

ComHolder::~ComHolder() {
    if (m_pSecond) {
        m_pSecond->Release();
        m_pSecond = 0;
    }
    if (m_pThird) {
        m_pThird->Release();
        m_pThird = 0;
    }
    if (m_pFirst) {
        m_pFirst->Release();
        m_pFirst = 0;
    }
    m_sFirst = 0;
    m_sSecond = 0;
    m_iState = 5;
    m_bFlag = false;
}

class ComHolder16 : public ComHolder {
public:
    ComHolder16();                              // 0x00654d20
};

ComHolder16::ComHolder16() {
    m_bFlag = false;
    m_pFirst = 0;
    m_iState = 5;
    m_iSize = 0x10;
}

class ComHolder20 : public ComHolder {
public:
    ComHolder20();                              // 0x00655670
};

ComHolder20::ComHolder20() {
    m_bFlag = false;
    m_pFirst = 0;
    m_iState = 5;
    m_iSize = 0x14;
}

class TwoStringHolder {
public:
    TwoStringHolder();                          // 0x00657c20
    virtual ~TwoStringHolder();                 // 0x00657c60: its deleting form

    bool m_bFlag;                               // +0x04
    char* m_pcFirst;                            // +0x08
    short m_sFirst;                             // +0x0C
    char* m_pcSecond;                           // +0x10
    short m_sSecond;                            // +0x14
    int m_iState;                               // +0x18
};

TwoStringHolder::TwoStringHolder() {
    m_pcFirst = 0;
    m_pcSecond = 0;
    m_sFirst = 0;
    m_sSecond = 0;
    m_iState = 4;
    m_bFlag = false;
}

TwoStringHolder::~TwoStringHolder() {
    if (m_pcFirst) free(m_pcFirst);
    if (m_pcSecond) free(m_pcSecond);
    m_pcFirst = 0;
    m_pcSecond = 0;
    m_sFirst = 0;
    m_sSecond = 0;
    m_iState = 4;
    m_bFlag = false;
}

class OwnedBufferA {
public:
    virtual ~OwnedBufferA() { delete m_pcData; }   // deleting form at 0x0047c550
    virtual void Slot04();
    OwnedBufferA();
    char* m_pcData;                             // +0x04
};

OwnedBufferA::OwnedBufferA() {}

class OwnedBufferB {
public:
    virtual ~OwnedBufferB() { delete m_pcData; }   // deleting form at 0x0047dff0
    virtual void Slot04();
    OwnedBufferB();
    char* m_pcData;                             // +0x04
};

OwnedBufferB::OwnedBufferB() {}

class OwnedBufferC {
public:
    virtual ~OwnedBufferC() { delete m_pcData; }   // deleting form at 0x004805f0
    virtual void Slot04();
    OwnedBufferC();
    char* m_pcData;                             // +0x04
};

OwnedBufferC::OwnedBufferC() {}

struct LightAttachmentData {
    void* m_pLight;
    ~LightAttachmentData();                     // 0x0040a880
};

class LightAttachmentArray {
public:
    LightAttachmentArray();
    virtual ~LightAttachmentArray();            // 0x0047dee0
    LightAttachmentData* m_pData;               // +0x04
};

LightAttachmentArray::~LightAttachmentArray() {
    delete[] m_pData;
}

LightAttachmentArray::LightAttachmentArray() {}

extern int g_iCountedA;                         // 0x007de46c
extern int g_iCountedB;                         // 0x007dece0

class CountedHolder {
public:
    virtual ~CountedHolder();                   // 0x0040ada0
    NiPointer<NiRefObject> m_spObject;          // +0x04
};

CountedHolder::~CountedHolder() {
    g_iCountedA--;
}

class CountedBase {
public:
    CountedBase() : m_iField4(0) { g_iCountedB++; }
    virtual ~CountedBase() { g_iCountedB--; }   // deleting form at 0x0042dc30
    int m_iField4;                              // +0x04
};

class CountedDerived : public CountedBase {
public:
    CountedDerived();                           // 0x0042dc00
    virtual void Slot04();
    int m_aFields[5];                           // +0x08
};

CountedDerived::CountedDerived() {
    m_aFields[0] = 0;
    m_aFields[1] = 0;
    m_aFields[2] = 0;
    m_aFields[3] = 0;
    m_aFields[4] = 0;
}

class StreamBase {
public:
    StreamBase();                               // 0x00475610
    virtual ~StreamBase();
    int m_iField4;                              // +0x04
    int m_iCapacity;                            // +0x08
    int m_iField0C;                             // +0x0C
    int m_iField10;                             // +0x10
    int m_iField14;                             // +0x14
    int m_iField18;                             // +0x18
    bool m_bField1C;                            // +0x1C
    char m_pad1D[3];
    bool m_bField20;                            // +0x20
    bool m_bField21;                            // +0x21
};

StreamBase::StreamBase() {
    m_iField18 = 0;
    m_iCapacity = 0x2800;
    m_iField0C = 0;
    m_iField10 = 0;
    m_iField4 = 0;
    m_iField14 = 0;
    m_bField21 = false;
    m_bField20 = true;
    m_bField1C = false;
}
