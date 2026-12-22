// TES3::Script, the values of its local variables and the ScriptCompiler
// (MWSE layouts).
#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include <string.h>
#include <game/object.h>

class Dialogue;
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
    ScriptVariables();    // 0x004fd360
    ~ScriptVariables();   // 0x004fd380
    void Save(TES3File* pFile, const ScriptHeader* pHeader);   // 0x004fd3f0
    // Working names: the bits of a weapon's WeaponHitFlags.
    void SetWeaponHit01(Weapon* pWeapon);            // 0x004fd480
    void SetWeaponHit04(Weapon* pWeapon);            // 0x004fd550
    void SetWeaponHit08(Weapon* pWeapon);            // 0x004fd620
    void CopyHitFlags(const ScriptVariables* pFrom);   // 0x004fd6f0
    WeaponHitFlags* FindHitFlags(Weapon* pWeapon);   // 0x004fd7f0: the weapon's entry in m_pHitWeapons

    short* m_psShortValues;            // +0x00
    long* m_plLongValues;              // +0x04
    float* m_pfFloatValues;            // +0x08
    unsigned char m_bDisabled : 1;     // +0x0C bit 0: the reference is disabled (Enable/Disable)
    unsigned char m_ucUnknown0C : 7;
    char m_pad0D[3];                   // +0x0D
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
    // A copy of the script's variables for one reference, or 0 if it has none.
    // Compiles and runs a line of script text. MWSE name; working parameter names.
    void DoCommand(void* pCompiler, const char* pcCommand, int iMode, Reference* pReference,
        ScriptVariables* pVariables, DialogueInfo* pInfo, Dialogue* pDialogue);   // 0x0050e5a0
    ScriptVariables* FUN_004ff600();   // 0x004ff600: keeps this name while its caller is claimed (#6)
    virtual bool LoadObjectSpecific(TES3File* pFile);                // 0x04 (override): 0x004ff700
    virtual bool SaveRecordSpecific(TES3File* pFile);                // 0x08 (override): 0x004ffb10
    // Reads the compiled code again from the script's plugin.
    bool ReloadMachineCode();                                        // 0x004ff9d0: working name
    int FUN_004ffcc0();                                              // 0x004ffcc0: evaluate the current condition
    void FUN_00500510(int iUnknown);                                 // 0x00500510: fetch and decode the next opcode
    float executeScriptOpCode(unsigned int uiOpCode, char cCharParam, BaseObject* pObjectParam);   // 0x00505770
    short GetShortValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffb90
    long GetLongValue(unsigned int uiIndex, bool bUseLocalVars);     // 0x004ffc00
    float GetFloatValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffc70
    void SetToCompiledResult(ScriptHeader* pHeader, void* pMachineCode, const char* pcVarNames, bool bUnknown);   // 0x004fda40
    void ResetEventsAndVars();                                       // 0x004ff450
    // 's', 'l' or 'f' and the index of the local, or 0.
    char GetLocalVarIndexAndType(const char* pcName, int* piIndex);  // 0x0050e7b0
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

// The infix-to-postfix converter the compiler builds into each function
// that compiles an expression (constructor 0x00478600, Parse 0x00478620,
// trivial destructor folded to DebugTrace).
class InfixToPostfix {
public:
    InfixToPostfix();                                        // 0x00478600
    ~InfixToPostfix();                                       // 0x006e9a00 (folded)
    char* Parse(const char* pcExpression, bool bFlag);       // 0x00478620
    double FUN_004790e0(const char* pcExpression, Script* pScript, int iBufferSize);   // 0x004790e0

    int m_iError;              // +0x000: 0, or 5 when the expression fails
    char m_pad004[0x444 - 0x004];
    int m_iUnknown444;         // +0x444
    char m_pad448[0x648 - 0x448];
    int m_iUnknown648;         // +0x648
    char m_pad64C[0x658 - 0x64C];
};
MW_ASSERT_OFFSET(InfixToPostfix, m_iUnknown444, 0x444);
MW_ASSERT_OFFSET(InfixToPostfix, m_iUnknown648, 0x648);
MW_ASSERT_SIZE(InfixToPostfix, 0x658);

class ScriptCompiler {
public:
    ScriptCompiler();                  // 0x004f7260
    ~ScriptCompiler();                 // 0x004f72c0
    bool compileFunction(int function);   // 0x004f73e0

    // Reading the source: the next command line (false at the end), the
    // "object->" prefix of a command, and the command's opcode (0xFFFF if none).
    bool ReadLine();                   // 0x004fce50: working name
    void ParseReference();             // 0x004fcf90: working name
    int ParseFunctionName();           // 0x004fcd10
    // Compiler helpers (defined in script_parser.cpp).
    int ParseArgument();               // 0x004fd0c0: next argument into m_acTokenBuffer, returns its length
    char ParseVariableReference(int* pIndex, int bFlag);   // 0x004fc900
    int GetVariableType(const char* pcName);               // 0x004fc090: 4 for a local variable, 0 if unknown
    int ParseExpression();             // 0x004fbf20
    int ParseFloatExpression();        // 0x004fbfe0

    // Emit helpers, inlined into every compileFunction case.
    void EmitWord(unsigned int uiValue) {
        *(unsigned short*)(m_iCompiledScriptLength + m_pucScriptBuffer) = (unsigned short)uiValue;
        m_iCompiledScriptLength += 2;
    }
    void EmitByte(unsigned char ucValue) {
        m_pucScriptBuffer[m_iCompiledScriptLength] = ucValue;
        m_iCompiledScriptLength++;
    }
    void EmitShort(unsigned short usValue) {
        *(unsigned short*)(m_iCompiledScriptLength + m_pucScriptBuffer) = usValue;
        m_iCompiledScriptLength += 2;
    }
    void EmitInt(int iValue) {
        *(int*)(m_iCompiledScriptLength + m_pucScriptBuffer) = iValue;
        m_iCompiledScriptLength += 4;
    }
    void EmitFloat(float fValue) {
        *(float*)(m_iCompiledScriptLength + m_pucScriptBuffer) = fValue;
        m_iCompiledScriptLength += 4;
    }
    void EmitString(const char* pcValue) {
        unsigned int uiLength = strlen(pcValue);
        if (uiLength < 4) uiLength = 4;
        EmitByte((unsigned char)uiLength);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcValue, uiLength);
        m_iCompiledScriptLength += uiLength;
    }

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
    int m_iCommandIndex;               // +0x064: position in m_acCommandBuffer
    int m_iUnknown068;                 // +0x068
    char m_acCommandBuffer[0x200];     // +0x06C: the command line being compiled
    char m_acTokenBuffer[0x200];       // +0x26C: the last argument read
    Reference* m_pReference;           // +0x46C
    // The object a command argument names: a placed reference, or else a record.
    Reference* m_pTargetReference;     // +0x470
    BaseObject* m_pTargetObject;       // +0x474
    int m_iUnknown478;                 // +0x478
};
MW_ASSERT_OFFSET(ScriptCompiler, m_pcScriptLineBuffer, 0x4C);
MW_ASSERT_OFFSET(ScriptCompiler, m_iCommandIndex, 0x64);
MW_ASSERT_OFFSET(ScriptCompiler, m_acCommandBuffer, 0x6C);
MW_ASSERT_OFFSET(ScriptCompiler, m_acTokenBuffer, 0x26C);
MW_ASSERT_OFFSET(ScriptCompiler, m_pReference, 0x46C);
MW_ASSERT_SIZE(ScriptCompiler, 0x47C);

// The error reporter used by the compiler; the first argument is ignored.
void ReportScriptError(ScriptCompiler* pCompiler, const char* pcFormat, ...);   // 0x004f72e0
// The same, from a second place in the original; working name.
void ReportScriptSyntaxError(ScriptCompiler* pCompiler, const char* pcFormat, ...);   // 0x004fd9c0
// Set by either of them.
extern char DAT_007cec10;            // 0x007cec10
// A script command's long and short names and its opcode.
struct ScriptCommandName {
    const char* m_pcName;
    const char* m_pcShortName;
    int m_iOpCode;
};
extern ScriptCommandName g_akScriptStatements[66];    // 0x007a9228: working name
extern ScriptCommandName g_akScriptFunctions[445];    // 0x007a9540: working name
extern const char* g_pcScriptReferenceOperator;       // 0x007a92b8: "->"; working name

// The interpreter's state (see src/game/script.cpp). The program counter,
// the decoded operand of the current opcode, and the reference the script
// runs for.
extern int DAT_007cebb0;             // 0x007cebb0: program counter
extern int DAT_007cebc0;             // 0x007cebc0: branch delta
extern char DAT_007ceba8;            // 0x007ceba8: operand type ('s','l','f',...)
extern int DAT_007cebb4;             // 0x007cebb4: operand index
extern void* DAT_007cec04;           // 0x007cec04: the object the variable belongs to
extern void* DAT_007cec08;           // 0x007cec08: the ScriptVariables holding it
extern Reference* DAT_007cebec;      // 0x007cebec: the reference running the script
extern BaseObject* DAT_007cebf4;     // 0x007cebf4: its base object
extern DialogueInfo* DAT_007cebfc;   // 0x007cebfc: the dialogue info
extern Reference* DAT_007cebf0;      // 0x007cebf0: the second reference
extern char DAT_007cebdd;            // 0x007cebdd
extern void* DAT_007cec18;           // 0x007cec18: the item data being run
extern int DAT_007cec0c;             // 0x007cec0c: 1 while logging to the console file
extern char DAT_007ce6f8[0x200];     // 0x007ce6f8: the expression scratch buffer
extern float DAT_007cea48;           // 0x007cea48
extern float DAT_007cea4c;           // 0x007cea4c
extern float DAT_007cea50;           // 0x007cea50
extern int DAT_007d5bb8;             // 0x007d5bb8
extern void* DAT_007c9794;           // 0x007c9794: a function pointer
extern int DAT_007cebdc_holder;      // placeholder

// The runtime trace logger (0x0040f970): prints the current instruction
// when tracing is on.
void ConsolePrintf(void* pWorldController, const char* pcFormat, ...);   // 0x0040f970

#endif // GAME_SCRIPT_H
