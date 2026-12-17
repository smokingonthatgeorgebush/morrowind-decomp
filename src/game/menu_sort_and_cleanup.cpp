// Menu housekeeping: sorting name lists, releasing the menu owner's parts,
// and a few handlers. Function and member names are working
// names unless a header already has them.
#include <game/iterated_list.h>
#include <game/ui.h>

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* pcFirst, const char* pcSecond);

struct NamedRecord {
    const char* GetName();                      // 0x00474d00
};

void __cdecl SortRecordsByName(IteratedList* pList) {   // 0x005a8a60
    if (!pList->m_uiCount) return;
    bool bSorted;
    do {
        bSorted = true;
        if (pList->m_uiCount > 1) {
            for (unsigned int i = 1; i < pList->m_uiCount; i++) {
                NamedRecord* pFirst = (NamedRecord*)pList->GetAt(i - 1)->m_pData;
                const char* pcFirst = pFirst->GetName();
                for (unsigned int j = i; j < pList->m_uiCount; j++) {
                    NamedRecord* pSecond = (NamedRecord*)pList->GetAt(j)->m_pData;
                    if (_stricmp(pcFirst, pSecond->GetName()) > 0) {
                        pList->SwapData(pFirst, pSecond);
                        bSorted = false;
                    }
                }
            }
        }
    } while (!bSorted);
}

struct NamedObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07();
    virtual const char* GetName();              // 0x20
};

void __cdecl SortObjectsByName(IteratedList* pList) {   // 0x005ae690
    if (!pList->m_uiCount) return;
    bool bSorted;
    do {
        bSorted = true;
        if (pList->m_uiCount > 1) {
            for (unsigned int i = 1; i < pList->m_uiCount; i++) {
                NamedObject* pFirst = (NamedObject*)pList->GetAt(i - 1)->m_pData;
                const char* pcFirst = pFirst->GetName();
                for (unsigned int j = i; j < pList->m_uiCount; j++) {
                    NamedObject* pSecond = (NamedObject*)pList->GetAt(j)->m_pData;
                    if (_stricmp(pcFirst, pSecond->GetName()) > 0) {
                        pList->SwapData(pFirst, pSecond);
                        bSorted = false;
                    }
                }
            }
        }
    } while (!bSorted);
}

class VertexHolder {
public:
    ~VertexHolder();                            // 0x0058e0b0
};
class ChildHolder {
public:
    ~ChildHolder();                             // 0x0058cff0
};
class ScriptHolder {
public:
    ~ScriptHolder();                            // 0x004f72c0
};
void __cdecl DestroyMenuIds();                  // 0x0057b060

class MenuOwner {
public:
    void ReleaseParts();                        // 0x00594b60
    Element* m_pMainRoot;                       // +0x00
    Element* m_pHelpRoot;                       // +0x04
    int m_aiField08[2];
    VertexHolder* m_pVertices;                  // +0x10
    int m_iField14;
    ChildHolder* m_pChildren;                   // +0x18
    int m_iField1C;
    ScriptHolder* m_pScripts;                   // +0x20
    char m_pad24[0x268];
    void* m_pFirstBuffer;                       // +0x28C
    void* m_pSecondBuffer;                      // +0x290
};

void MenuOwner::ReleaseParts() {
    if (m_pMainRoot) delete m_pMainRoot;
    if (m_pHelpRoot) delete m_pHelpRoot;
    if (m_pVertices) delete m_pVertices;
    if (m_pChildren) delete m_pChildren;
    if (m_pScripts) delete m_pScripts;
    DestroyMenuIds();
    if (m_pFirstBuffer) operator delete(m_pFirstBuffer);
    if (m_pSecondBuffer) operator delete(m_pSecondBuffer);
}

void __cdecl DebugTrace(...);                   // 0x006e9a00: compiled to a bare ret
extern "C" int __cdecl strcmp(const char* pcFirst, const char* pcSecond);
#pragma intrinsic(strcmp)

struct ModeGame {
    const char* GetSettingText(int iID);        // 0x0040f930
};
extern ModeGame* g_pModeGame;                   // 0x007c67dc

Element* __cdecl CreateTooltipMenu(UI_ID id);   // 0x00595a40
struct TooltipElement {
    const char* GetText();                      // 0x00580bb0
    void SetText(short sProperty, const char* pcText, int iFirst, int iSecond);   // 0x00588be0
};

bool UI_ToggleYesNo(Element* pOwner, int iEvent, int iFirst, int iSecond, Element* pButton) {         // 0x005bae40
    Element* pTooltip = CreateTooltipMenu((UI_ID)0x8105);
    const char* pcYes = g_pModeGame->GetSettingText(0x1F3);
    bool bYes = strcmp(((TooltipElement*)pButton)->GetText(), pcYes) == 0;
    if (bYes) ((TooltipElement*)pTooltip)->SetText(0x80B4, g_pModeGame->GetSettingText(0x284), 0, 0);
    else ((TooltipElement*)pTooltip)->SetText(0x80B4, g_pModeGame->GetSettingText(0x285), 0, 0);
    return true;
}

struct ToggledElement {
    char m_pad00[0x34];
    unsigned int m_uiFlags;                     // +0x34
};
struct SwitchOwner {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26();
    virtual int IsLocked();                     // 0x6C
    char m_pad04[0x30];
    unsigned int m_uiFlags;                     // +0x34
};
struct SwitchParts {
    char m_pad00[0x6C];
    SwitchOwner* m_pSwitch;                     // +0x6C
};
struct SwitchPlayer {
    char m_pad00[0x560];
    ToggledElement* m_pFirst;                   // +0x560; its own parts hang off it
    char m_pad564[0x100];
    ToggledElement* m_pSecond;                  // +0x664
};
struct SwitchGame {
    SwitchPlayer* GetPlayer();                  // 0x0040ff20
};
extern SwitchGame* g_pSwitchGame;               // 0x007c67dc
void RefreshSwitches();                         // 0x0060aeb0

bool UI_UpdateSwitches(Element* pSource) {      // 0x0060b9b0
    if (pSource) {
        SwitchOwner* pSwitch = ((SwitchParts*)g_pSwitchGame->GetPlayer()->m_pFirst)->m_pSwitch;
        ToggledElement* pSecond = g_pSwitchGame->GetPlayer()->m_pSecond;
        ToggledElement* pFirst = g_pSwitchGame->GetPlayer()->m_pFirst;
        if (!pSwitch->IsLocked()) {
            pSwitch->m_uiFlags |= 1;
            pSecond->m_uiFlags |= 1;
            pFirst->m_uiFlags |= 1;
        } else {
            pSwitch->m_uiFlags &= ~1;
            pSecond->m_uiFlags &= ~1;
            pFirst->m_uiFlags &= ~1;
        }
        RefreshSwitches();
    }
    return true;
}

extern UI_ID g_idMenuSpellmaking_Effect;               // 0x007d698e
extern UI_ID g_idMenuSpellmaking_Skill;               // 0x007d6984
extern UI_ID g_idMenuSpellmaking_Attribute;               // 0x007d68fc
void __cdecl FUN_0061a9c0(void* pObject, Element* pSource, int iSkill, int iAttribute, int iFlag);   // 0x0061a9c0

bool UI_PickSpellEffect(Element* pSource) {         // 0x00621bb0
    if (pSource) {
        PropertyKey kEffect;
        kEffect.m_id = g_idMenuSpellmaking_Effect;
        if (pSource->GetProperty(kEffect, 8, 0, 0).m_pPointer) {
            PropertyKey kObject;
            kObject.m_id = g_idMenuSpellmaking_Effect;
            void* pObject = pSource->GetProperty(kObject, 8, 0, 0).m_pPointer;
            PropertyKey kSkill = *(PropertyKey*)&g_idMenuSpellmaking_Skill;
            int iSkill = pSource->GetProperty(kSkill, 1, 0, 0).m_iInteger;
            PropertyKey kAttribute = *(PropertyKey*)&g_idMenuSpellmaking_Attribute;
            int iAttribute = pSource->GetProperty(kAttribute, 1, 0, 0).m_iInteger;
            FUN_0061a9c0(pObject, pSource, iSkill, iAttribute, 1);
        }
    }
    return true;
}

extern IteratedList g_kBirthSignList;           // 0x007d4398
extern IteratedList g_kBirthSignColumnA;        // 0x007d42a8
extern IteratedList g_kBirthSignColumnB;        // 0x007d4378
extern IteratedList g_kBirthSignColumnC;        // 0x007d4428
extern IteratedList g_kBirthSignColumnD;        // 0x007d4328
struct BirthSignGroup {
    ~BirthSignGroup();                          // 0x005e14b0
    int m_iField0;
    IteratedList m_kNames;                      // +0x04
};

void __cdecl UI_ClearBirthSignLists(Element* pMenu) {   // 0x005e1400
    if (pMenu) {
        for (IteratedList::Node* p = g_kBirthSignList.GetFirst(); p; p = g_kBirthSignList.GetNext()) {
            BirthSignGroup* pGroup = (BirthSignGroup*)p->m_pData;
            for (IteratedList::Node* q = pGroup->m_kNames.GetFirst(); q; q = pGroup->m_kNames.GetNext()) {
                operator delete(q->m_pData);
            }
            pGroup->m_kNames.RemoveAll();
            if (pGroup) delete pGroup;
        }
        g_kBirthSignColumnA.RemoveAll();
        g_kBirthSignColumnB.RemoveAll();
        g_kBirthSignColumnC.RemoveAll();
        g_kBirthSignList.RemoveAll();
        g_kBirthSignColumnD.RemoveAll();
    }
}

struct OwnedEntry {
    virtual ~OwnedEntry();
};
struct IndexedEntry {
    int m_iKind;
    void* m_pData;                              // +0x04
};
extern IteratedList* g_pMagicEntries;           // 0x007d2b14
extern IteratedList* g_pMagicIndex;             // 0x007d2b10

void UI_ClearMagicLists() {                     // 0x005ad630
    if (g_pMagicEntries) {
        while (g_pMagicEntries->m_uiCount) {
            OwnedEntry* pEntry = (OwnedEntry*)g_pMagicEntries->GetFirst()->m_pData;
            if (pEntry) delete pEntry;
            g_pMagicEntries->RemoveData(pEntry);
        }
        delete g_pMagicEntries;
        g_pMagicEntries = 0;
    }
    if (g_pMagicIndex) {
        while (g_pMagicIndex->m_uiCount) {
            IndexedEntry* pEntry = (IndexedEntry*)g_pMagicIndex->GetFirst()->m_pData;
            if (pEntry->m_iKind == -1) operator delete(pEntry->m_pData);
            operator delete(pEntry);
            g_pMagicIndex->RemoveData(pEntry);
        }
        delete g_pMagicIndex;
        g_pMagicIndex = 0;
    }
}

struct ViewObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual const char* GetName();              // 0x38
};

extern IteratedList g_kBirthSignColumnD;        // 0x007d4328

void __cdecl SortColumnByName(IteratedList* pList) {   // 0x005dfbd0
    if (pList->m_uiCount) {
        IteratedList::Node* pStart = pList->GetFirst();
        while (pStart) {
            IteratedList::Node* pNext = pStart->m_pNext;
            IteratedList::Node* pBest = pStart;
            for (IteratedList::Node* p = pNext; p; p = p->m_pNext) {
                if (_stricmp(((ViewObject*)pBest->m_pData)->GetName(), ((ViewObject*)p->m_pData)->GetName()) < 0) pBest = p;
            }
            if (pBest != pStart) g_kBirthSignColumnD.SwapNodes(pStart, pBest);
            pStart = pNext;
        }
    }
}

extern UI_ID g_idMenuMap;                       // 0x007d45f2
Element* __cdecl UI_FindMenu(UI_ID id);         // 0x00595370
extern bool g_bUnknown7D5DD4;                   // 0x007d5dd4
extern UI_ID g_idMenuSave_savegame;                // 0x007d5d94
extern UI_ID g_idMenuSave;                     // 0x007d5c20
void __cdecl UI_RequestClearHelpMenu();                    // 0x00595e20
void __cdecl UI_SetPartSelectState1(Element* pElement, bool bForward);
void __cdecl UpdateTextSelectColorForState(Element* pElement, short sProperty, int iFirst, int iSecond, Element* pItem);
void __cdecl UI_SetPartSelectState4(Element* pElement, bool bForward);
void __cdecl FUN_0064ce30(Element* pElement, int iFirst, int iSecond, int iThird, Element* pOther);
void __cdecl UI_OpenInputSaveMenu(Element* pElement);

bool UI_PickSaveGame(int iFirst, int iSecond, int iThird, int iFourth, Element* pElement) {   // 0x00611890
    Element* pMenu = UI_FindMenu(g_idMenuSave);
    if (pMenu) {
        pMenu->TimingUpdate();
        g_bUnknown7D5DD4 = true;
        UI_RequestClearHelpMenu();
        PropertyKey kKey = *(PropertyKey*)&g_idMenuSave_savegame;
        void* pItem = pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pItem) {
            UI_SetPartSelectState1((Element*)pItem, false);
            UpdateTextSelectColorForState((Element*)pItem, (short)0x8032, 0, 0, (Element*)pItem);
        }
        UI_SetPartSelectState4(pElement, false);
        FUN_0064ce30(pElement, 0, 0, 0, pElement);
        PropertyValue kValue;
        kValue.m_pPointer = pElement;
        pMenu->SetProperty((Property)(unsigned short)g_idMenuSave_savegame, kValue, 8);
        UI_RequestClearHelpMenu();
        UI_OpenInputSaveMenu(pElement);
        pMenu->PerformLayout(1);
    }
    return true;
}
