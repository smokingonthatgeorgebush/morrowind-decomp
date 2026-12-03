// NetImmerse cleanup helpers built with /O1: destructors that release one
// heap member. VC6's /O1 codegen pushes the member straight from memory.
class C0066daf7 {
public:
    void* m_p;          // +0x00
    void Destroy();
};
void C0066daf7::Destroy() { delete m_p; }

class C00671ba4 {
public:
    virtual void Virtual();      // +0x00 vtable
    char m_pad004[0x1048];       // +0x004
    void* m_p;                   // +0x104c
    ~C00671ba4();
};
C00671ba4::~C00671ba4() { delete m_p; }
