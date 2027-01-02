// The menu in which the player makes a class: its name, specialization, two attributes
// and ten skills.
#include <string.h>
#include <game/class.h>
#include <game/data_handler.h>
#include <game/game_setting_ids.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern Class* g_pCustomClass;                        // 0x007d32d0: the one the player is making
extern UI_ID g_idMenuCreateClass;                    // 0x007d3288
extern UI_ID g_idMenuCreateClass_Class;              // 0x007d32a4
extern UI_ID g_idMenuCreateClass_NameSpace;          // 0x007d32b0
extern UI_ID g_idMenuCreateClass_Special;            // 0x007d31a8
extern UI_ID g_idMenuCreateClass_AttributeOne;       // 0x007d31f2
extern UI_ID g_idMenuCreateClass_AttributeTwo;       // 0x007d31e0
extern UI_ID g_idMenuCreateClass_MajorSkillOne;      // 0x007d328a
extern UI_ID g_idMenuCreateClass_MajorSkillTwo;      // 0x007d3198
extern UI_ID g_idMenuCreateClass_MajorSkillThree;    // 0x007d328c
extern UI_ID g_idMenuCreateClass_MajorSkillFour;     // 0x007d3220
extern UI_ID g_idMenuCreateClass_MajorSkillFive;     // 0x007d31a4
extern UI_ID g_idMenuCreateClass_MinorSkillOne;      // 0x007d3260
extern UI_ID g_idMenuCreateClass_MinorSkillTwo;      // 0x007d3222
extern UI_ID g_idMenuCreateClass_MinorSkillThree;    // 0x007d32a6
extern UI_ID g_idMenuCreateClass_MinorSkillFour;     // 0x007d31f0
extern UI_ID g_idMenuCreateClass_MinorSkillFive;     // 0x007d327c
extern UI_ID g_idMenuCreateClass_ListNumber;         // 0x007d3294
extern UI_ID g_idMenuCreateClass_skill;              // 0x007d31a6
extern UI_ID g_idMenuCreateClass_attriubte;          // 0x007d323c
extern UI_ID g_idMenuCreateClass_DescriptionButton;  // 0x007d3200
extern UI_ID g_idMenuCreateClass_Backbutton;         // 0x007d3214
extern UI_ID g_idMenuCreateClass_Okbutton;           // 0x007d327e
extern UI_ID g_idPartTextInput_length_limit;         // 0x007d82dc

enum {
    GMST_sSpecializationCombat = 0x0D,   // and the two after it
    GMST_sSkillClassMajor = 0x10,
    GMST_sSkillClassMinor = 0x11,
    GMST_sChooseClassMenu1 = 0x1F3,
    GMST_sChooseClassMenu2 = 0x1F4,
    GMST_sCreateClassMenu1 = 0x281,      // the description's button
    GMST_sCustomClassName = 0x350
};

void UI_IsConsoleEvent();                                                            // 0x0058f790
bool UI_ToggleYesNo(Element* pElement, int iA, int iB, int iC, Element* pSource);    // 0x005bae40
bool UI_AttributeOneClick(Element* pElement, int iB, int iC, int iD, int iE);        // 0x005ba5e0
bool UI_AttributeTwoClick(Element* pElement, int iB, int iC, int iD, int iE);        // 0x005ba620
bool UI_ShowSkillsFromEvent(int iA, int iB, int iC, int iD, int iE);                 // 0x005ba680
extern "C" bool R_005bae30();                        // 0x005bae30: opens the description
bool UI_CreateClassDone(Element* pSource);                                           // 0x005b9f50: the first time
void UI_CreateClassOk();                                                             // 0x005ba260: later

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

// Element::SetText (0x0058ad30), which VC6 inlines here.
static inline void SetElementText(Element* pElement, const char* pcText) {
    pElement->SetTextString(pcText);
}

static inline MenuInputController* GetMenuInput() {
    return g_pWorldController->m_pMenuController->m_pMenuInputController;
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

// One of the menu's own properties.
static inline void SetNumber(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

void UI_BuildCreateClassMenu(Element* pMenu) {   // 0x005b8d40
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuCreateClass, UI_CreatePartNonDragMenu, true);
    pMenu->m_fWidthProportional = 1.0f;
    pMenu->SetAutoHeight(true);
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (void*)UI_IsConsoleEvent);
    pMenu->SetProperty(UI_PROPERTY_REPEAT_KEYS, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    SetHandler(pMenu, UI_PROPERTY_BECOME_FRONT, (void*)ReturnTrueHandler);

    if (!g_pCustomClass) {
        g_pCustomClass = new Class;
        g_pCustomClass->Class::SetID("NEWCLASSID_CHARGEN");
        strcpy(g_pCustomClass->m_szName, SETTING_TEXT(GMST_sCustomClassName));
        g_pCustomClass->m_bPlayable = false;
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuCreateClass_Class, (int)g_pCustomClass, 8);
    g_pDataHandler->m_pNonDynamicData->FindClass("NEWCLASSID_CHARGEN");

    Element* pNameRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pNameRow->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(350), 1);
    pNameRow->SetAutoHeight(true);
    Element* pNameCaption = pNameRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sName), false, false);
    SetElementText(pNameCaption, SETTING_TEXT(GMST_sName));
    pNameCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pNameCaption->m_iBorderAllSides = 4;
    Element* pNameFrame = pNameRow->CreateNif(UI_PROPERTY_NULL, "menu_thin_border.NIF", false);
    pNameFrame->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(250), 1);
    pNameFrame->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(30), 1);
    pNameFrame->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
    pNameFrame->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pNameFrame->m_iPaddingAllSides = 4;
    pNameFrame->SetProperty(UI_PROPERTY_FOCUSABLE, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    SetNumber(pNameFrame, g_idMenuCreateClass_skill, -1);
    SetNumber(pNameFrame, g_idMenuCreateClass_attriubte, -1);
    Element* pNameInput = pNameFrame->CreateWidget(g_idMenuCreateClass_NameSpace, UI_CreatePartTextInput, false);
    if (g_pCustomClass && g_pCustomClass->GetObjectID()) SetElementText(pNameInput, g_pCustomClass->GetObjectID());
    pNameInput->SetProperty(UI_PROPERTY_FOCUSABLE, IntegerValue(UI_PROPERTY_FALSE), 0x10);
    SetNumber(pNameInput, g_idPartTextInput_length_limit, 31);
    GetMenuInput()->m_pTextInputFocus = pNameInput;

    Element* pColumns = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pColumns->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(455), 1);
    pColumns->SetAutoHeight(true);

    Element* pPicks = pColumns->CreateBlock(UI_PROPERTY_NULL, false);
    pPicks->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
    pPicks->SetAutoHeight(true);
    pPicks->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pPicks->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pPicks->m_iBorderAllSides = 4;
    Element* pSpecialCaption = pPicks->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu1), false, false);
    SetElementText(pSpecialCaption, SETTING_TEXT(GMST_sChooseClassMenu1));
    pSpecialCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    SetHandler(pSpecialCaption, UI_PROPERTY_HELP, (void*)UI_ToggleYesNo);
    SetNumber(pSpecialCaption, g_idMenuCreateClass_skill, -1);
    SetNumber(pSpecialCaption, g_idMenuCreateClass_attriubte, -1);
    pSpecialCaption->SetProperty(UI_PROPERTY_FOCUSABLE, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    Element* pSpecial = pPicks->CreateWidget(g_idMenuCreateClass_Special, UI_CreatePartTextSelect, false);
    SetElementText(pSpecial, SETTING_TEXT(GMST_sSpecializationCombat + g_pCustomClass->m_iSpecialization));
    SetHandler(pSpecial, UI_PROPERTY_CLICK, (void*)UI_ClickForwardEvent);
    SetHandler(pSpecial, UI_PROPERTY_HELP, (void*)UI_CreateClassSpecialEvent);
    SetNumber(pSpecial, g_idMenuCreateClass_skill, -1);
    SetNumber(pSpecial, g_idMenuCreateClass_attriubte, -1);
    Element* pAttributeCaption = pPicks->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu2), false, false);
    SetElementText(pAttributeCaption, SETTING_TEXT(GMST_sChooseClassMenu2));
    pAttributeCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    SetHandler(pAttributeCaption, UI_PROPERTY_HELP, (void*)UI_ToggleYesNo);
    SetNumber(pAttributeCaption, g_idMenuCreateClass_skill, -1);
    SetNumber(pAttributeCaption, g_idMenuCreateClass_attriubte, -1);
    pAttributeCaption->m_iBorderTop = 5;
    pAttributeCaption->SetProperty(UI_PROPERTY_FOCUSABLE, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    Element* pAttributeOne = pPicks->CreateWidget(g_idMenuCreateClass_AttributeOne, UI_CreatePartTextSelect, false);
    SetElementText(pAttributeOne, SETTING_TEXT(GMST_sAttributeStrength + g_pCustomClass->m_aiAttributes[0]));
    SetHandler(pAttributeOne, UI_PROPERTY_CLICK, (void*)UI_AttributeOneClick);
    SetHandler(pAttributeOne, UI_PROPERTY_HELP, (void*)UI_CreateClassAttributeEvent);
    if (GetMenuInput()->m_bChargenClassDone) {
        SetNumber(pAttributeOne, g_idMenuCreateClass_attriubte, g_pCustomClass->m_aiAttributes[0]);
    } else {
        SetNumber(pAttributeOne, g_idMenuCreateClass_attriubte, 0);
    }
    SetNumber(pAttributeOne, g_idMenuCreateClass_skill, -1);
    Element* pAttributeTwo = pPicks->CreateWidget(g_idMenuCreateClass_AttributeTwo, UI_CreatePartTextSelect, false);
    SetElementText(pAttributeTwo, SETTING_TEXT(GMST_sAttributeStrength + g_pCustomClass->m_aiAttributes[1]));
    SetHandler(pAttributeTwo, UI_PROPERTY_HELP, (void*)UI_CreateClassAttributeEvent);
    SetHandler(pAttributeTwo, UI_PROPERTY_CLICK, (void*)UI_AttributeTwoClick);
    if (GetMenuInput()->m_bChargenClassDone) {
        SetNumber(pAttributeTwo, g_idMenuCreateClass_attriubte, g_pCustomClass->m_aiAttributes[1]);
    } else {
        SetNumber(pAttributeTwo, g_idMenuCreateClass_attriubte, 1);
    }
    SetNumber(pAttributeTwo, g_idMenuCreateClass_skill, -1);

    Element* pMajor = pColumns->CreateBlock(UI_PROPERTY_NULL, false);
    pMajor->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
    pMajor->SetAutoHeight(true);
    pMajor->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMajor->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMajor->m_iBorderAllSides = 4;
    Element* pMajorCaption = pMajor->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSkillClassMajor), false, false);
    pMajorCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    Element* pMajorOne = pMajor->CreateWidget(g_idMenuCreateClass_MajorSkillOne, UI_CreatePartTextSelect, false);
    SetElementText(pMajorOne, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[1]));
    SetNumber(pMajorOne, g_idMenuCreateClass_ListNumber, 0);
    SetHandler(pMajorOne, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMajorOne, UI_PROPERTY_CLICK, (void*)UI_ShowSkillsFromEvent);
    SetNumber(pMajorOne, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[1]);
    Element* pMajorTwo = pMajor->CreateWidget(g_idMenuCreateClass_MajorSkillTwo, UI_CreatePartTextSelect, false);
    SetElementText(pMajorTwo, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[3]));
    SetNumber(pMajorTwo, g_idMenuCreateClass_ListNumber, 1);
    SetHandler(pMajorTwo, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMajorTwo, UI_PROPERTY_CLICK, (void*)UI_ShowSkillsFromEvent);
    SetNumber(pMajorTwo, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[3]);
    Element* pMajorThree = pMajor->CreateWidget(g_idMenuCreateClass_MajorSkillThree, UI_CreatePartTextSelect, false);
    SetElementText(pMajorThree, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[5]));
    SetHandler(pMajorThree, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetNumber(pMajorThree, g_idMenuCreateClass_ListNumber, 2);
    SetHandler(pMajorThree, UI_PROPERTY_CLICK, (void*)UI_ShowSkillsFromEvent);
    SetNumber(pMajorThree, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[5]);
    Element* pMajorFour = pMajor->CreateWidget(g_idMenuCreateClass_MajorSkillFour, UI_CreatePartTextSelect, false);
    SetElementText(pMajorFour, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[7]));
    SetHandler(pMajorFour, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetNumber(pMajorFour, g_idMenuCreateClass_ListNumber, 3);
    SetHandler(pMajorFour, UI_PROPERTY_CLICK, (void*)UI_ShowSkillsFromEvent);
    SetNumber(pMajorFour, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[7]);
    Element* pMajorFive = pMajor->CreateWidget(g_idMenuCreateClass_MajorSkillFive, UI_CreatePartTextSelect, false);
    SetElementText(pMajorFive, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[9]));
    SetHandler(pMajorFive, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetNumber(pMajorFive, g_idMenuCreateClass_ListNumber, 4);
    SetHandler(pMajorFive, UI_PROPERTY_CLICK, (void*)UI_ShowSkillsFromEvent);
    SetNumber(pMajorFive, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[9]);

    Element* pMinor = pColumns->CreateBlock(UI_PROPERTY_NULL, false);
    pMinor->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(155), 1);
    pMinor->SetAutoHeight(true);
    pMinor->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMinor->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMinor->m_iBorderAllSides = 4;
    Element* pMinorCaption = pMinor->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSkillClassMinor), false, false);
    pMinorCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    Element* pMinorOne = pMinor->CreateWidget(g_idMenuCreateClass_MinorSkillOne, UI_CreatePartTextSelect, false);
    SetElementText(pMinorOne, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[0]));
    SetHandler(pMinorOne, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMinorOne, UI_PROPERTY_CLICK, (void*)UI_ClassPickerEvent);
    SetNumber(pMinorOne, g_idMenuCreateClass_ListNumber, 0);
    SetNumber(pMinorOne, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[0]);
    Element* pMinorTwo = pMinor->CreateWidget(g_idMenuCreateClass_MinorSkillTwo, UI_CreatePartTextSelect, false);
    SetElementText(pMinorTwo, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[2]));
    SetHandler(pMinorTwo, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMinorTwo, UI_PROPERTY_CLICK, (void*)UI_ClassPickerEvent);
    SetNumber(pMinorTwo, g_idMenuCreateClass_ListNumber, 1);
    SetNumber(pMinorTwo, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[2]);
    Element* pMinorThree = pMinor->CreateWidget(g_idMenuCreateClass_MinorSkillThree, UI_CreatePartTextSelect, false);
    SetElementText(pMinorThree, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[4]));
    SetHandler(pMinorThree, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMinorThree, UI_PROPERTY_CLICK, (void*)UI_ClassPickerEvent);
    SetNumber(pMinorThree, g_idMenuCreateClass_ListNumber, 2);
    SetNumber(pMinorThree, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[4]);
    Element* pMinorFour = pMinor->CreateWidget(g_idMenuCreateClass_MinorSkillFour, UI_CreatePartTextSelect, false);
    SetElementText(pMinorFour, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[6]));
    SetHandler(pMinorFour, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMinorFour, UI_PROPERTY_CLICK, (void*)UI_ClassPickerEvent);
    SetNumber(pMinorFour, g_idMenuCreateClass_ListNumber, 3);
    SetNumber(pMinorFour, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[6]);
    Element* pMinorFive = pMinor->CreateWidget(g_idMenuCreateClass_MinorSkillFive, UI_CreatePartTextSelect, false);
    SetElementText(pMinorFive, SETTING_TEXT(GMST_sSkillBlock + g_pCustomClass->m_aiSkills[8]));
    SetHandler(pMinorFive, UI_PROPERTY_HELP, (void*)UI_CreateClassSkillEvent);
    SetHandler(pMinorFive, UI_PROPERTY_CLICK, (void*)UI_ClassPickerEvent);
    SetNumber(pMinorFive, g_idMenuCreateClass_ListNumber, 4);
    SetNumber(pMinorFive, g_idMenuCreateClass_skill, g_pCustomClass->m_aiSkills[8]);

    Element* pButtons = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pButtons->m_fWidthProportional = 1.0f;
    pButtons->SetAutoHeight(true);
    pButtons->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    Element* pDescription = pButtons->CreateWidget(g_idMenuCreateClass_DescriptionButton, UI_CreatePartButton, false);
    pDescription->SetProperty(UI_PROPERTY_NAME, (int)"MenuCreateClass_DescriptionButton", 8);
    SetHandler(pDescription, UI_PROPERTY_CLICK, (void*)R_005bae30);
    SetElementText(pDescription, SETTING_TEXT(GMST_sCreateClassMenu1));
    Element* pBack = pButtons->CreateWidget(g_idMenuCreateClass_Backbutton, UI_CreatePartButton, false);
    pBack->SetProperty(UI_PROPERTY_NAME, (int)"MenuCreateClass_Backbutton", 8);
    SetHandler(pBack, UI_PROPERTY_CLICK, (void*)UI_CloseCreateClassMenu);
    SetElementText(pBack, SETTING_TEXT(GMST_sBack));
    Element* pOk = pButtons->CreateWidget(g_idMenuCreateClass_Okbutton, UI_CreatePartButton, false);
    pOk->SetProperty(UI_PROPERTY_NAME, (int)"MenuCreateClass_Okbutton", 8);
    if (!GetMenuInput()->m_bChargenClassDone) SetHandler(pOk, UI_PROPERTY_CLICK, (void*)UI_CreateClassDone);
    else SetHandler(pOk, UI_PROPERTY_CLICK, (void*)UI_CreateClassOk);
    SetElementText(pOk, "Done");
    pMinor->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    SetElementText(pOk, SETTING_TEXT(GMST_sOK));
    SetNumber(pOk, g_idMenuCreateClass_skill, -1);
    SetNumber(pOk, g_idMenuCreateClass_attriubte, -1);
}
