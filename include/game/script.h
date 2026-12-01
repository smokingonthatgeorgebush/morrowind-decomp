// TES3::Script, the values of its local variables and the ScriptCompiler
// (MWSE layouts).
#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include <string.h>
#include <game/object.h>

class DialogueInfo;
class Weapon;

// A weapon's hits on a scripted reference (MWSE ScriptVariables::WeaponHitFlags):
// 0x10 hit, 0x20 hit attempt.
struct WeaponHitFlags {
    Weapon* m_pWeapon;                 // +0x00
    unsigned char m_ucFlags;           // +0x04
};
class Reference;

struct ScriptHeader {
    char m_szName[32];                 // +0x00
    unsigned int m_uiShortCount;       // +0x20
    unsigned int m_uiLongCount;        // +0x24
    unsigned int m_uiFloatCount;       // +0x28
    unsigned int m_uiDataSize;         // +0x2C
    unsigned int m_uiLocalVarNameSize; // +0x30
};
MW_ASSERT_SIZE(ScriptHeader, 0x34);

// A script's local variable values: the script's own copy, or one per
// reference running it.
class ScriptVariables {
public:
    ScriptVariables() { memset(this, 0, sizeof(*this)); }
    ~ScriptVariables();   // 0x004fd380
    WeaponHitFlags* FUN_004fd7f0(Weapon* pWeapon);   // the weapon's entry in m_pHitWeapons

    short* m_psShortValues;            // +0x00
    long* m_plLongValues;              // +0x04
    float* m_pfFloatValues;            // +0x08
    int m_iUnknown0C;                  // +0x0C
    IteratedList* m_pHitWeapons;       // +0x10
};
MW_ASSERT_SIZE(ScriptVariables, 0x14);

// The variables of the reference whose script is running, if any.
extern ScriptVariables* g_pScriptLocalVariables;   // 0x007cebf8

class Script : public BaseObject {
public:
    Script();                                                        // 0x004fd830
    virtual ~Script();                                               // 0x004fd8e0
    void Execute(Reference* pReference, ScriptVariables* pVariables, DialogueInfo* pInfo, Reference* pReference2);   // 0x005028a0
    short GetShortValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffb90
    long GetLongValue(unsigned int uiIndex, bool bUseLocalVars);     // 0x004ffc00
    float GetFloatValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffc70
    void SetToCompiledResult(ScriptHeader* pHeader, void* pMachineCode, const char* pcVarNames, bool bUnknown);   // 0x004fda40
    void ResetEventsAndVars();                                       // 0x004ff450
    void FUN_004fdb00();

    ScriptHeader m_kHeader;            // +0x10
    char** m_ppcShortVarNames;         // +0x44
    char** m_ppcLongVarNames;          // +0x48
    char** m_ppcFloatVarNames;         // +0x4C
    char* m_pcVarNames;                // +0x50: every name, each null-terminated
    void* m_pUnknown54;                // +0x54: freed with the script
    unsigned char* m_pucMachineCode;   // +0x58
    ScriptVariables m_kVarValues;      // +0x5C
};
MW_ASSERT_OFFSET(Script, m_kHeader, 0x10);
MW_ASSERT_OFFSET(Script, m_kVarValues, 0x5C);
MW_ASSERT_SIZE(Script, 0x70);

// A script the WorldController runs every frame, and the reference it runs
// for (if any).
struct GlobalScript {
    Reference* m_pReference;           // +0x00
    Script* m_pScript;                 // +0x04
};
MW_ASSERT_SIZE(GlobalScript, 0x08);

// The opcode being run (MWSE TES3_OP_IMAGE); 0xFFFF when none.
extern unsigned int g_uiScriptOpCode;   // 0x007a91c4

// How many script functions have names; the compiler checks the table is
// complete (0x11BD) when it starts.
extern int g_iScriptFunctionNameCount;   // 0x007aaa24

class ScriptCompiler {
public:
    ScriptCompiler();                  // 0x004f7260
    ~ScriptCompiler();                 // 0x004f72c0

    char** m_ppcShortVarNames;         // +0x000
    char** m_ppcLongVarNames;          // +0x004
    char** m_ppcFloatVarNames;         // +0x008
    ScriptHeader m_kScriptHeader;      // +0x00C
    IteratedList* m_pShortVarList;     // +0x040
    IteratedList* m_pLongVarList;      // +0x044
    IteratedList* m_pFloatVarList;     // +0x048
    char* m_pcScriptLineBuffer;        // +0x04C: 0x1000 bytes
    int m_iCurrentLine;                // +0x050
    int m_iCompiledScriptLength;       // +0x054
    unsigned char* m_pucScriptBuffer;  // +0x058: 0x4000 bytes
    const char* m_pcCommandIterator;   // +0x05C
    const char* m_pcCommand;           // +0x060
    char m_pad064[0x46C - 0x64];       // MWSE: unknowns
    Reference* m_pReference;           // +0x46C
    int m_iUnknown470;                 // +0x470
    int m_iUnknown474;                 // +0x474
    int m_iUnknown478;                 // +0x478
};
MW_ASSERT_OFFSET(ScriptCompiler, m_pcScriptLineBuffer, 0x4C);
MW_ASSERT_OFFSET(ScriptCompiler, m_pReference, 0x46C);
MW_ASSERT_SIZE(ScriptCompiler, 0x47C);

#endif // GAME_SCRIPT_H
