// The preferences page of the options (MenuPrefs): the row of buttons for the other
// pages, four sliders and four on/off buttons.
#include <math.h>
#include <stdio.h>
#include <game/game_setting_ids.h>
#include <game/language.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuPrefs;                    // 0x007d522c
extern UI_ID g_idMenuPrefs_Prefsbutton;        // 0x007d5150
extern UI_ID g_idMenuPrefs_Audiobutton;        // 0x007d51e0
extern UI_ID g_idMenuPrefs_Controls;           // 0x007d5234
extern UI_ID g_idMenuPrefs_Videobutton;        // 0x007d5148
extern UI_ID g_idMenuPrefs_DifficultyText;     // 0x007d51a0
extern UI_ID g_idMenuPrefs_DifficultySlider;   // 0x007d51c0
extern UI_ID g_idMenuPrefs_HelpSlider;         // 0x007d517c
extern UI_ID g_idMenuPrefs_trans_slider;       // 0x007d5168
extern UI_ID g_idMenuPrefs_Aislider;           // 0x007d512c
extern UI_ID g_idMenuPrefs_QuickSavebutton;    // 0x007d514a
extern UI_ID g_idMenuPrefs_Attackbutton;       // 0x007d51a8
extern UI_ID g_idMenuPrefs_Subtitlebutton;     // 0x007d51cc
extern UI_ID g_idMenuPrefs_CursorOffbutton;    // 0x007d5140
extern UI_ID g_idMenuPrefs_Okbutton;           // 0x007d5118
extern UI_ID g_idPartScrollBar_max;            // 0x007d7fe8
extern UI_ID g_idPartScrollBar_current;        // 0x007d8078
extern UI_ID g_idPartScrollBar_step_x;         // 0x007d80a4
extern UI_ID g_idPartScrollBar_jump_x;         // 0x007d7ff8
extern UI_ID g_idPartScrollBar_changed;        // 0x007d8054

void __cdecl UI_IsConsoleEvent();                    // 0x0058f790
void UI_CreateScrollBarParts(Element* pElement);     // 0x00645eb0
void __cdecl UI_SetButtonState4(Element* pElement);  // 0x00639e40
bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x00639e60
bool UI_DifficultySlider();                          // 0x00602300
bool UI_PrefsHelpSlider(Element* pElement);          // 0x00595f30
bool UI_OnTransparencySlider();                      // 0x00602030
bool UI_PrefsAISlider();                             // 0x00602170

// Settings that game_setting_ids.h does not list yet.
enum {
    GMST_sFull = 0x048, GMST_sVideo = 0x04E, GMST_sAudio = 0x04F, GMST_sControls = 0x050, GMST_sPrefs = 0x051,
    GMST_sNear = 0x05F, GMST_sFar = 0x060, GMST_sTransparency_Menu = 0x06F, GMST_sMenu_Help_Delay = 0x070,
    GMST_sAIDistance = 0x071, GMST_sQuick_Save = 0x1C4, GMST_sFast = 0x2CD, GMST_sSlow = 0x2CE,
    GMST_sBestAttack = 0x2CF, GMST_sSubtitles = 0x2D0, GMST_sCursorOff = 0x2D2, GMST_sEasy = 0x371, GMST_sHard = 0x372
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

// The difficulty runs from -1 to 1, its slider from 0 to 180.
static inline float DifficultyAboveMinimum() {
    return g_pWorldController->m_fDifficulty + 1.0f;
}

static inline void SetPart(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

void UI_BuildPrefsMenu(Element* pMenu) {   // 0x00600fd0
    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuPrefs, UI_CreatePartNonDragMenu, true);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(390), 1);
    switch (GetGameLanguage()) {
    case LANGUAGE_GERMAN:
        pMenu->SetWidth(392);
        break;
    default:
        pMenu->SetWidth(312);
        break;
    }
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (void*)UI_IsConsoleEvent);

    // The pages.
    Element* pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(10), 1);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    Element* pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Prefsbutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)ReturnTrueHandler);
    pButton->SetText(SETTING_TEXT(GMST_sPrefs));
    UI_SetButtonState4(pButton);
    UI_WidgetButton_UpdateStateColor(pButton, UI_PROPERTY_IDLE, 0, 0, pButton);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Audiobutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToAudio);
    pButton->SetText(SETTING_TEXT(GMST_sAudio));
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Controls, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToControls);
    pButton->SetText(SETTING_TEXT(GMST_sControls));
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Videobutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToVideo);
    pButton->SetText(SETTING_TEXT(GMST_sVideo));

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);

    // Difficulty.
    char* pcText = g_kThreadSafeStringBuffer.Get();
    sprintf(pcText, "%s (%d)", SETTING_TEXT(GMST_sDifficulty), (int)(g_pWorldController->m_fDifficulty * 100.0f));
    Element* pLabel = pMenu->CreateLabel((unsigned short)g_idMenuPrefs_DifficultyText, pcText, false, false);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(0), 1);
    Element* pSlider = pMenu->CreateWidget((unsigned short)g_idMenuPrefs_DifficultySlider, UI_CreateScrollBarParts, false);
    pSlider->m_fWidthProportional = 1.0f;
    pSlider->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    pSlider->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetPart(pSlider, g_idPartScrollBar_max, 180);
    SetPart(pSlider, g_idPartScrollBar_current, (int)(DifficultyAboveMinimum() * 90.0f));
    SetPart(pSlider, g_idPartScrollBar_step_x, 1);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 25);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_DifficultySlider);
    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sEasy), false, false);
    Element* pGap = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pGap->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sHard), false, false);

    pGap = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pGap->SetAutoHeight(true);
    // Help delay.
    pLabel = pMenu->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sMenu_Help_Delay), false, false);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    pSlider = pMenu->CreateWidget((unsigned short)g_idMenuPrefs_HelpSlider, UI_CreateScrollBarParts, false);
    pSlider->m_fWidthProportional = 1.0f;
    pSlider->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    pSlider->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetPart(pSlider, g_idPartScrollBar_max, 100);
    SetPart(pSlider, g_idPartScrollBar_current, (int)floor((g_pWorldController->m_fHelpDelay / 2.0f) * 100.0f));
    SetPart(pSlider, g_idPartScrollBar_step_x, 1);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 25);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_PrefsHelpSlider);
    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sFast), false, false);
    pGap = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pGap->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSlow), false, false);

    // Menu transparency.
    pLabel = pMenu->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sTransparency_Menu), false, false);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(5), 1);
    pSlider = pMenu->CreateWidget((unsigned short)g_idMenuPrefs_trans_slider, UI_CreateScrollBarParts, false);
    pSlider->m_fWidthProportional = 1.0f;
    pSlider->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    pSlider->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetPart(pSlider, g_idPartScrollBar_max, 100);
    SetPart(pSlider, g_idPartScrollBar_current, (int)(g_pWorldController->m_fMenuAlpha * 100.0f));
    SetPart(pSlider, g_idPartScrollBar_step_x, 1);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 20);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_OnTransparencySlider);
    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sFull), false, false);
    pGap = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pGap->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sNone), false, false);

    // AI distance.
    pLabel = pMenu->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sAIDistance), false, false);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    if (g_pWorldController->m_fAIDistanceScale > 1.0f) g_pWorldController->m_fAIDistanceScale = 1.0f;
    if (g_pWorldController->m_fAIDistanceScale < 0.0f) g_pWorldController->m_fAIDistanceScale = 0.0f;
    pSlider = pMenu->CreateWidget((unsigned short)g_idMenuPrefs_Aislider, UI_CreateScrollBarParts, false);
    pSlider->m_fWidthProportional = 1.0f;
    pSlider->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(1), 1);
    pSlider->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetPart(pSlider, g_idPartScrollBar_max, 100);
    SetPart(pSlider, g_idPartScrollBar_current, (int)(g_pWorldController->m_fAIDistanceScale * 100.0f));
    SetPart(pSlider, g_idPartScrollBar_step_x, 1);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 20);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_PrefsAISlider);
    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sNear), false, false);
    pGap = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pGap->SetAutoHeight(true);
    pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sFar), false, false);

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->m_iBorderAllSides = 4;
    pRow->m_iBorderBottom = 0;
    pRow->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_QuickSavebutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToggleQuickSaveWhenResting);
    if (g_pWorldController->m_bQuickSaveWhenResting) {
        pButton->SetText(SETTING_TEXT(GMST_sOn));
    } else {
        pButton->SetText(SETTING_TEXT(GMST_sOff));
    }
    pButton->m_iBorderAllSides = 2;
    pButton->m_iBorderTop = 5;
    pButton->m_iBorderRight = 8;
    pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sQuick_Save), false, false);
    pLabel->m_iBorderTop = 5;
    pLabel->m_iBorderAllSides = 2;

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->m_iBorderAllSides = 4;
    pRow->m_iBorderTop = 2;
    pRow->m_iBorderBottom = 0;
    pRow->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Attackbutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToggleUseBestAttack);
    if (g_pWorldController->m_bUseBestAttack) {
        pButton->SetText(SETTING_TEXT(GMST_sOn));
    } else {
        pButton->SetText(SETTING_TEXT(GMST_sOff));
    }
    pButton->m_iBorderRight = 8;
    pButton->m_iBorderAllSides = 2;
    pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sBestAttack), false, false);
    pLabel->m_iBorderAllSides = 2;

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->m_iBorderAllSides = 4;
    pRow->m_iBorderTop = 2;
    pRow->m_iBorderBottom = 0;
    pRow->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Subtitlebutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToggleSubtitles);
    if (g_pWorldController->m_bShowSubtitles) {
        pButton->SetText(SETTING_TEXT(GMST_sOn));
    } else {
        pButton->SetText(SETTING_TEXT(GMST_sOff));
    }
    pButton->m_iBorderAllSides = 2;
    pButton->m_iBorderRight = 8;
    pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSubtitles), false, false);
    pLabel->m_iBorderAllSides = 2;

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    pRow->m_iBorderAllSides = 4;
    pRow->m_iBorderTop = 2;
    pRow->m_iBorderBottom = 0;
    pRow->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_CursorOffbutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToggleCursorOff);
    if (g_pWorldController->m_bCursorOff) {
        pButton->SetText(SETTING_TEXT(GMST_sOff));
    } else {
        pButton->SetText(SETTING_TEXT(GMST_sOn));
    }
    pButton->m_iBorderRight = 8;
    pButton->m_iBorderAllSides = 2;
    pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sCursorOff), false, false);
    pLabel->m_iBorderAllSides = 2;
    pGap = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pGap->m_fWidthProportional = 1.0f;
    pButton = pRow->CreateWidget((unsigned short)g_idMenuPrefs_Okbutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PrefsToGame);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(1), 1);
    pButton->SetText(SETTING_TEXT(GMST_sOK));
}
