// The video page of the options (MenuVideo): the row of buttons for the other pages,
// the display modes, the sliders for view distance, gamma and shadows, and OK.
#include <stdio.h>
#include <string>
#include <vector>
#include <windows.h>
#include <game/game.h>
#include <game/game_setting_ids.h>
#include <game/language.h>
#include <game/shadow_manager.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>
#include <ni/NiRenderer.h>

extern UI_ID g_idMenuVideo;                    // 0x007d7718
extern UI_ID g_idMenuVideo_Prefsbutton;        // 0x007d76f2
extern UI_ID g_idMenuVideo_Audiobutton;        // 0x007d7648
extern UI_ID g_idMenuVideo_Controls;           // 0x007d767e
extern UI_ID g_idMenuVideo_Videobutton;        // 0x007d76ba
extern UI_ID g_idMenuVideo_DisplayMesh;        // 0x007d76f0
extern UI_ID g_idMenuVideo_ListNumber;         // 0x007d7680
extern UI_ID g_idMenuVideo_RenderSlider;       // 0x007d76e4
extern UI_ID g_idMenuVideo_GamaSlider;         // 0x007d7728
extern UI_ID g_idMenuVideo_ShadowSlider;       // 0x007d7764
extern UI_ID g_idMenuVideo_Okbutton;           // 0x007d76b8
extern UI_ID g_idPartScrollBar_max;            // 0x007d7fe8
extern UI_ID g_idPartScrollBar_current;        // 0x007d8078
extern UI_ID g_idPartScrollBar_step_x;         // 0x007d80a4
extern UI_ID g_idPartScrollBar_jump_x;         // 0x007d7ff8
extern UI_ID g_idPartScrollBar_changed;        // 0x007d8054
extern Element* g_pVideoModeSelected;          // 0x007d7778: working name

void __cdecl UI_IsConsoleEvent();                    // 0x0058f790
void UI_CreateScrollBarParts(Element* pElement);     // 0x00645eb0
void __cdecl UI_SetButtonState4(Element* pElement);  // 0x00639e40
bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x00639e60
Element* UI_ScrollGetVertScrollbar(Element* pPane);              // 0x00649ce0
void UI_SetPartSelectState4(Element* pElement, int iUnknown);    // 0x0064cb20
void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);   // 0x0064cb60
bool UI_VideoAskConfirm(Element* pOwner, int iEvent, int iData0, int iData1, int iSelection);   // 0x00638350
bool UI_UpdateRenderDistance(Element* pSlider);      // 0x00638140
bool UI_VideoGammaSlider(Element* pSlider);          // 0x00638240
bool UI_ShadowSlider(Element* pElement);             // 0x00638290

class VideoGame : public Game {
public:
    // The resolutions of the display, as "width x height". Working name.
    std::vector<std::string>& GetDisplayModes();     // 0x00429d30
};

// Settings that game_setting_ids.h does not list yet.
enum {
    GMST_sFull = 0x048, GMST_sVideo = 0x04E, GMST_sAudio = 0x04F, GMST_sControls = 0x050, GMST_sPrefs = 0x051,
    GMST_sRender_Distance = 0x05E, GMST_sNear = 0x05F, GMST_sFar = 0x060, GMST_sGamma_Correction = 0x061,
    GMST_sLight_Gamma = 0x062, GMST_sDark_Gamma = 0x063, GMST_sShadowText = 0x1C5, GMST_sVideoWarning = 0x34C
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

#define MIN_VIEW_DISTANCE 2500.0f
#define MAX_VIEW_DISTANCE 7168.0f

// What the game expands in this file; the copies that are called are in other files.
inline void Element::SetText(const char* pcText) {
    SetTextString(pcText);
}

UI_ID UI_LookUpID(std::string kName, int iUnknown);   // 0x0057b290

inline UI_ID UI_RegisterID(const char* pcName) {
    if (!pcName) return UI_RegisterID(" ");
    return UI_LookUpID(pcName, 0);
}

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline Element* AddLabel(Element* pParent, const char* pcName, const char* pcText) {
    return pParent->CreateLabel(UI_RegisterID(pcName), pcText, false, false);
}

static inline void SetPart(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

bool HasWaterRendererCapability();                    // 0x00638330

// The row under a slider, with a name at each end.
static inline Element* AddSliderEndsRow(Element* pParent) {
    Element* pRow = pParent->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    return pRow;
}

static inline void SetWidthProportional(Element* pElement, float fShare) {
    pElement->m_fWidthProportional = fShare;
}

static inline ShadowManager* GetShadowManager() {
    return g_pWorldController->m_pShadowManager;
}

static inline void SetShadowCount(int iCount) {
    GetShadowManager()->m_sUnknown14 = (short)iCount;
    if ((unsigned int)g_pWorldController->m_bShadows == 0 && iCount > 0) {
        g_pWorldController->m_bShadows = iCount;
        GetShadowManager()->SetUseRealtimeShadows(true);
        return;
    }
    if ((unsigned int)g_pWorldController->m_bShadows > 0 && iCount == 0) {
        g_pWorldController->m_bShadows = iCount;
        GetShadowManager()->SetUseRealtimeShadows(iCount != 0);
        return;
    }
    g_pWorldController->m_bShadows = iCount;
}

static inline void TurnShadowsOff() {
    g_pWorldController->m_abFlagUnknownE4[0] = 0;
    g_pWorldController->m_bShadows = 0;
    GetShadowManager()->SetUseRealtimeShadows(false);
}

static inline int GetMaximumShadows() {
    return GetPrivateProfileIntA("General", "Number of Shadows", 0, ".\\Morrowind.ini");
}

static inline void FlowDown(Element* pElement) {
    pElement->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
}

void UI_BuildVideoMenu(Element* pMenu) {   // 0x006372a0
    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuVideo, UI_CreatePartNonDragMenu, true);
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
    Element* pBlock = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pBlock, 1.0f);
    pBlock->SetAutoHeight(true);
    pBlock->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(5), 1);
    pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    Element* pButton = pBlock->CreateWidget((unsigned short)g_idMenuVideo_Prefsbutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_VideoToPrefs);
    pButton->SetText(SETTING_TEXT(GMST_sPrefs));
    pButton = pBlock->CreateWidget((unsigned short)g_idMenuVideo_Audiobutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_VideoToAudio);
    pButton->SetText(SETTING_TEXT(GMST_sAudio));
    pButton = pBlock->CreateWidget((unsigned short)g_idMenuVideo_Controls, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_VideoToControls);
    pButton->SetText(SETTING_TEXT(GMST_sControls));
    pButton = pBlock->CreateWidget((unsigned short)g_idMenuVideo_Videobutton, UI_CreatePartButton, false);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)ReturnTrueHandler);
    pButton->SetText(SETTING_TEXT(GMST_sVideo));
    UI_SetButtonState4(pButton);
    UI_WidgetButton_UpdateStateColor(pButton, UI_PROPERTY_IDLE, 0, 0, pButton);

    // The display modes.
    pBlock = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pBlock, 1.0f);
    pBlock->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(100), 1);
    Element* pPane = pBlock->CreateWidget((unsigned short)g_idMenuVideo_DisplayMesh, UI_CreatePartHorizontalScrollPane, false);
    Element* pList = WidgetScrollPane_GetContentPane(pPane);
    FlowDown(pList);
    int iViewHeight = g_pWorldController->m_iViewHeight;
    int iViewWidth = g_pWorldController->m_iViewWidth;
    int iHeight = 0;
    int iWidth = 0;
    int iNumber = 0;
    std::vector<std::string> kModes = ((VideoGame*)g_pGame)->GetDisplayModes();
    for (std::vector<std::string>::iterator itMode = kModes.begin(); itMode != kModes.end();) {
        Element* pMode = pList->CreateWidget(UI_PROPERTY_NULL, UI_CreatePartTextSelect, false);
        pMode->SetText((*itMode++).c_str());
        SetHandler(pMode, UI_PROPERTY_CLICK, (void*)UI_VideoAskConfirm);
        SetPart(pMode, g_idMenuVideo_ListNumber, iNumber);
        const char* pcMode = pMode->GetText();
        sscanf(pcMode, "%d x %d", &iWidth, &iHeight);
        iNumber += 2;
        if (iViewHeight == iHeight && iViewWidth == iWidth) {
            UI_SetPartSelectState4(pMode, 0);
            UpdateTextSelectColorForState(pMode, (Property)0, 0, 0, pMode);
            g_pVideoModeSelected = pMode;
        }
    }
    pButton = UI_ScrollGetVertScrollbar(pPane);
    if (g_pVideoModeSelected) {
        int iPosition = g_pVideoModeSelected->m_iPositionY;
        SetPart(pButton, g_idPartScrollBar_current, iPosition - pList->GetResolvedHeight());
    }

    pBlock = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pBlock, 1.0f);
    pBlock->SetAutoHeight(true);
    FlowDown(pBlock);
    pBlock->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(5), 1);
    pBlock->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(5), 1);

    // View distance.
    Element* pLabel = AddLabel(pBlock, "MenuVideo_RenderSlider_text", SETTING_TEXT(GMST_sRender_Distance));
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(3), 1);
    Element* pSlider = pBlock->CreateWidget((unsigned short)g_idMenuVideo_RenderSlider, UI_CreateScrollBarParts, false);
    SetWidthProportional(pSlider, 1.0f);
    pSlider->SetProperty((Property)(unsigned short)g_idPartScrollBar_max, FloatValue(MAX_VIEW_DISTANCE - MIN_VIEW_DISTANCE), 2);
    pSlider->SetProperty((Property)(unsigned short)g_idPartScrollBar_current, FloatValue(g_pWorldController->m_kWorldCamera.m_kCameraData.m_fFarPlaneDistance - MIN_VIEW_DISTANCE), 2);
    SetPart(pSlider, g_idPartScrollBar_step_x, 46);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 466);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_UpdateRenderDistance);
    Element* pRow = AddSliderEndsRow(pBlock);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
    AddLabel(pRow, "near", SETTING_TEXT(GMST_sNear));
    AddLabel(pRow, "far", SETTING_TEXT(GMST_sFar));

    // Gamma.
    pLabel = AddLabel(pBlock, "MenuVideo_GamaSlider_text", SETTING_TEXT(GMST_sGamma_Correction));
    pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(5), 1);
    pLabel->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(3), 1);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pSlider = pBlock->CreateWidget((unsigned short)g_idMenuVideo_GamaSlider, UI_CreateScrollBarParts, false);
    SetWidthProportional(pSlider, 1.0f);
    SetPart(pSlider, g_idPartScrollBar_max, 100);
    SetPart(pSlider, g_idPartScrollBar_current, (int)(g_pGame->m_fGamma * 100.0f - 50.0f));
    SetPart(pSlider, g_idPartScrollBar_step_x, 5);
    SetPart(pSlider, g_idPartScrollBar_jump_x, 20);
    SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_VideoGammaSlider);
    pRow = AddSliderEndsRow(pBlock);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
    AddLabel(pRow, "light", SETTING_TEXT(GMST_sDark_Gamma));
    AddLabel(pRow, "dark", SETTING_TEXT(GMST_sLight_Gamma));

    // Shadows, if the display has a stencil buffer.
    if (!HasWaterRendererCapability()) {
        TurnShadowsOff();
        AddLabel(pBlock, "MenuVideo Warning", SETTING_TEXT(GMST_sVideoWarning));
    } else {
        pLabel = AddLabel(pBlock, "MenuVideo_ShadowSlider_text", SETTING_TEXT(GMST_sShadowText));
        pLabel->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(5), 1);
        pLabel->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(3), 1);
        pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        int iMaxShadows = GetMaximumShadows();
        if ((unsigned int)g_pWorldController->m_bShadows > iMaxShadows) SetShadowCount(iMaxShadows);
        pSlider = pBlock->CreateWidget((unsigned short)g_idMenuVideo_ShadowSlider, UI_CreateScrollBarParts, false);
        SetWidthProportional(pSlider, 1.0f);
        SetPart(pSlider, g_idPartScrollBar_max, iMaxShadows);
        SetPart(pSlider, g_idPartScrollBar_current, g_pWorldController->m_bShadows);
        SetPart(pSlider, g_idPartScrollBar_step_x, 1);
        SetPart(pSlider, g_idPartScrollBar_jump_x, 2);
        SetHandler(pSlider, (Property)(unsigned short)g_idPartScrollBar_changed, (void*)UI_ShadowSlider);
        pRow = AddSliderEndsRow(pBlock);
        pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        AddLabel(pRow, "low", SETTING_TEXT(GMST_sOff));
        AddLabel(pRow, "high", SETTING_TEXT(GMST_sFull));
    }

    pBlock = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pBlock, 1.0f);
    pBlock->SetAutoHeight(true);
    FlowDown(pBlock);
    pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    pBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    pButton = pBlock->CreateWidget((unsigned short)g_idMenuVideo_Okbutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_VideoToGame);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(5), 1);
    pButton->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(42), 1);
    pButton->SetText(SETTING_TEXT(GMST_sOK));
    pMenu->PerformLayout(true);
}

bool HasWaterRendererCapability() {   // 0x00638330
    return (g_pWorldController->m_pRenderer->GetCapabilityFlags() & 0x80) > 0;
}
