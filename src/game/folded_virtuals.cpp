// Trivial virtual functions. The linker folded identical bodies (/OPT:ICF), so
// each of these addresses serves the vtables of many classes; one definition
// stands for all of them. The names describe the body, not a class.
#include <mw/common.h>
#include <game/util.h>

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
    void SetByte55(unsigned char ucValue);  // 0x00424bf0
    void SetValue1C(int iValue);            // 0x0046fd70
    int GetBits34();                        // 0x00496f80
    void SetValue68(int iValue);            // 0x004adfa0
    int GetShortB0();                       // 0x004adfb0
    int GetWordA4();                        // 0x004dadd0
    int GetWordA6();                        // 0x004dade0
    char* GetDCPlus4();                     // 0x004a7760

    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: also an NiTMap's hash size
    char m_pad0C[0x10 - 0xC];
    void* m_p10;              // +0x10
    unsigned short m_usFlags14; // +0x14 (NiAVObject flags)
    char m_pad16[0x1C - 0x16];
    union { char m_ac1C[0x2C - 0x1C]; int m_i1C; }; // +0x1C
    const char* m_pc2C;       // +0x2C
    char m_ac30[0x34 - 0x30]; // +0x30
    int m_i34;                // +0x34
    char m_pad38[0x44 - 0x38];
    char m_ac44[0x55 - 0x44]; // +0x44
    unsigned char m_uc55;     // +0x55
    char m_pad56[0x64 - 0x56];
    char m_ac64[0x68 - 0x64]; // +0x64
    int m_i68;                // +0x68
    char m_pad6C[0x84 - 0x6C];
    void* m_p84;              // +0x84
    char m_ac88[0xA4 - 0x88]; // +0x88
    unsigned short m_usA4;    // +0xA4
    unsigned short m_usA6;    // +0xA6
    int m_iA8;                // +0xA8
    char m_padAC[0xB0 - 0xAC];
    union { float m_fB0; unsigned short m_usB0; }; // +0xB0
    int m_iB4;                // +0xB4
    char m_padB8[0xDC - 0xB8];
    char* m_pDC;              // +0xDC
};

int FoldedVirtuals::ReturnZero() { return 0; }
const char* FoldedVirtuals::GetEmptyString() { return g_szEmptyString; }
int FoldedVirtuals::ReturnMinusOne() { return -1; }
void FoldedVirtuals::IgnoreArgument(int) {}
bool FoldedVirtuals::ReturnTrue() { return true; }
bool FoldedVirtuals::ReturnFalse() { return false; }
int FoldedVirtuals::ReturnZeroIgnoringArgument(int) { return 0; }
void FoldedVirtuals::ForwardToSlot1(int iArgument) { V1(iArgument); }

const char* FoldedVirtuals::GetString2COrEmpty() {
    if (m_pc2C) return m_pc2C;
    return g_szEmptyString;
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
void FoldedVirtuals::SetByte55(unsigned char ucValue) { m_uc55 = ucValue; }
void FoldedVirtuals::SetValue1C(int iValue) { m_i1C = iValue; }
int FoldedVirtuals::GetBits34() { return (m_i34 >> 10) & 7; }
void FoldedVirtuals::SetValue68(int iValue) { m_i68 = iValue; }
int FoldedVirtuals::GetShortB0() { return m_usB0; }
int FoldedVirtuals::GetWordA4() { return m_usA4; }
int FoldedVirtuals::GetWordA6() { return m_usA6; }
char* FoldedVirtuals::GetDCPlus4() { return m_pDC + 4; }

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

// Single-field setters folded from classes we cannot identify yet. Each
// stores one argument at a fixed offset and returns.
class FoldedSetters {
public:
    void SetByte18(unsigned char ucValue);  // 0x004db9c0
    void SetValue74(int iValue);            // 0x004f3090
    void SetValue08(int iValue);            // 0x004f5300
    void SetValue10(int iValue);            // 0x004f5310
    void SetByte22(unsigned char ucValue);  // 0x004f5330
    void SetByte1C(unsigned char ucValue);  // 0x004f5340
    void SetByte20(unsigned char ucValue);  // 0x004f5350
    void SetByte1D(unsigned char ucValue);  // 0x004f5360
    void SetByte1E(unsigned char ucValue);  // 0x004f5370
    void SetValue34(int iValue);            // 0x004f5380
    void SetByte1F(unsigned char ucValue);  // 0x004f5390

    char m_pad00[0x08];
    int m_i08;                 // +0x08
    char m_pad0C[0x10 - 0x0C];
    int m_i10;                 // +0x10
    char m_pad14[0x18 - 0x14];
    unsigned char m_uc18;      // +0x18
    char m_pad19[0x1C - 0x19];
    unsigned char m_uc1C;      // +0x1C
    unsigned char m_uc1D;      // +0x1D
    unsigned char m_uc1E;      // +0x1E
    unsigned char m_uc1F;      // +0x1F
    unsigned char m_uc20;      // +0x20
    char m_pad21;
    unsigned char m_uc22;      // +0x22
    char m_pad23[0x34 - 0x23];
    int m_i34;                 // +0x34
    char m_pad38[0x74 - 0x38];
    int m_i74;                 // +0x74
};

void FoldedSetters::SetByte18(unsigned char ucValue) { m_uc18 = ucValue; }
void FoldedSetters::SetValue74(int iValue) { m_i74 = iValue; }
void FoldedSetters::SetValue08(int iValue) { m_i08 = iValue; }
void FoldedSetters::SetValue10(int iValue) { m_i10 = iValue; }
void FoldedSetters::SetByte22(unsigned char ucValue) { m_uc22 = ucValue; }
void FoldedSetters::SetByte1C(unsigned char ucValue) { m_uc1C = ucValue; }
void FoldedSetters::SetByte20(unsigned char ucValue) { m_uc20 = ucValue; }
void FoldedSetters::SetByte1D(unsigned char ucValue) { m_uc1D = ucValue; }
void FoldedSetters::SetByte1E(unsigned char ucValue) { m_uc1E = ucValue; }
void FoldedSetters::SetValue34(int iValue) { m_i34 = iValue; }
void FoldedSetters::SetByte1F(unsigned char ucValue) { m_uc1F = ucValue; }
