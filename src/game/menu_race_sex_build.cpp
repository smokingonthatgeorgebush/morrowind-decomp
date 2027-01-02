// Building the character creation menu for race, sex, face and hair.
// Function names are working names.
#include <string>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRaceSex;                          // 0x007d57c8
extern UI_ID g_idMenuRaceSex_Backbutton;               // 0x007d5774
extern UI_ID g_idMenuRaceSex_ChangeHairbuttonForward;  // 0x007d577c
extern UI_ID g_idMenuRaceSex_Skills;                   // 0x007d577e
extern UI_ID g_idMenuRaceSex_RaceList;                 // 0x007d5798
extern UI_ID g_idMenuRaceSex_ListNumber;               // 0x007d57b0
extern UI_ID g_idMenuRaceSex_SelectedText;             // 0x007d57bc
extern UI_ID g_idMenuRaceSex_ChangeSexbuttonBack;      // 0x007d57f0
extern UI_ID g_idMenuRaceSex_ChangeFacebuttonForward;  // 0x007d581c
extern UI_ID g_idMenuRaceSex_ChangeFacebuttonBack;     // 0x007d581e
extern UI_ID g_idMenuRaceSex_ChangeHairbuttonBack;     // 0x007d5820
extern UI_ID g_idMenuRaceSex_Okbutton;                 // 0x007d5822
extern UI_ID g_idMenuRaceSex_Head;                     // 0x007d5864
extern UI_ID g_idMenuRaceSex_ChangeSexbuttonForward;   // 0x007d588c
extern UI_ID g_idMenuRaceSex_Slider;                   // 0x007d58a8
extern UI_ID g_idMenuRaceSex_text;                     // 0x007d590c
extern UI_ID g_idPartScrollBar_max;                    // 0x007d7fe8
extern UI_ID g_idPartScrollBar_jump_x;                 // 0x007d7ff8
extern UI_ID g_idPartScrollBar_changed;                // 0x007d8054
extern UI_ID g_idPartScrollBar_current;                // 0x007d8078
extern UI_ID g_idPartScrollBar_step_x;                 // 0x007d80a4
extern float g_fRaceSexRotation;                       // 0x007d57f4

void __cdecl SortObjectsByName(IteratedList* pList);   // 0x005ae690
void __cdecl UI_IsConsoleEvent();                      // 0x0058f790
void __cdecl UI_ReleaseMenuScene(int iCreated);        // 0x0060ad80
void UI_CreateScrollBarParts(Element* pBar);           // 0x00645eb0
bool UI_UpdateSwitches(Element* pSource);              // 0x0060b9b0
bool UI_RaceSexChangeFace(Element* pSource, int iB, int iC, int iD, Element* pTarget);         // 0x0060ba40
bool UI_RaceSexChangeHair(Element* pSource, int iB, int iC, int iD, Element* pTarget);         // 0x0060bad0
bool UI_RaceSexSelectRace(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x0060bb60
bool UI_RotateRaceSexHead(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x0060c900
void UI_FinishRaceSex(Element* pElement, int iEvent, int iA, int iB, int iC);                  // 0x0060b750
bool UI_CloseRaceSexMenu(Element* pSource);            // 0x0060b700

enum {
    GMST_sRaceMenu1 = 0x2E0,   // "Appearance"
    GMST_sRaceMenu2 = 0x2E1,   // "Change Sex"
    GMST_sRaceMenu3 = 0x2E2,   // "Change Face"
    GMST_sRaceMenu4 = 0x2E3,   // "Change Hair"
    GMST_sRaceMenu5 = 0x2E4    // "Select Race"
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

// What the game expands in this file; the copies that are called are in other files.
inline void Element::SetText(const char* pcText) {
    SetTextString(pcText);
}

static inline NonDynamicData* GetRecords() {
    return g_pDataHandler->m_pNonDynamicData;
}

static inline IteratedList* GetRaces() {
    return GetRecords()->m_pRaces;
}

static inline void SetWidthProportional(Element* pElement, float fShare) {
    pElement->m_fWidthProportional = fShare;
}

static inline void SetHeightProportional(Element* pElement, float fShare) {
    pElement->m_fHeightProportional = fShare;
}

static inline const char* SettingText(int iSetting) {
    return SETTING_TEXT(iSetting);
}

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetFloat(Element* pElement, Property eProperty, float fValue) {
    pElement->SetProperty(eProperty, FloatValue(fValue), 2);
}

static inline void SetInteger(Element* pElement, Property eProperty, int iValue) {
    pElement->SetProperty(eProperty, IntegerValue(iValue), 1);
}

static inline void SetFlag(Element* pElement, Property eProperty, Property eValue) {
    pElement->SetProperty(eProperty, IntegerValue(eValue), 0x10);
}

static inline void SetHandler(Element* pElement, Property eProperty, int iHandler) {
    pElement->SetProperty(eProperty, iHandler, 0x20);
}

void UI_BuildRaceSexMenu(Element* pMenu) {   // 0x00609890
    IteratedList kRaces;
    kRaces.AddList(GetRaces());
    SortObjectsByName(&kRaces);

    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuRaceSex, UI_CreatePartNonDragMenu, true);
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent);
    pMenu->SetProperty(UI_PROPERTY_DESTROY, (int)UI_ReleaseMenuScene, 8);
    Element* pMain = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pMain->SetAutoWidth(true);
    pMain->SetAutoHeight(true);

    // The head, which turns with the slider.
    Element* pAppearance = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    pAppearance->SetAutoWidth(true);
    pAppearance->SetAutoHeight(true);
    SetFlag(pAppearance, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    SetInteger(pAppearance, UI_PROPERTY_BORDER_RIGHT, 4);
    Element* pLabel = pAppearance->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRaceMenu1), false, false);
    SetInteger(pLabel, UI_PROPERTY_BORDER, 4);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    Element* pHead = pAppearance->CreateNif((unsigned short)g_idMenuRaceSex_Head, "menu_thin_border.NIF", false);
    SetInteger(pHead, UI_PROPERTY_BORDER, 4);
    SetInteger(pHead, UI_PROPERTY_PADDING, 4);
    SetInteger(pHead, UI_PROPERTY_WIDTH, 240);
    SetInteger(pHead, UI_PROPERTY_HEIGHT, 230);
    Element* pSlider = pAppearance->CreateWidget((unsigned short)g_idMenuRaceSex_Slider, UI_CreateScrollBarParts, false);
    SetWidthProportional(pSlider, 1.0f);
    SetInteger(pSlider, UI_PROPERTY_BORDER, 4);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (int)UI_RotateRaceSexHead);
    SetInteger(pSlider, (Property)(unsigned short)g_idPartScrollBar_max, 100);
    SetInteger(pSlider, (Property)(unsigned short)g_idPartScrollBar_step_x, 2);
    SetInteger(pSlider, (Property)(unsigned short)g_idPartScrollBar_jump_x, 10);
    SetInteger(pSlider, (Property)(unsigned short)g_idPartScrollBar_current, 60);
    g_fRaceSexRotation = -6.9115f;   // what the slider's 60 stands for

    // Sex.
    Element* pRow = pAppearance->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoWidth(true);
    pRow->SetAutoHeight(true);
    Element* pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeSexbuttonBack, "menu_scroll_button_left.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_UpdateSwitches);
    Element* pMiddle = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pMiddle, 1.0f);
    pMiddle->SetAutoHeight(true);
    SetFloat(pMiddle, UI_PROPERTY_ALIGN_X, 0.5f);
    pLabel = pMiddle->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRaceMenu2), false, false);
    SetInteger(pLabel, UI_PROPERTY_FONT, 0);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeSexbuttonForward, "menu_scroll_button_right.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_UpdateSwitches);

    // Face.
    pRow = pAppearance->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoHeight(true);
    pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeFacebuttonBack, "menu_scroll_button_left.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_RaceSexChangeFace);
    pMiddle = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pMiddle, 1.0f);
    pMiddle->SetAutoHeight(true);
    SetFloat(pMiddle, UI_PROPERTY_ALIGN_X, 0.5f);
    pLabel = pMiddle->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRaceMenu3), false, false);
    SetInteger(pLabel, UI_PROPERTY_FONT, 0);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeFacebuttonForward, "menu_scroll_button_right.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_RaceSexChangeFace);

    // Hair.
    pRow = pAppearance->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoHeight(true);
    pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeHairbuttonBack, "menu_scroll_button_left.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_RaceSexChangeHair);
    pMiddle = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pMiddle, 1.0f);
    pMiddle->SetAutoHeight(true);
    SetFloat(pMiddle, UI_PROPERTY_ALIGN_X, 0.5f);
    pLabel = pMiddle->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRaceMenu4), false, false);
    SetInteger(pLabel, UI_PROPERTY_FONT, 0);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pButton = pRow->CreateNif((unsigned short)g_idMenuRaceSex_ChangeHairbuttonForward, "menu_scroll_button_right.NIF", false);
    SetInteger(pButton, UI_PROPERTY_WIDTH, 14);
    SetInteger(pButton, UI_PROPERTY_HEIGHT, 14);
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_RaceSexChangeHair);

    // The races.
    Element* pRight = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRight, 1.0f);
    pRight->SetAutoWidth(true);
    SetHeightProportional(pRight, 1.0f);
    pRight->SetAutoHeight(true);
    SetFlag(pRight, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    pLabel = pRight->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRaceMenu5), false, false);
    SetInteger(pLabel, UI_PROPERTY_BORDER, 4);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    Element* pRaceBlock = pRight->CreateBlock(UI_PROPERTY_NULL, false);
    pRaceBlock->SetWidth(316);
    pRaceBlock->SetHeight(170);
    SetFlag(pRaceBlock, UI_PROPERTY_FLOW, UI_PROPERTY_LEFT_TO_RIGHT);
    Element* pPane = pRaceBlock->CreateWidget((unsigned short)g_idMenuRaceSex_RaceList, UI_CreatePartHorizontalScrollPane, false);
    SetWidthProportional(pPane, -1.0f);
    SetHeightProportional(pPane, -1.0f);
    SetInteger(pPane, UI_PROPERTY_WIDTH, 130);
    SetInteger(pPane, UI_PROPERTY_HEIGHT, 160);
    pPane->m_iBorderAllSides = 4;
    pPane->m_iBorderLeft = 8;
    pPane->m_iBorderRight = 8;
    Element* pList = WidgetScrollPane_GetContentPane(pPane);
    SetFlag(pList, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    Race* pPlayerRace = (Race*)((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC->GetRace();
    for (IteratedList::Node* pNode = kRaces.GetFirst(); pNode; pNode = kRaces.GetNext()) {
        Race* pRace = (Race*)pNode->m_pData;
        if (pRace->m_uiFlags & 1) {
            Element* pBlock = pList->CreateBlock(UI_PROPERTY_NULL, false);
            pBlock->SetAutoWidth(true);
            pBlock->SetAutoHeight(true);
            Element* pText = pBlock->CreateWidget(UI_PROPERTY_NULL, UI_CreatePartTextSelect, false);
            pText->SetText(pRace->GetObjectID());
            SetInteger(pText, UI_PROPERTY_FONT, 0);
            SetHandler(pText, UI_PROPERTY_HELP, (int)ReturnTrueHandler);
            SetHandler(pText, UI_PROPERTY_CLICK, (int)UI_RaceSexSelectRace);
            pText->SetProperty((Property)(unsigned short)g_idMenuRaceSex_ListNumber, (int)pRace, 8);
            if (pRace == pPlayerRace) pMenu->SetProperty((Property)(unsigned short)g_idMenuRaceSex_SelectedText, (int)pText, 8);
        }
    }

    // What the selected race is like.
    Element* pSkills = pRaceBlock->CreateBlock((unsigned short)g_idMenuRaceSex_Skills, false);
    pSkills->SetWidth(160);
    pSkills->SetHeight(170);
    SetFlag(pSkills, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    Element* pDetails = pRight->CreateBlock((unsigned short)g_idMenuRaceSex_text, false);
    SetInteger(pDetails, UI_PROPERTY_BORDER, 4);
    pDetails->m_iBorderTop = 10;
    pDetails->SetWidth(200);
    pDetails->SetHeight(175);
    SetFlag(pDetails, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);

    Element* pBottom = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pBottom, 1.0f);
    pBottom->SetAutoWidth(true);
    SetHeightProportional(pBottom, 1.0f);
    pBottom->SetAutoHeight(true);
    Element* pButtons = pBottom->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pButtons, 1.0f);
    pButtons->SetAutoHeight(true);
    SetFloat(pButtons, UI_PROPERTY_ALIGN_X, 1.0f);
    pButton = pButtons->CreateWidget((unsigned short)g_idMenuRaceSex_Backbutton, UI_CreatePartButton, false);
    pButton->SetText(SettingText(GMST_sBack));
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_CloseRaceSexMenu);
    pButton = pButtons->CreateWidget((unsigned short)g_idMenuRaceSex_Okbutton, UI_CreatePartButton, false);
    pButton->SetText(SettingText(GMST_sOK));
    SetInteger(pButton, UI_PROPERTY_BORDER, 4);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_FinishRaceSex);
    pMenu->PerformLayout(true);
}
