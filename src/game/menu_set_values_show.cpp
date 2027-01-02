// The window for a magic effect's values while a spell or an enchantment is made: its range,
// magnitude, duration and area. What the effect cannot have is hidden.
#include <stdio.h>
#include <game/game_setting_ids.h>
#include <game/magic_effect.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern char g_szFormatInt775D8C[];                  // 0x00775d8c: "%d"
extern int g_aiEffectRangeNameSettings[];           // 0x007947c8: self, touch, target
extern int g_iSetValuesCastType;                    // 0x007d656c: working name; the enchantment's cast type
extern bool g_bUnknown7BA890;                       // 0x007ba890
extern UI_ID g_idMenuSetValues;                     // 0x007d6474
extern UI_ID g_idMenuSetValues_effectBrick;
extern UI_ID g_idMenuSetValues_Effect;
extern UI_ID g_idMenuSetValues_Skills;
extern UI_ID g_idMenuSetValues_Attribute;
extern UI_ID g_idMenuSetValues_NameLayout;
extern UI_ID g_idMenuSetValues_RangeLayout;
extern UI_ID g_idMenuSetValues_Range;
extern UI_ID g_idMenuSetValues_MagnitudeLayout;
extern UI_ID g_idMenuSetValues_MagLow;
extern UI_ID g_idMenuSetValues_MagLowSlider;
extern UI_ID g_idMenuSetValues_MagHigh;
extern UI_ID g_idMenuSetValues_MagHighSlider;
extern UI_ID g_idMenuSetValues_DurationLayout;
extern UI_ID g_idMenuSetValues_duration;
extern UI_ID g_idMenuSetValues_DurationSlider;
extern UI_ID g_idMenuSetValues_AreaLayout;
extern UI_ID g_idMenuSetValues_area;
extern UI_ID g_idMenuSetValues_AreaSlider;
extern UI_ID g_idMenuSetValues_Deletebutton;
extern UI_ID g_idMenuSpellmaking_Skill;
extern UI_ID g_idMenuSpellmaking_Attribute;
extern UI_ID g_idMenuSpellmaking_Area;
extern UI_ID g_idMenuSpellmaking_Duration;
extern UI_ID g_idMenuSpellmaking_MagLow;
extern UI_ID g_idMenuSpellmaking_MagHigh;
extern UI_ID g_idMenuSpellmaking_Range;
extern UI_ID g_idMenuEnchantment_Skill;
extern UI_ID g_idMenuEnchantment_Attribute;
extern UI_ID g_idMenuEnchantment_Area;
extern UI_ID g_idMenuEnchantment_Duration;
extern UI_ID g_idMenuEnchantment_MagLow;
extern UI_ID g_idMenuEnchantment_MagHigh;
extern UI_ID g_idMenuEnchantment_Range;
extern UI_ID g_idMenuEnchantment_casttype;          // 0x007d35e4
extern UI_ID g_idPartScrollBar_current;             // 0x007d8078
extern UI_ID g_idPartScrollBar_max;                 // 0x007d7fe8
extern UI_ID g_idPartScrollBar_jump_x;              // 0x007d7ff8
extern UI_ID g_idPartScrollBar_step_x;              // 0x007d80a4
extern UI_ID g_idPartScrollBar_changed;             // 0x007d8054

enum {
    GMST_sRange = 0x2AC,
    GMST_sArea = 0x2AD,
    GMST_sMagnitude = 0x2AE,
    GMST_sDuration = 0x2AF
};

enum { CAST_TYPE_CONSTANT_EFFECT = 3 };

class UI_NamedElement {
public:
    const char* GetPropertyIDName(Property eProperty, int iUnknown);   // 0x0061d240: working name
};

bool LoadMenuPosition(Element* pMenu, UI_ID id);    // 0x005972c0
void UI_BuildSetValuesMenu(Element* pMenu);         // 0x0061a690
bool UI_IconExistsForName(char* pcRecord);          // 0x005e2e00: leaves the icon's path in the string buffer
void UI_CreateScrollBarParts(Element* pElement);    // 0x00645eb0
bool UI_ShowClassKindHelp(int iA, int iB, int iC, int iD, Element* pSource);   // 0x0061c900
bool UI_SetValuesSliderChanged(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x0061b9d0: working name
bool UI_SetValuesRangeClick(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);      // 0x0061be10: working name
void TES3_UI_UpdateSpellmakingMenu();               // 0x00622020
void TES3_UI_UpdateEnchantingMenu();                // 0x005c3840

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline PropertyValue PercentValue(float fPart) {
    return FloatValue(fPart * 100.0f);
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

// One of the menu's or a part's own properties.
static inline void SetNumber(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

static inline int GetNumber(Element* pElement, UI_ID id) {
    PropertyKey kKey;
    kKey.m_id = id;
    return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

void UI_ShowSetValuesMenu(void* pRecord, Element* pBrick, int iSkill, int iAttribute, bool bExisting) {   // 0x0061a9c0
    MagicEffect* pEffect = (MagicEffect*)pRecord;
    g_iSetValuesCastType = 0;
    Element* pMenu = UI_FindMenu(g_idMenuSetValues);
    g_bUnknown7BA890 = bExisting;
    if (!pMenu) {
        pMenu = UI_CreateMenu((unsigned short)g_idMenuSetValues);
        UI_BuildSetValuesMenu(pMenu);
        LoadMenuPosition(pMenu, 0);
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuSetValues_effectBrick, (int)pBrick, 8);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuSetValues_Effect, (int)pEffect, 8);
    SetNumber(pMenu, g_idMenuSetValues_Skills, iSkill);
    SetNumber(pMenu, g_idMenuSetValues_Attribute, iAttribute);

    Element* pSpellmaking = UI_FindMenu((unsigned short)g_idMenuSpellmaking);
    Element* pEnchanting = UI_FindMenu((unsigned short)g_idMenuEnchantment);
    int iArea = 0;
    int iDuration = 1;
    int iMagnitudeLow = 0;
    int iMagnitudeHigh = 0;
    if (pSpellmaking) {
        SetNumber(pBrick, g_idMenuSpellmaking_Skill, iSkill);
        SetNumber(pBrick, g_idMenuSpellmaking_Attribute, iAttribute);
        iArea = GetNumber(pBrick, g_idMenuSpellmaking_Area);
        iDuration = GetNumber(pBrick, g_idMenuSpellmaking_Duration);
        if (!iDuration) iDuration = 1;
        iMagnitudeLow = GetNumber(pBrick, g_idMenuSpellmaking_MagLow);
        iMagnitudeHigh = GetNumber(pBrick, g_idMenuSpellmaking_MagHigh);
        ((UI_NamedElement*)pBrick)->GetPropertyIDName((unsigned short)g_idMenuSpellmaking_Range, 0);
    } else if (pEnchanting) {
        SetNumber(pBrick, g_idMenuEnchantment_Skill, iSkill);
        SetNumber(pBrick, g_idMenuEnchantment_Attribute, iAttribute);
        iArea = GetNumber(pBrick, g_idMenuEnchantment_Area);
        iDuration = GetNumber(pBrick, g_idMenuEnchantment_Duration);
        if (!iDuration) iDuration = 1;
        iMagnitudeLow = GetNumber(pBrick, g_idMenuEnchantment_MagLow);
        iMagnitudeHigh = GetNumber(pBrick, g_idMenuEnchantment_MagHigh);
        ((UI_NamedElement*)pBrick)->GetPropertyIDName((unsigned short)g_idMenuEnchantment_Range, 0);
    }

    Element* pName = pMenu->Get58((unsigned short)g_idMenuSetValues_NameLayout);
    Element* pEnchantment = UI_FindMenu((unsigned short)g_idMenuEnchantment);
    if (pEnchantment) {
        Element* pCastType = pEnchantment->Get58((unsigned short)g_idMenuEnchantment_casttype);
        if (pCastType) g_iSetValuesCastType = GetNumber(pCastType, g_idMenuEnchantment_casttype);
    }
    char* pcText = g_kThreadSafeStringBuffer.Get();
    UI_IconExistsForName((char*)pEffect);
    Element* pIcon = pName->CreateImage(UI_PROPERTY_NULL, pcText, false);
    pIcon->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(32), 1);
    pIcon->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(32), 1);
    int iName = g_aiMagicEffectNameSettings[pEffect->m_iID];
    sprintf(pcText, "%s", SETTING_TEXT(iName));
    Element* pNameLabel = pName->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
    pNameLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);

    Element* pRange = pMenu->Get58((unsigned short)g_idMenuSetValues_RangeLayout);
    pRange->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    Element* pRangeRow = pRange->CreateBlock(UI_PROPERTY_NULL, false);
    pRangeRow->m_fWidthProportional = 1.0f;
    pRangeRow->SetAutoHeight(true);
    Element* pRangeLabel = pRangeRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sRange), false, false);
    pRangeLabel->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(20), 1);
    SetHandler(pRangeLabel, UI_PROPERTY_HELP, (void*)UI_ShowClassKindHelp);
    pRangeLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    Element* pRangeValue = pRangeRow->CreateBlock(UI_PROPERTY_NULL, false);
    pRangeValue->m_fWidthProportional = 1.0f;
    pRangeValue->SetAutoHeight(true);
    pRangeValue->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
    pRangeValue->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.65f), 2);
    Element* pRangeButton = pRangeValue->CreateWidget(g_idMenuSetValues_Range, UI_CreatePartButton, false);
    if (g_iSetValuesCastType == CAST_TYPE_CONSTANT_EFFECT) {
        pRangeButton->SetText(SETTING_TEXT(g_aiEffectRangeNameSettings[0]));
    } else if ((g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_CAN_CAST_SELF)
               && !(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_CAN_CAST_TOUCH)
               && !(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_CAN_CAST_TARGET)) {
        pRangeButton->SetText(SETTING_TEXT(g_aiEffectRangeNameSettings[0]));
    } else {
        pRangeButton->SetText(SETTING_TEXT(g_aiEffectRangeNameSettings[1]));
    }
    SetHandler(pRangeButton, UI_PROPERTY_CLICK, (void*)UI_SetValuesRangeClick);
    pBrick->SetText(pRangeButton->GetText());

    Element* pMagnitude = pMenu->Get58((unsigned short)g_idMenuSetValues_MagnitudeLayout);
    pMagnitude->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    if (!(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_NO_MAGNITUDE)) {
        Element* pLow = pMagnitude->CreateBlock(UI_PROPERTY_NULL, false);
        pLow->m_fWidthProportional = 1.0f;
        pLow->SetAutoHeight(true);
        pLow->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pLow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.7f), 2);
        sprintf(pcText, g_szFormatInt775D8C, iMagnitudeLow);
        Element* pLowLabel = pLow->CreateLabel(g_idMenuSetValues_MagLow, pcText, false, false);
        SetNumber(pLowLabel, g_idMenuSetValues_MagLow, iMagnitudeLow);
        Element* pLowRow = pMagnitude->CreateBlock(UI_PROPERTY_NULL, false);
        pLowRow->m_fWidthProportional = 1.0f;
        pLowRow->SetAutoHeight(true);
        pLowRow->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pLowRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        const char* pcCaption = SETTING_TEXT(GMST_sMagnitude);
        Element* pLowRowName = pLowRow->CreateLabel(UI_RegisterID("Magnitude"), pcCaption, false, false);
        pLowRowName->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(20), 1);
        SetHandler(pLowRowName, UI_PROPERTY_HELP, (void*)UI_ShowClassKindHelp);
        pLowRowName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        Element* pLowSlider = pLowRow->CreateWidget(g_idMenuSetValues_MagLowSlider, UI_CreateScrollBarParts, false);
        pLowSlider->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(200), 1);
        SetHandler(pLowSlider, (unsigned short)g_idPartScrollBar_changed, (void*)UI_SetValuesSliderChanged);
        SetNumber(pLowSlider, g_idPartScrollBar_current, iMagnitudeLow);
        SetNumber(pLowSlider, g_idPartScrollBar_jump_x, 10);
        SetNumber(pLowSlider, g_idPartScrollBar_step_x, 1);
        if (g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_NO_MAGNITUDE) SetNumber(pLowSlider, g_idPartScrollBar_max, 100);
        else pLowSlider->SetProperty((Property)(unsigned short)g_idPartScrollBar_max, PercentValue(pEffect->m_fSize), 2);
        Element* pHigh = pMagnitude->CreateBlock(UI_PROPERTY_NULL, false);
        pHigh->m_fWidthProportional = 1.0f;
        pHigh->SetAutoHeight(true);
        pHigh->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pHigh->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.7f), 2);
        pHigh->SetProperty(UI_PROPERTY_BORDER_TOP, IntegerValue(10), 1);
        sprintf(pcText, "%s %d", SETTING_TEXT(GMST_sTo), iMagnitudeHigh);
        Element* pHighLabel = pHigh->CreateLabel(g_idMenuSetValues_MagHigh, pcText, false, false);
        SetNumber(pHighLabel, g_idMenuSetValues_MagHigh, iMagnitudeHigh);
        Element* pHighRow = pMagnitude->CreateBlock(UI_PROPERTY_NULL, false);
        pHighRow->m_fWidthProportional = 1.0f;
        pHighRow->SetAutoHeight(true);
        pHighRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        Element* pHighSlider = pHighRow->CreateWidget(g_idMenuSetValues_MagHighSlider, UI_CreateScrollBarParts, false);
        SetNumber(pHighSlider, g_idPartScrollBar_current, iMagnitudeHigh);
        if (g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_NO_MAGNITUDE) SetNumber(pHighSlider, g_idPartScrollBar_max, 100);
        else pHighSlider->SetProperty((Property)(unsigned short)g_idPartScrollBar_max, PercentValue(pEffect->m_fSize), 2);
        SetHandler(pHighSlider, (unsigned short)g_idPartScrollBar_changed, (void*)UI_SetValuesSliderChanged);
        SetNumber(pHighSlider, g_idPartScrollBar_jump_x, 10);
        SetNumber(pHighSlider, g_idPartScrollBar_step_x, 1);
        pHighSlider->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(200), 1);
        pHighSlider->SetProperty(UI_PROPERTY_BORDER_LEFT, IntegerValue(90), 1);
    } else {
        pMagnitude->HideWithEvent(true);
    }

    Element* pDuration = pMenu->Get58((unsigned short)g_idMenuSetValues_DurationLayout);
    pDuration->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pDuration->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    if (!(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_NO_DURATION) && g_iSetValuesCastType != CAST_TYPE_CONSTANT_EFFECT) {
        Element* pSeconds = pDuration->CreateBlock(UI_PROPERTY_NULL, false);
        pSeconds->m_fWidthProportional = 1.0f;
        pSeconds->SetAutoHeight(true);
        pSeconds->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pSeconds->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.7f), 2);
        sprintf(pcText, g_szFormatInt775D8C, iDuration);
        Element* pSecondsLabel = pSeconds->CreateLabel(g_idMenuSetValues_duration, pcText, false, false);
        SetNumber(pSecondsLabel, g_idMenuSetValues_duration, iDuration);
        Element* pDurationRow = pDuration->CreateBlock(UI_PROPERTY_NULL, false);
        pDurationRow->m_fWidthProportional = 1.0f;
        pDurationRow->SetAutoHeight(true);
        pDurationRow->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pDurationRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        const char* pcCaption = SETTING_TEXT(GMST_sDuration);
        Element* pDurationRowName = pDurationRow->CreateLabel(UI_RegisterID("Magnitude"), pcCaption, false, false);
        pDurationRowName->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(23), 1);
        SetHandler(pDurationRowName, UI_PROPERTY_HELP, (void*)UI_ShowClassKindHelp);
        pDurationRowName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        Element* pDurationSlider = pDurationRow->CreateWidget(g_idMenuSetValues_DurationSlider, UI_CreateScrollBarParts, false);
        pDurationSlider->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(200), 1);
        SetNumber(pDurationSlider, g_idPartScrollBar_current, iDuration);
        SetNumber(pDurationSlider, g_idPartScrollBar_max, 1440);
        SetNumber(pDurationSlider, g_idPartScrollBar_jump_x, 20);
        SetNumber(pDurationSlider, g_idPartScrollBar_step_x, 1);
        SetHandler(pDurationSlider, (unsigned short)g_idPartScrollBar_changed, (void*)UI_SetValuesSliderChanged);
        pDurationSlider->SetProperty(UI_PROPERTY_BORDER_LEFT, IntegerValue(13), 1);
    } else {
        pDuration->HideWithEvent(true);
    }

    Element* pArea = pMenu->Get58((unsigned short)g_idMenuSetValues_AreaLayout);
    pArea->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    if (!(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_CAN_CAST_TOUCH) && !(g_auiEffectFlags[pEffect->m_iID] & EFFECT_FLAG_CAN_CAST_TARGET)) {
        pArea->HideWithEvent(true);
    } else {
        Element* pFeet = pArea->CreateBlock(UI_PROPERTY_NULL, false);
        pFeet->m_fWidthProportional = 1.0f;
        pFeet->SetAutoHeight(true);
        pFeet->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pFeet->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.7f), 2);
        sprintf(pcText, g_szFormatInt775D8C, iArea);
        Element* pFeetLabel = pFeet->CreateLabel(g_idMenuSetValues_area, pcText, false, false);
        SetNumber(pFeetLabel, g_idMenuSetValues_area, iArea);
        Element* pAreaRow = pArea->CreateBlock(UI_PROPERTY_NULL, false);
        pAreaRow->m_fWidthProportional = 1.0f;
        pAreaRow->SetAutoHeight(true);
        pAreaRow->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        pAreaRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        const char* pcCaption = SETTING_TEXT(GMST_sArea);
        Element* pAreaRowName = pAreaRow->CreateLabel(UI_RegisterID("Magnitude"), pcCaption, false, false);
        pAreaRowName->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(20), 1);
        SetHandler(pAreaRowName, UI_PROPERTY_HELP, (void*)UI_ShowClassKindHelp);
        pAreaRowName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        Element* pAreaSlider = pAreaRow->CreateWidget(g_idMenuSetValues_AreaSlider, UI_CreateScrollBarParts, false);
        pAreaSlider->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(200), 1);
        SetNumber(pAreaSlider, g_idPartScrollBar_current, iArea);
        SetNumber(pAreaSlider, g_idPartScrollBar_max, 50);
        SetNumber(pAreaSlider, g_idPartScrollBar_jump_x, 5);
        SetNumber(pAreaSlider, g_idPartScrollBar_step_x, 1);
        SetHandler(pAreaSlider, (unsigned short)g_idPartScrollBar_changed, (void*)UI_SetValuesSliderChanged);
        pAreaSlider->SetProperty(UI_PROPERTY_BORDER_LEFT, IntegerValue(35), 1);
    }

    if (!bExisting) {
        Element* pDelete = pMenu->Get58((unsigned short)g_idMenuSetValues_Deletebutton);
        if (pDelete) pDelete->HideWithEvent(true);
    }
    TES3_UI_UpdateSpellmakingMenu();
    TES3_UI_UpdateEnchantingMenu();
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->PerformLayout(1);
}
