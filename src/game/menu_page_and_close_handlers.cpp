// Small menu handlers: page turning, closing, message answers, an option
// toggle, an event dispatcher and the skills menu refresh. Function and member names are working names unless a header
// already has them.
#include <game/ui.h>

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char* pcSection,
    const char* pcKey, const char* pcValue, const char* pcFile);
extern "C" __declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);

struct MenuSoundPlayer {
    void Play(const char* pcName, int iFirst, int iSecond, int iVolume, float fPitch, int iThird);   // 0x0048bcb0
};
struct MenuData {
    char m_pad00[0x290];
    unsigned char m_ucVolumeMaster;             // +0x290
    char m_pad291[7];
    unsigned char m_ucVolumeEffects;            // +0x298
};
struct MenuGame {
    char m_pad00[0x34];
    MenuData* m_pAudio;                         // +0x34
    const char* GetSettingText(int iID);        // 0x0040f930
};
extern MenuGame* g_pMenuGame;                   // 0x007c67dc
extern MenuSoundPlayer* g_pMenuSounds;          // 0x007c67e0

class MenuElement : public Element {
public:
    void SetText(const char* pcText);           // 0x0058ad30
    void BringToFront();                        // 0x00583400
};

extern UI_ID g_idMenuBook;                      // 0x007d2a18
extern UI_ID g_idMenuSkills;                    // 0x007d65bc
extern int g_iBookPage;                         // 0x007d2b20
extern bool g_bOptionJoystickXTurns;                 // 0x007d16dc
void __cdecl ShowBookPage(Element* pMenu, int iPage, int iUnknown);   // 0x005ad6f0
Element* __cdecl CreateSkillsMenu(UI_ID id);    // 0x00595400
void __cdecl FillSkillsMenu(Element* pMenu);    // 0x0061d380
void __cdecl LoadMenuPosition(Element* pMenu, int iUnknown);   // 0x005972c0

static inline void PlayPageSound(const char* pcName) {
    g_pMenuSounds->Play(pcName, 0, 0,
        g_pMenuGame->m_pAudio->m_ucVolumeEffects * g_pMenuGame->m_pAudio->m_ucVolumeMaster / 250, 1.0f, 0);
}

bool UI_RaiseAndSelect(Element* pSource, int iA, int iB, int iC, int iD) {      // 0x00642820
    MenuElement* pMenu = (MenuElement*)pSource->GetTopLevelParent();
    pMenu->BringToFront();
    PropertyValue kValue;
    kValue.m_iInteger = (short)0x80BD;
    pMenu->SetProperty((Property)0xFFFF801C, kValue, 0x10);
    return true;
}

bool UI_ToggleJoystickXTurns(Element* pButton) {     // 0x005bcf90
    if (pButton) {
        Element* pMenu = pButton->GetTopLevelParent();
        pMenu->TimingUpdate();
        if (g_bOptionJoystickXTurns) {
            ((MenuElement*)pButton)->SetText(g_pMenuGame->GetSettingText(0x2D5));
            g_bOptionJoystickXTurns = false;
            WritePrivateProfileStringA("General", "Joystick X Turns", "0", ".\\Morrowind.ini");
        } else {
            ((MenuElement*)pButton)->SetText(g_pMenuGame->GetSettingText(0x2D6));
            g_bOptionJoystickXTurns = true;
            WritePrivateProfileStringA("General", "Joystick X Turns", "1", ".\\Morrowind.ini");
        }
        pMenu->PerformLayout(1);
    }
    return true;
}

bool UI_BookPreviousPage() {                    // 0x005ac8c0
    if (!g_iBookPage) return true;
    g_iBookPage -= 2;
    Element* pMenu = UI_FindMenu(g_idMenuBook);
    pMenu->TimingUpdate();
    ShowBookPage(pMenu, g_iBookPage, 0);
    ShowBookPage(pMenu, g_iBookPage + 1, 0);
    PlayPageSound("Book page");
    pMenu->PerformLayout(1);
    return true;
}

void SkillsMenuEventHandler();                  // 0x00727b50

void UI_RefreshSkillsMenu() {                   // 0x0061db40
    Element* pMenu = UI_FindMenu(g_idMenuSkills);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuSkills);
        FillSkillsMenu(pMenu);
        LoadMenuPosition(pMenu, 0);
    } else {
        Element* pOpen = UI_FindMenu(g_idMenuSkills);
        if (pOpen) {
            PropertyValue kValue;
            kValue.m_iInteger = (short)0x80BD;
            pOpen->SetProperty((Property)0xFFFF801C, kValue, 0x10);
            pOpen->TimingUpdate();
            pOpen->PerformLayout(1);
        } else {
            UI_RefreshSkillsMenu();
        }
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)SkillsMenuEventHandler, 0x20);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}

extern UI_ID g_idMenuServiceWindow;                // 0x007d6f1e
extern bool g_bKeepServiceActor;                // 0x007d32d4
struct PendingActor {
    virtual ~PendingActor();
};
extern PendingActor* g_pPendingActor;           // 0x007d32d0
struct ActorList {
    void* Find(void* pData);                    // 0x0047e780
    void RemoveNode(void* pNode);               // 0x0047e610
};
struct ActorRecords {
    char m_pad00[0x24];
    ActorList* m_pActors;                       // +0x24
};
struct ActorRoot {
    ActorRecords* m_pRecords;
};
extern ActorRoot* g_pActorRoot;                 // 0x007c67e0
const char* __cdecl UI_GetIDName(UI_ID id);     // 0x0057b220
void __cdecl DebugTrace(...);                   // 0x006e9a00: compiled to a bare ret
void __cdecl UI_SaveMenuPosition(Element* pMenu, int iUnknown);   // 0x00596fa0
void __cdecl LeaveServiceMode(int iUnknown);    // 0x00595270

bool UI_CloseServiceMenu() {                    // 0x0062eb40
    Element* pMenu = UI_FindMenu(g_idMenuServiceWindow);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuServiceWindow));
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    if (!g_bKeepServiceActor) {
        ActorList* pList = g_pActorRoot->m_pRecords->m_pActors;
        PendingActor* pActor = g_pPendingActor;
        pList->RemoveNode(pList->Find(pActor));
        // As in the original: the second delete only ever sees a null.
        if (pActor) delete pActor;
        else delete g_pPendingActor;
    }
    g_pPendingActor = 0;
    LeaveServiceMode(0);
    return true;
}

typedef bool (*MenuEventHandler)(Element*, int, int, int, Element*);
extern UI_ID g_idMenuConsole;         // 0x007d2ecc
struct RootView {
    char m_pad00[0x1C];
    struct { int m_iField0; Element* m_pTop; }* m_pList;   // +0x1C
};
struct ElementIdView {
    char m_pad00[0x14];
    UI_ID m_id;                                 // +0x14
};

static inline bool DispatchToTop(int iSecond, int iThird, int iFourth, Element* pSource) {
    Element* pTop = ((RootView*)g_pUIMainRoot)->m_pList->m_pTop;
    bool bResult = true;
    if (pSource == pTop) return bResult;
    if (pTop != UI_FindMenu(g_idMenuConsole)) {
        MenuEventHandler pfnHandler = (MenuEventHandler)pTop->GetProperty((Property)0xFFFF8043, 0x20, 0, 0).m_pPointer;
        if (pfnHandler) bResult = pfnHandler(pTop, 0xFFFF8043, iThird, iFourth, pSource);
    }
    return bResult;
}

bool UI_DispatchMenuEvent(Element* pMenu, int iSecond, int iThird, int iFourth, Element* pSource) {   // 0x005b24d0
    if (!pMenu) return false;
    if (((ElementIdView*)pMenu)->m_id != g_idMenuConsole) return true;
    return DispatchToTop(iSecond, iThird, iFourth, pSource);
}

extern UI_ID g_idMenuMessage;                   // 0x007d492c
extern UI_ID g_idMenuMessage_button_num;        // 0x007d48d4
extern UI_ID g_idMenuMessage_on_result;         // 0x007d4964
extern bool g_bMessageKeepMenuMode;             // 0x007d49e8
extern int g_iUnknown7B88C0;                    // 0x007b88c0

bool UI_AnswerMessage(Element* pButton, int iFirst, int iSecond, int iThird, int iFourth) {   // 0x005f1fe0
    Element* pMenu = pButton->GetTopLevelParent();
    PropertyKey kNumber = *(PropertyKey*)&g_idMenuMessage_button_num;
    g_iUnknown7B88C0 = pButton->GetProperty(kNumber, 1, 0, 0).m_iInteger;
    PropertyKey kResult = *(PropertyKey*)&g_idMenuMessage_on_result;
    MenuEventHandler pfnResult = (MenuEventHandler)pMenu->GetProperty(kResult, 0x20, 0, 0).m_pPointer;
    if (!g_bMessageKeepMenuMode) LeaveServiceMode((unsigned short)g_idMenuMessage);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    if (pMessage) delete pMessage;
    if (pfnResult) pfnResult(pButton, iFirst, iSecond, iThird, (Element*)iFourth);
    return true;
}

extern UI_ID g_idPartScrollBar_current;         // 0x007d8078
extern UI_ID g_idMenuRestWait_hours;            // 0x007d5a5c
extern UI_ID g_idMenuRestWait_hour_text;        // 0x007d5a64
struct ScratchBuffers {
    char* Get();                                // 0x004d51b0
};
extern ScratchBuffers g_kScratchBuffers;        // 0x007cb478

bool UI_ScrollRestHours(Element* pScroll) {     // 0x00610980
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    int iHours = pScroll->GetProperty(kCurrent, 1, 0, 0).m_iInteger + 1;
    Element* pMenu = pScroll->GetTopLevelParent();
    pMenu->TimingUpdate();
    PropertyKey kText = *(PropertyKey*)&g_idMenuRestWait_hour_text;
    Element* pText = (Element*)pMenu->GetProperty(kText, 8, 0, 0).m_pPointer;
    pMenu->SetProperty((Property)g_idMenuRestWait_hours, iHours, 1);
    char* pcBuffer = g_kScratchBuffers.Get();
    sprintf(pcBuffer, "%d", iHours);
    ((MenuElement*)pText)->SetText(pcBuffer);
    pMenu->PerformLayout(1);
    return true;
}

extern UI_ID g_idMenuInventorySelect;           // 0x007d3c14
extern UI_ID g_idMenuInventorySelect_object_refr;   // 0x007d3c96
struct SelectedType {
    int Get();                                  // 0x004ee8b0
};
struct SelectedBase {
    virtual void V00();
    int m_iType;                                // +0x04
};
struct SelectedReferenceView {
    char m_pad00[0x28];
    SelectedBase* m_pBase;                      // +0x28
};
class SelectedOwner {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87();
    virtual void SetContainer(SelectedReferenceView* pReference, int iFlag);   // 0x160
};

void UI_CloseInventorySelect() {                // 0x005d3800
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (pMenu) {
        Element* pSelect = UI_FindMenu(g_idMenuInventorySelect);
        UI_SaveMenuPosition(pSelect, 0);
        PropertyKey kKey;
        kKey.m_id = g_idMenuInventorySelect_object_refr;
        SelectedReferenceView* pReference = (SelectedReferenceView*)pSelect->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pReference && ((SelectedType*)&pReference->m_pBase->m_iType)->Get() == 'TNOC') {
            ((SelectedOwner*)pReference->m_pBase)->SetContainer(pReference, 0);
        }
        delete pMenu;
    }
}

extern UI_ID g_idMenuSave;                      // 0x007d5c20
extern UI_ID g_idMenuSave_SaveScroll;           // 0x007d5c0c
extern UI_ID g_idMenuSave_file;                 // 0x007d5bd2
struct SaveFileEntry {
    ~SaveFileEntry();                           // 0x004b4140
};
struct ElementRange {
    char m_pad00[0x1C];
    Element** m_ppFirst;                        // +0x1C
    Element** m_ppLast;                         // +0x20
};
ElementRange* __cdecl UI_GetScrollEntries(Element* pScroll);   // 0x00649ca0

void UI_CloseSaveMenu() {                       // 0x00611600
    Element* pMenu = UI_FindMenu(g_idMenuSave);
    if (pMenu) {
        ElementRange* pRange = UI_GetScrollEntries(pMenu->Get58(g_idMenuSave_SaveScroll));
        for (Element** pp = pRange->m_ppFirst; pp != pRange->m_ppLast; pp++) {
            Element* pEntry = *pp;
            PropertyKey kKey;
            kKey.m_id = g_idMenuSave_file;
            SaveFileEntry* pFile = (SaveFileEntry*)pEntry->GetProperty(kKey, 8, 0, 0).m_pPointer;
            if (pFile) delete pFile;
        }
        pMenu->RemoveProperty((Property)0xFFFF8047);
        delete pMenu;
    }
}
