// Trivial virtual functions. The linker folded identical bodies (/OPT:ICF), so
// each of these addresses serves the vtables of many classes; one definition
// stands for all of them. The names describe the body, not a class.
#include <mw/common.h>

extern char DAT_007c6180[];   // an empty string (zeroed data)
extern const char* DAT_0079265c[];   // apparatus type names ("Mortar/Pestle", ...)

#define MW_VSLOT(n) virtual void V##n();
class FoldedVirtuals {
public:
    virtual void V0();
    virtual void V1(int iArgument);   // vtable +0x04

    int ReturnZero();                       // 0x00408b30
    const char* GetEmptyString();           // 0x00432d80
    int ReturnMinusOne();                   // 0x0069fc10
    void IgnoreArgument(int iArgument);     // 0x004f1c50
    bool ReturnTrue();                      // 0x006d2ec0
    bool ReturnFalse();                     // 0x004d37a0
    int ReturnZeroIgnoringArgument(int iArgument);   // 0x004979d0
    void ForwardToSlot1(int iArgument);     // 0x004ee930
    const char* GetString2COrEmpty();       // 0x004ef8c0
    void SetFlag2(bool bSet);               // 0x004eecf0
    char* GetAddress44();                   // 0x004ae0d0
    char* GetAddress64();                   // 0x005199a0
    char* GetAddress88();                   // 0x004ae0e0
    void* GetPointer84();                   // 0x004adf10
    int GetValueA8();                       // 0x0049f8e0
    int GetValueB4();                       // 0x004dad80
    float GetFloatB0();                     // 0x004ae080
    const char* GetApparatusTypeName();     // 0x004adf30

    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08
    char m_pad0C[0x2C - 0xC];
    const char* m_pc2C;       // +0x2C
    char m_pad30[0x44 - 0x30];
    char m_ac44[0x64 - 0x44]; // +0x44
    char m_ac64[0x84 - 0x64]; // +0x64
    void* m_p84;              // +0x84
    char m_ac88[0xA8 - 0x88]; // +0x88
    int m_iA8;                // +0xA8
    char m_padAC[0xB0 - 0xAC];
    float m_fB0;              // +0xB0
    int m_iB4;                // +0xB4
};

int FoldedVirtuals::ReturnZero() { return 0; }
const char* FoldedVirtuals::GetEmptyString() { return DAT_007c6180; }
int FoldedVirtuals::ReturnMinusOne() { return -1; }
void FoldedVirtuals::IgnoreArgument(int) {}
bool FoldedVirtuals::ReturnTrue() { return true; }
bool FoldedVirtuals::ReturnFalse() { return false; }
int FoldedVirtuals::ReturnZeroIgnoringArgument(int) { return 0; }
void FoldedVirtuals::ForwardToSlot1(int iArgument) { V1(iArgument); }

const char* FoldedVirtuals::GetString2COrEmpty() {
    if (m_pc2C) return m_pc2C;
    return DAT_007c6180;
}

void FoldedVirtuals::SetFlag2(bool bSet) {
    if (bSet) m_uiFlags |= 2;
    else m_uiFlags &= ~2;
}

char* FoldedVirtuals::GetAddress44() { return m_ac44; }
char* FoldedVirtuals::GetAddress64() { return m_ac64; }
char* FoldedVirtuals::GetAddress88() { return m_ac88; }
void* FoldedVirtuals::GetPointer84() { return m_p84; }
int FoldedVirtuals::GetValueA8() { return m_iA8; }
int FoldedVirtuals::GetValueB4() { return m_iB4; }
float FoldedVirtuals::GetFloatB0() { return m_fB0; }
const char* FoldedVirtuals::GetApparatusTypeName() { return DAT_0079265c[m_iA8]; }
