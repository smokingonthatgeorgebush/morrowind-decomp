// Small methods of BaseObject, PhysicalObject, ScriptCompiler, TES3::Stream,
// MagicSourceCombo, TES3File, AIPlanner and the menu-mode request.
#include <windows.h>
#include <mw/common.h>
#include <stdlib.h>

class TES3File {
public:
    void FUN_004b6b00(int iType, unsigned int uiFlags);   // write a record header
    int FUN_004b4530(char* pcDirectory, char* pcFileName, int iUnknown1, int iUnknown2);
    int Reopen(int iUnknown1, int iUnknown2);
    bool Delete();
    void FUN_004b47c0();   // close
    char m_pad000[0xC];
    char m_szFileName[0x110 - 0xC];   // +0x00C
    char m_szDirectory[0x104];        // +0x110
};

int TES3File::Reopen(int iUnknown1, int iUnknown2) {
    return FUN_004b4530(m_szDirectory, m_szFileName, iUnknown1, iUnknown2);
}

bool TES3File::Delete() {
    char szPath[MAX_PATH];
    FUN_004b47c0();
    lstrcpyA(szPath, m_szDirectory);
    lstrcatA(szPath, m_szFileName);
    return DeleteFileA(szPath) ? true : false;
}

class BaseObject {
public:
    bool WriteFileHeader(TES3File* pFile);
    void* m_pVTable;          // +0x00
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08
};

bool BaseObject::WriteFileHeader(TES3File* pFile) {
    pFile->FUN_004b6b00(m_iObjectType, m_uiFlags & 0x420);
    return true;
}

class StolenList {
public:
    void FUN_0047e6a0(void* pOwner);   // remove an owner from the list
};

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class PhysicalObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4) MW_VSLOT8(5) MW_VSLOT8(6) MW_VSLOT8(7)
    MW_VSLOT8(8) MW_VSLOT8(9)
    MW_VSLOT(100)
    virtual StolenList* GetStolenList();   // vtable +0x144 (slot 81)
    void RemoveStolenFlag(void* pOwner);
};

void PhysicalObject::RemoveStolenFlag(void* pOwner) {
    StolenList* pList = GetStolenList();
    if (pList) pList->FUN_0047e6a0(pOwner);
}

class ScriptCompiler {
public:
    ~ScriptCompiler();
    char m_pad00[0x4C];
    void* m_pBuffer4C;   // +0x4C
    char m_pad50[0x58 - 0x50];
    void* m_pBuffer58;   // +0x58
};

ScriptCompiler::~ScriptCompiler() {
    free(m_pBuffer4C);
    free(m_pBuffer58);
}

class NiStream {
public:
    NiStream();
    virtual ~NiStream();
    char m_pad04[0xAC - 4];
};

namespace TES3 {
class Stream : public NiStream {
public:
    Stream();
    virtual ~Stream();
    char* m_pcBuffer;   // +0xAC
};

Stream::Stream() { m_pcBuffer = 0; }
// NOT MATCHING YET (0x0051ad60): ours gets an exception frame that the
// original destructor does not have.
Stream::~Stream() { delete m_pcBuffer; }
}

class MagicSourceCombo {
public:
    void* GetSourceEffects();
    char* m_pSource;              // +0x00
    unsigned char m_ucSourceType; // +0x04: 1 spell, 2 enchantment, 3 alchemy
};

// NOT MATCHING YET (0x00496fa0): the original switches with a dec/je chain on the
// zero-extended type byte, with the default first.
void* MagicSourceCombo::GetSourceEffects() {
    switch (m_ucSourceType) {
    case 1:
    case 2:
        return m_pSource + 0x34;
    case 3:
        return m_pSource + 0x5C;
    default:
        return 0;
    }
}

class AIPackage;
class AIPlanner {
public:
    AIPackage* GetActivePackage();
    char m_pad00[0xC];
    AIPackage* m_apPackages[(0x8C - 0xC) / 4];   // +0x0C
    int m_iPackageCount;                         // +0x8C
    int m_iActivePackage;                        // +0x90
};

AIPackage* AIPlanner::GetActivePackage() {
    if (m_iPackageCount && m_iActivePackage != -1) return m_apPackages[m_iActivePackage];
    return 0;
}

class WorldController {
public:
    char m_pad00[0xD5];
    bool m_bMenuModeOffRequested;   // +0xD5
    bool m_bMenuMode;               // +0xD6
};
extern WorldController* g_pWorldController;

bool UI_RequestMenuModeOff() {
    WorldController* pWC = g_pWorldController;
    if (pWC->m_bMenuMode) {
        pWC->m_bMenuModeOffRequested = true;
        return true;
    }
    return false;
}
