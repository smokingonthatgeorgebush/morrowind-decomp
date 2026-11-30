// Trivial virtual functions. The linker folded identical bodies (/OPT:ICF), so
// each of these addresses serves the vtables of many classes; one definition
// stands for all of them. The names describe the body, not a class.
#include <mw/common.h>

extern char DAT_007c6180[];   // an empty string (zeroed data)
extern const char* DAT_0079265c[];   // apparatus type names ("Mortar/Pestle", ...)

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class FoldedVirtuals {
public:
    virtual void V0();
    virtual void V1(int iArgument);   // vtable +0x04
    MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4) MW_VSLOT8(5) MW_VSLOT8(6)
    MW_VSLOT(70) MW_VSLOT(71) MW_VSLOT(72) MW_VSLOT(73) MW_VSLOT(74)
    virtual void Slot61(int iArgument, int iUnknown);   // vtable +0xF4 (slot 61)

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
    void DoNothing();                       // 0x0040cde0
    void DoNothingToo();                    // 0x006e9a00 (a second, identical copy)
    bool ReturnFalseIgnoringArgument(int iArgument);   // 0x004ee920
    float ReturnZeroFloat();                // 0x004979e0
    FoldedVirtuals* ReturnThis();           // 0x006e99f0
    char* GetAddress1C();                   // 0x004430b0
    char* GetAddress30();                   // 0x004195e0
    void SetAppCulled(bool bCulled);        // 0x00442b10
    int GetAppCulled();                     // 0x00442b30
    bool GetFlag5() { return (m_uiFlags >> 5) & 1; }
    void* GetPointer10UnlessFlag5();        // 0x004f0fd0
    bool ReturnFalseIgnoring3(int i1, int i2, int i3);   // 0x004d3740
    int ReturnZeroIgnoring3(int i1, int i2, int i3);     // 0x004d3750
    void IgnoreThreeArguments(int i1, int i2, int i3);   // 0x004d3730
    unsigned int KeyToHashIndex(unsigned int uiKey);     // 0x0051a440 (NiTMap)
    bool IsKeysEqual(int iKey1, int iKey2);              // 0x00482120 (NiTMap)
    void ForwardToSlot61(int iArgument);    // 0x004ef830

    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: also an NiTMap's hash size
    char m_pad0C[0x10 - 0xC];
    void* m_p10;              // +0x10
    unsigned short m_usFlags14; // +0x14 (NiAVObject flags)
    char m_pad16[0x1C - 0x16];
    char m_ac1C[0x2C - 0x1C]; // +0x1C
    const char* m_pc2C;       // +0x2C
    char m_ac30[0x44 - 0x30]; // +0x30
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
void FoldedVirtuals::DoNothing() {}
void FoldedVirtuals::DoNothingToo() {}
bool FoldedVirtuals::ReturnFalseIgnoringArgument(int) { return false; }
float FoldedVirtuals::ReturnZeroFloat() { return 0.0f; }
FoldedVirtuals* FoldedVirtuals::ReturnThis() { return this; }
char* FoldedVirtuals::GetAddress1C() { return m_ac1C; }
char* FoldedVirtuals::GetAddress30() { return m_ac30; }

void FoldedVirtuals::SetAppCulled(bool bCulled) {
    if (bCulled) m_usFlags14 |= 1;
    else m_usFlags14 &= ~1;
}

int FoldedVirtuals::GetAppCulled() { return m_usFlags14 & 1; }

void* FoldedVirtuals::GetPointer10UnlessFlag5() {
    if (GetFlag5()) return 0;
    return m_p10;
}

bool FoldedVirtuals::ReturnFalseIgnoring3(int, int, int) { return false; }
int FoldedVirtuals::ReturnZeroIgnoring3(int, int, int) { return 0; }
void FoldedVirtuals::IgnoreThreeArguments(int, int, int) {}
unsigned int FoldedVirtuals::KeyToHashIndex(unsigned int uiKey) { return uiKey % m_uiFlags; }
bool FoldedVirtuals::IsKeysEqual(int iKey1, int iKey2) { return iKey1 == iKey2; }
void FoldedVirtuals::ForwardToSlot61(int iArgument) { Slot61(iArgument, 0); }
