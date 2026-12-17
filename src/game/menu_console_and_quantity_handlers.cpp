// The console menu's setup and line printing, the item quantity confirm, the
// attribute pick and the contents menu's encumbrance bar. Function names are
// working names.
#include <windows.h>
#include <vector>
#include <game/game.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/statistic.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);

extern UI_ID g_idMenuConsole;                   // 0x007d2ecc
extern UI_ID g_idMenuConsole_scroll_pane;       // 0x007d2eb4
extern UI_ID g_idMenuConsole_text_input;        // 0x007d2f64
extern UI_ID g_idPartScrollPane_pane;           // 0x007d821c
extern UI_ID g_idPartDragMenu_on_end_resize;    // 0x007d7a2c
extern UI_ID g_idPartScrollPane_hide_if_unneeded;   // 0x007d81a4
extern bool g_bUnknown7B2CB4;                   // 0x007b2cb4
extern bool g_bUnknown7B2CB5;                   // 0x007b2cb5
extern int g_iConsoleBufferLines;               // 0x007b5b34
extern "C" float g_g007d2ed8;                   // 0x007d2ed8
extern "C" float g_g007d2edc;                   // 0x007d2edc
extern "C" float g_g007d2ee0;                   // 0x007d2ee0

extern "C" void __cdecl FUN_0063b5e0(Element* pElement);   // 0x0063b5e0
Element* FUN_0063cc30(Element* pElement);       // 0x0063cc30
extern "C" void UI_CreatePartHorizontalScrollPane();                 // 0x00648fd0
bool FUN_00587970(Element* pElement, UI_ID idMenu, UI_ID idPane, int iC);   // 0x00587970
void UI_SaveMenuPositionIfAny(Element* pMenu);  // 0x005b2370
void __cdecl FUN_005b29b0();                    // 0x005b29b0
void __cdecl FUN_005b25f0();                    // 0x005b25f0
bool UI_ConsoleTextInputEvent(Element* pSource, int iA, int iB, int iC, int iD);   // 0x005b23e0
bool UI_DispatchMenuEvent(Element* pSource, int iA, int iB, int iC, Element* pLast);   // 0x005b24d0
bool UI_RefreshConsoleMenu();                   // 0x005b2390
bool UI_ScrollStepEvent(Element* pSource, int iA, int iB, int iC);   // 0x00649bb0
bool UI_ConsoleFlagRows(Element* pSource, int iA, int iB, int iC, int iD);   // 0x005b2560
bool UI_IsElementOnTop(Element* pElement);      // 0x00595310
short UI_RegisterID(const char* pcName);        // 0x0058df10
void UI_ScrollSetCurrent(Element* pScroll, int iCurrent);   // 0x00649da0

static inline void SetIntProperty(Element* pElement, int iProperty, int iValue, int iType) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    pElement->SetProperty((Property)iProperty, kValue, iType);
}

void UI_SetupConsoleLayout(Element* pMenu) {    // 0x005b20e0
    g_bUnknown7B2CB4 = true;
    g_bUnknown7B2CB5 = true;
    pMenu->TimingUpdate();
    FUN_0063b5e0(pMenu);
    PropertyKey kID;
    kID.m_id = g_idMenuConsole;
    pMenu->SetProperty((Property)0xFFFF800A, *(PropertyValue*)&kID, 0x10);
    pMenu->SetText((const char*)g_pWorldController->GetGameSettingValue(0x280));
    SetIntProperty(pMenu, 0xFFFF8018, 20, 1);
    SetIntProperty(pMenu, 0xFFFF8019, 250, 1);
    SetIntProperty(pMenu, 0xFFFF802B, 250, 1);
    SetIntProperty(pMenu, 0xFFFF802C, 250, 1);
    SetIntProperty(pMenu, 0xFFFF802D, 200, 1);
    SetIntProperty(pMenu, 0xFFFF802E, 100, 1);
    SetIntProperty(pMenu, 0xFFFF802F, g_pWorldController->m_iViewWidth, 1);
    SetIntProperty(pMenu, 0xFFFF8030, g_pWorldController->m_iViewHeight, 1);
    SetIntProperty(pMenu, 0xFFFF8072, 0xFFFF80BD, 0x10);
    Element* pMain = FUN_0063cc30(pMenu);
    SetIntProperty(pMain, 0xFFFF8059, 0xFFFF80CC, 0x10);
    Element* pPane = pMenu->CreateWidget(g_idMenuConsole_scroll_pane, (int)UI_CreatePartHorizontalScrollPane, 0);
    pPane->m_fUnknown118 = 1.0f;
    pPane->m_fUnknown11C = 1.0f;
    PropertyValue kNo;
    kNo.m_iInteger = 0xFFFF80BE;
    pPane->SetProperty((Property)(unsigned short)g_idPartScrollPane_hide_if_unneeded, kNo, 0x10);
    g_bUnknown7B2CB4 = false;
    g_bUnknown7B2CB5 = false;
}

void UI_SetupConsoleMenu(Element* pElement) {   // 0x005b1f60
    Element* pMenu = pElement->GetTopLevelParent();
    if (!FUN_00587970(pMenu, g_idMenuConsole, g_idMenuConsole_scroll_pane, 0xFFFF80B4)) {
        UI_SetupConsoleLayout(pMenu);
    }
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_SaveMenuPositionIfAny, 8);
    pMenu->SetProperty((Property)0xFFFF803F, (int)FUN_005b29b0, 0x20);
    pMenu->SetProperty((Property)0xFFFF8042, (int)UI_ConsoleTextInputEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_DispatchMenuEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF803E, (int)FUN_005b25f0, 0x20);
    pMenu->SetProperty((Property)0xFFFF8044, (int)UI_RefreshConsoleMenu, 0x20);
    pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_on_end_resize, (int)UI_ConsoleFlagRows, 0x20);
    SetIntProperty(pMenu, 0xFFFF80B3, 0xFFFF80BD, 0x10);
    Element* pScroll = pMenu->Get58(g_idMenuConsole_scroll_pane);
    Element* pPane = pScroll->Get58(g_idPartScrollPane_pane);
    SetIntProperty(pPane, 0xFFFF8061, 0xFFFF80BD, 0x10);
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pMenu;
    g_iConsoleBufferLines = GetPrivateProfileIntA("General", "ConsoleBuffer", 100, ".\\Morrowind.ini");
}

static inline void SetRed(Element* pElement, float fValue) {
    pElement->m_fRed = fValue;
    pElement->m_bFlagColourChanged = true;
}
static inline void SetGreen(Element* pElement, float fValue) {
    pElement->m_fGreen = fValue;
    pElement->m_bFlagColourChanged = true;
}
static inline void SetBlue(Element* pElement, float fValue) {
    pElement->m_fBlue = fValue;
    pElement->m_bFlagColourChanged = true;
}

struct TooltipElement {
    Element* SetText(short sProperty, const char* pcText, int iFirst, int iSecond);   // 0x00588be0
};

void UI_PrintConsoleLine(const char* pcText, bool bDefaultColour) {   // 0x005b2c20
    Element* pMenu = UI_FindMenu(g_idMenuConsole);
    if (pMenu) {
        Element* pScroll = pMenu->Get58(g_idMenuConsole_scroll_pane);
        Element* pPane = pScroll->Get58(g_idPartScrollPane_pane);
        while (pPane->m_vChildren.size() > g_iConsoleBufferLines) {
            Element* pOldest = pPane->m_vChildren[0];
            if (pOldest) delete pOldest;
        }
        Element* pLine = ((TooltipElement*)pPane)->SetText(UI_RegisterID("console_line"), pcText, 0, 0);
        SetIntProperty(pLine, 0xFFFF8035, 0xFFFF80CD, 0x10);
        SetIntProperty(pLine, 0xFFFF8016, 1, 1);
        if (bDefaultColour == true) {
            SetRed(pLine, g_g007d2ed8);
            SetGreen(pLine, g_g007d2edc);
            SetBlue(pLine, g_g007d2ee0);
        }
        Element* pInput = pMenu->Get58(g_idMenuConsole_text_input);
        if (pInput) {
            SetIntProperty(pInput, 0xFFFF80B4, 0xFFFF80B4, 0x10);
            delete pInput;
        }
        if (pMenu->m_bVisibleAtLastUpdate && UI_IsElementOnTop(pMenu)) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pMenu;
        }
        UI_ScrollSetCurrent(pScroll, 0x3FFFFFFF);
    }
}

extern UI_ID g_idMenuInventorySelect;           // 0x007d3c14
extern UI_ID g_idMenuInventorySelect_object;    // 0x007d3b7a
extern UI_ID g_idMenuInventorySelect_count;     // 0x007d3bce
extern UI_ID g_idMenuInventorySelect_func;      // 0x007d3c68
extern UI_ID g_idMenuInventorySelect_object_refr;   // 0x007d3c96
struct SelectionWorld {
    void Select(void* pObject, int iCount, int iFlag);   // 0x00411050: working name
};
struct ContainerRecordView {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void OnClose(Reference* pReference, int iFlag);   // 0x160
};
struct RecordKind {
    int GetCount();                             // 0x004ee8b0 (folded): the first field
};
struct TaggedRecord {
    int m_iField0;
    RecordKind m_kTag;                          // +0x04
};
typedef void (__cdecl* SelectCallback)(Element* pSource, int iKey, int iA, int iB, Element* pElement);

bool UI_ConfirmItemQuantity() {                 // 0x005d3b60
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (!pMenu) return true;
    PropertyKey kObject;
    kObject.m_id = g_idMenuInventorySelect_object;
    void* pObject = pMenu->GetProperty(kObject, 8, 0, 0).m_pPointer;
    int iCount = UI_GetQuantityAmount();
    pMenu->SetProperty((Property)(unsigned short)g_idMenuInventorySelect_count, iCount, 1);
    ((SelectionWorld*)g_pWorldController)->Select(pObject, 1, 0);
    SelectCallback pCallback = (SelectCallback)pMenu->GetProperty((unsigned short)g_idMenuInventorySelect_func, 0x20, 0, 0).m_pPointer;
    if (pCallback) pCallback(pMenu, 0xFFFF80B4, 0, 0, pMenu);
    Element* pOpen = UI_FindMenu(g_idMenuInventorySelect);
    if (pOpen) {
        pMenu = UI_FindMenu(g_idMenuInventorySelect);
        UI_SaveMenuPosition(pMenu, 0);
        PropertyKey kRefr;
        kRefr.m_id = g_idMenuInventorySelect_object_refr;
        Reference* pReference = (Reference*)pMenu->GetProperty(kRefr, 8, 0, 0).m_pPointer;
        if (pReference) {
            if (((TaggedRecord*)pReference->m_pBaseObject)->m_kTag.GetCount() == 0x544E4F43) {
                ((ContainerRecordView*)pReference->m_pBaseObject)->OnClose(pReference, 0);
            }
        }
        delete pOpen;
    }
    return true;
}

extern UI_ID g_idMenuAttributesList;            // 0x007d2478
extern UI_ID g_idMenuAttributesList_Brick;      // 0x007d2510
extern UI_ID g_idMenuAttributesList_ListNumber;   // 0x007d2504
extern UI_ID g_idMenuSpellmaking_Value;         // 0x007d694c
extern UI_ID g_idMenuSpellmaking_Start;         // 0x007d6894
extern UI_ID g_idMenuSpellmaking_Effect;        // 0x007d698e
extern UI_ID g_idMenuEnchantment_Effect;        // 0x007d36ba
void __cdecl FUN_0061a9c0(void* pEffect, Element* pBrick, int iA, int iB, int iC);   // 0x0061a9c0

bool UI_PickListedAttribute(Element* pSource) {   // 0x005a0610
    Element* pMenu = UI_FindMenu(g_idMenuAttributesList);
    if (pMenu) {
        PropertyKey kBrick = *(PropertyKey*)&g_idMenuAttributesList_Brick;
        Element* pBrick = (Element*)pMenu->GetProperty(kBrick, 8, 0, 0).m_pPointer;
        PropertyKey kNumber = *(PropertyKey*)&g_idMenuAttributesList_ListNumber;
        int iNumber = pSource->GetProperty(kNumber, 1, 0, 0).m_iInteger;
        pBrick->SetProperty((Property)(unsigned short)g_idMenuSpellmaking_Value, iNumber, 1);
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pBrick->SetProperty((Property)(unsigned short)g_idMenuSpellmaking_Start, kOne, 1);
        pBrick->GetTopLevelParent()->TimingUpdate();
        PropertyKey kEffect;
        kEffect.m_id = g_idMenuSpellmaking_Effect;
        void* pEffect = pBrick->GetProperty(kEffect, 8, 0, 0).m_pPointer;
        if (!pEffect) {
            PropertyKey kEnchant;
            kEnchant.m_id = g_idMenuEnchantment_Effect;
            pEffect = pBrick->GetProperty(kEnchant, 8, 0, 0).m_pPointer;
        }
        PropertyKey kList = *(PropertyKey*)&g_idMenuAttributesList_ListNumber;
        int iListed = pSource->GetProperty(kList, 1, 0, 0).m_iInteger;
        FUN_0061a9c0(pEffect, pBrick, -1, iListed, 0);
        Element* pList = UI_FindMenu(g_idMenuAttributesList);
        if (pList) delete pList;
    }
    return true;
}

extern UI_ID g_idMenuContents;                  // 0x007d3098
extern UI_ID g_idMenuContents_Actor;            // 0x007d3024
extern UI_ID g_idMenuContents_EncumbranceBar;   // 0x007d304a
extern UI_ID g_idMenuContents_CompanionValue;   // 0x007d30c0
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8
extern UI_ID g_idPartFillbar_max;               // 0x007d7ad6
extern bool g_bCompanionShare;                  // 0x007d318c
extern float g_fCompanionValue;                 // 0x007d3188

void UI_UpdateContentsEncumbrance() {           // 0x005b7830
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    if (pMenu) {
        bool bPending = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        PropertyKey kActor = *(PropertyKey*)&g_idMenuContents_Actor;
        MobileActor* pActor = (MobileActor*)pMenu->GetProperty(kActor, 8, 0, 0).m_pPointer;
        Statistic* pEncumbrance = &pActor->m_kEncumbrance;
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        Element* pBar = pMenu->Get58(g_idMenuContents_EncumbranceBar);
        if (pBar) {
            if (pEncumbrance->GetCurrent() >= 0.0f) {
                PropertyValue kCurrent;
                kCurrent.m_fFloat = pEncumbrance->GetCurrent();
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCurrent, 2);
            } else {
                PropertyValue kZero;
                kZero.m_iInteger = 0;
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kZero, 1);
            }
            PropertyValue kMax;
            kMax.m_fFloat = pEncumbrance->GetBase();
            pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
            if (g_bCompanionShare) {
                Element* pValue = pMenu->Get58(g_idMenuContents_CompanionValue);
                if (pValue) {
                    sprintf(pcBuffer, "%d", (int)g_fCompanionValue);
                    pValue->SetText(pcBuffer);
                }
            }
            if (!bPending) pMenu->PerformLayout(1);
        }
    }
}
