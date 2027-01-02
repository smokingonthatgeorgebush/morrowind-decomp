// TES3::Script, the values of its local variables and the ScriptCompiler
// (MWSE layouts).
#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include <string.h>
#include <game/infix_to_postfix.h>
#include <game/object.h>

class Dialogue;
class DialogueInfo;
class Weapon;
class GlobalVariable;
class NiNode;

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

enum {
    SCRIPT_FLAG_DISABLED = 0x1,
    SCRIPT_FLAG_OUTPUT = 0x2           // ToggleScriptOutput: the console shows each instruction run
};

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
    union {
        struct {
            unsigned char m_bDisabled : 1;   // +0x0C bit 0: the reference is disabled (Enable/Disable)
            unsigned char m_ucUnknown0C : 7;
        };
        unsigned char m_ucFlags;       // +0x0C: SCRIPT_FLAG_*
    };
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
    // Compiles and runs a line of script text. MWSE name; working parameter names.
    void DoCommand(void* pCompiler, const char* pcCommand, int iMode, Reference* pReference,
        ScriptVariables* pVariables, DialogueInfo* pInfo, Dialogue* pDialogue);   // 0x0050e5a0
    // A copy of the script's variables for one reference, or 0 if it has none.
    ScriptVariables* CopyVariables();                             // 0x004ff600: working name
    virtual bool LoadObjectSpecific(TES3File* pFile);                // 0x04 (override): 0x004ff700
    virtual bool SaveRecordSpecific(TES3File* pFile);                // 0x08 (override): 0x004ffb10
    // Reads the compiled code again from the script's plugin.
    bool ReloadMachineCode();                                        // 0x004ff9d0: working name
    int EvaluateCondition();                                           // 0x004ffcc0: the current If or While. Working name.
    void FetchInstruction(bool bResolveReferences);                    // 0x00500510: decodes the next instruction. Working name.
    float executeScriptOpCode(unsigned int uiOpCode, char cCharParam, BaseObject* pObjectParam);   // 0x00505770
    short GetShortValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffb90
    long GetLongValue(unsigned int uiIndex, bool bUseLocalVars);     // 0x004ffc00
    float GetFloatValue(unsigned int uiIndex, bool bUseLocalVars);   // 0x004ffc70
    // These are only seen inlined, in Execute. Working names.
    void SetShortValue(unsigned int uiIndex, short sValue);
    void SetLongValue(unsigned int uiIndex, long lValue);
    void SetFloatValue(unsigned int uiIndex, float fValue);
    const char* GetShortVarName(unsigned int uiIndex);
    const char* GetLongVarName(unsigned int uiIndex);
    const char* GetFloatVarName(unsigned int uiIndex);
    void SetToCompiledResult(ScriptHeader* pHeader, void* pMachineCode, const char* pcVarNames, bool bUnknown);   // 0x004fda40
    void ResetEventsAndVars();                                       // 0x004ff450
    // 's', 'l' or 'f' and the index of the local, or 0.
    char GetLocalVarIndexAndType(const char* pcName, int* piIndex);  // 0x0050e7b0
    // Replaces the names of variables in the operand text of an instruction. The name is from its error
    // message; the operands before the text may hold zero bytes, which are marked for it.
    void ReplaceGlobalsInData(int iOperandSize);                     // 0x004fe910
    // Replaces the names of objects in the machine code by the objects. Working name.
    void ResolveReferences();                                        // 0x004fdb00
    // Adds a line to the beta comment file named in Morrowind.ini. Working name.
    void WriteBetaComment();                                         // 0x0050e880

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
extern int g_iScriptOpCode;   // 0x007a91c4

// How many script functions have names; the compiler checks the table is
// complete (0x11BD) when it starts.
extern int g_iScriptFunctionNameCount;   // 0x007aaa24

class ScriptCompiler {
public:
    ScriptCompiler();                  // 0x004f7260
    ~ScriptCompiler();                 // 0x004f72c0
    bool compileFunction(int function);   // 0x004f73e0
    bool Compile(const char* pcText);     // 0x004f7350: working name

    // Reading the source: the next command line (false at the end), the
    // "object->" prefix of a command, and the command's opcode (0xFFFF if none).
    bool ReadLine();                   // 0x004fce50: working name
    void ParseReference();             // 0x004fcf90: working name
    int ParseFunctionName();           // 0x004fcd10
    // Compiler helpers (defined in script_parser.cpp).
    int ParseArgument();               // 0x004fd0c0: next argument into m_acTokenBuffer, returns its length
    char ParseVariableReference(int* pIndex, int bFlag);   // 0x004fc900
    int GetVariableType(const char* pcName);               // 0x004fc090: compiles into m_acCommandBuffer, returns the size (0 on failure)
    int ParseExpression();             // 0x004fbf20
    int ParseFloatExpression();        // 0x004fbfe0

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
extern char g_bScriptErrorReported;  // 0x007cec10
// A script command's long and short names and its opcode.
struct ScriptCommandName {
    const char* m_pcName;
    const char* m_pcShortName;
    int m_iOpCode;
};
extern ScriptCommandName g_akScriptStatements[66];    // 0x007a9228: working name
extern ScriptCommandName g_akScriptFunctions[445];    // 0x007a9540: working name
extern const char* g_pcScriptReferenceOperator;       // 0x007a92b8: "->"; working name

// The interpreter's state while a script runs. Working names.
extern int g_iScriptProgramCounter;            // 0x007cebb0: offset of the next instruction in the machine code
extern int g_iScriptSkipCount;                 // 0x007cebcc: instructions left to skip, after a condition that failed
// The operand of the instruction being run.
extern int g_iScriptBranchLength;              // 0x007cebc0: how many instructions a failed condition skips
extern char g_cScriptOperandType;              // 0x007ceba8: 's', 'l' or 'f' for a local variable, 'S', 'L' or 'F' for a global
extern int g_iScriptOperand;                   // 0x007cebb4: the local variable's index, the GlobalVariable, or a number
extern Reference* g_pScriptVariableReference;  // 0x007cec04: whose local variable it is, when not the running script's
extern Script* g_pScriptVariableScript;        // 0x007cec08: the same for a global script's variable
// What the script runs on.
extern Reference* g_pScriptReference;          // 0x007cebec
extern BaseObject* g_pScriptBaseObject;        // 0x007cebf4: of g_pScriptReference
extern DialogueInfo* g_pScriptDialogueInfo;    // 0x007cebfc: the response whose result script this is
extern Reference* g_pScriptWearer;             // 0x007cebf0: for an item's script, the actor that has the item
extern NiNode* g_pScriptItemNode;              // 0x007cec18: the item's node on the wearer, if it is equipped
extern bool g_bScriptKeepUnmodified;           // 0x007cebdd: changes do not mark the reference as modified
extern bool g_bScriptFromConsole;              // 0x007cebdc: the line was typed in the console
extern int g_iScriptCompileMode;               // 0x007cec0c: SCRIPT_COMPILE_*
extern GlobalVariable* g_pScriptShownGlobal;   // 0x007cec00: the last global that Show or ShowVars printed
// If and While blocks by nesting depth.
enum {
    SCRIPT_MAX_DEPTH = 10,
    SCRIPT_BLOCK_TAKEN = 0x2                   // the block's condition has been true
};
extern int g_iScriptIfDepth;                              // 0x007cebd0
extern int g_iScriptWhileDepth;                           // 0x007cebd4
extern int g_aiScriptIfFlags[SCRIPT_MAX_DEPTH];           // 0x007cead0: SCRIPT_BLOCK_*
extern int g_aiScriptWhileFlags[SCRIPT_MAX_DEPTH];        // 0x007ce944: SCRIPT_BLOCK_*
extern int g_aiScriptWhileStarts[SCRIPT_MAX_DEPTH];       // 0x007ce91c: the While instruction's offset

// Where the text being compiled comes from. Working names.
enum {
    SCRIPT_COMPILE_CONSOLE = 1,                // errors go to the console
    SCRIPT_COMPILE_DIALOGUE = 2
};

// Prints a line in the console (WorldController's).
void ConsolePrintf(void* pWorldController, const char* pcFormat, ...);   // 0x0040f970

#endif // GAME_SCRIPT_H
