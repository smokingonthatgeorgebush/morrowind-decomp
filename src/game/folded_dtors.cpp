// Destructors that release one heap member (generated placeholders; replace
// with the real classes once known).
class C0047c4b0 {
public:
    virtual void Virtual();      // +0x00 vtable
    void* m_p;                   // +0x04
    ~C0047c4b0();
};
C0047c4b0::~C0047c4b0() { delete m_p; }

class C0047df10 {
public:
    virtual void Virtual();      // +0x00 vtable
    void* m_p;                   // +0x04
    ~C0047df10();
};
C0047df10::~C0047df10() { delete m_p; }
