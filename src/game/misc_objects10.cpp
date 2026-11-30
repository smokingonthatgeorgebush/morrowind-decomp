// WorldController global scripts and timestamp, spell lists, process manager.
#include <mw/common.h>

class ListNode {
public:
    char m_pad00[8];
    void* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first (moves the cursor)
    ListNode* FUN_0047e720();   // next
    void FUN_0047e360(void* pData);   // add
    char m_pad00[0x10];
    ListNode* m_pCursor;   // +0x10
};

class Reference;
class Script {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5(int iUnknown);   // vtable +0x14
    void FUN_005028a0(Reference* pReference, int iUnknown1, int iUnknown2, int iUnknown3);   // run
};
struct GlobalScript {
    Reference* m_pReference;   // +0x00
    Script* m_pScript;         // +0x04
};
class MenuController {
public:
    char m_pad00[0x24];
    unsigned int m_uiFlags;   // +0x24
};
struct GlobalVariable {
    char m_pad00[0x34];
    float m_fValue;   // +0x34
};
extern short DAT_00775e56[];   // days before each month

class WorldController {
public:
    bool IsGlobalScriptRunning(void* pScript);
    void AddGlobalScript(Script* pScript, Reference* pReference);
    float GetSimulationTimestamp();
    void ProcessGlobalScripts();
    char m_pad000[0xA8];
    GlobalVariable* m_pGvarGameHour;   // +0x0A8
    GlobalVariable* m_pGvarYear;       // +0x0AC
    GlobalVariable* m_pGvarMonth;      // +0x0B0
    GlobalVariable* m_pGvarDay;        // +0x0B4
    char m_pad0B8[0x2E4 - 0xB8];
    MenuController* m_pMenuController; // +0x2E4
    char m_pad2E8[0x338 - 0x2E8];
    StlList* m_pGlobalScripts;         // +0x338
};
extern WorldController* g_pWorldController;

bool WorldController::IsGlobalScriptRunning(void* pScript) {
    ListNode* pCursor = m_pGlobalScripts->m_pCursor;
    for (ListNode* p = m_pGlobalScripts->FUN_0047e710(); p; p = m_pGlobalScripts->FUN_0047e720()) {
        if (((GlobalScript*)p->m_pData)->m_pScript == pScript) {
            m_pGlobalScripts->m_pCursor = pCursor;
            return true;
        }
    }
    m_pGlobalScripts->m_pCursor = pCursor;
    return false;
}

// NOT MATCHING YET (0x0040fbe0): the original keeps a branch that pushes
// either the reference or 0; VC6 folds our "p ? p : 0".
void WorldController::ProcessGlobalScripts() {
    if (!(g_pWorldController->m_pMenuController->m_uiFlags & 0x400000)) {
        for (ListNode* p = m_pGlobalScripts->FUN_0047e710(); p; p = m_pGlobalScripts->FUN_0047e720()) {
            GlobalScript* pGlobal = (GlobalScript*)p->m_pData;
            pGlobal->m_pScript->FUN_005028a0(pGlobal->m_pReference ? pGlobal->m_pReference : 0, 0, 0, 0);
        }
    }
}

void WorldController::AddGlobalScript(Script* pScript, Reference* pReference) {
    ListNode* pCursor = m_pGlobalScripts->m_pCursor;
    for (ListNode* p = m_pGlobalScripts->FUN_0047e710(); p; p = m_pGlobalScripts->FUN_0047e720()) {
        if (((GlobalScript*)p->m_pData)->m_pScript == pScript) {
            m_pGlobalScripts->m_pCursor = pCursor;
            return;
        }
    }
    m_pGlobalScripts->m_pCursor = pCursor;
    GlobalScript* pGlobal = new GlobalScript;
    pGlobal->m_pScript = pScript;
    pGlobal->m_pReference = pReference;
    m_pGlobalScripts->FUN_0047e360(pGlobal);
    pScript->V5(1);
}

float WorldController::GetSimulationTimestamp() {
    return (DAT_00775e56[(int)m_pGvarMonth->m_fValue] + m_pGvarYear->m_fValue * 365.0 + m_pGvarDay->m_fValue) * 24.0 +
           m_pGvarGameHour->m_fValue;
}

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
};
class Spell {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};

class SpellList {
public:
    bool AddByObject(Spell* pSpell);
    bool m_bHasSpells;   // +0x00
    char m_pad01[3];
    StlList m_kList;     // +0x04
};

bool SpellList::AddByObject(Spell* pSpell) {
    if (pSpell->m_kType.FUN_004ee8b0() != 0x4C455053 /* SPEL */) return false;
    m_bHasSpells = true;
    for (ListNode* p = m_kList.FUN_0047e710(); p; p = m_kList.FUN_0047e720()) {
        if (p->m_pData == pSpell) return false;
    }
    m_kList.FUN_0047e360(pSpell);
    return true;
}

class CriticalSection {
public:
    void FUN_00693f00(const char* pcOwner);   // enter
    void FUN_00693f10();                       // leave
};
class AIPlanner {
public:
    void FUN_00564f90();   // check the distance to the player
};

class ProcessManager {
public:
    void CheckPlayerDist();
    char m_pad00[4];
    StlList m_kPlanners;                 // +0x04
    char m_pad18[0x1C - 0x18];
    CriticalSection m_kCriticalSection;  // +0x1C
};

void ProcessManager::CheckPlayerDist() {
    m_kCriticalSection.FUN_00693f00("ProcessManager::CheckPlayerDistance");
    ListNode* pCursor = m_kPlanners.m_pCursor;
    for (ListNode* p = m_kPlanners.FUN_0047e710(); p; p = m_kPlanners.FUN_0047e720()) {
        if (p->m_pData) ((AIPlanner*)p->m_pData)->FUN_00564f90();
    }
    m_kPlanners.m_pCursor = pCursor;
    m_kCriticalSection.FUN_00693f10();
}
