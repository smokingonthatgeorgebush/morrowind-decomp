// Building the effect value and specialization popups. Function names are
// working names.
#include <game/game.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSetValues;                     // 0x007d6474
extern UI_ID g_idMenuSetValues_NameLayout;          // 0x007d64f4
extern UI_ID g_idMenuSetValues_RangeLayout;         // 0x007d6446
extern UI_ID g_idMenuSetValues_MagnitudeLayout;     // 0x007d64b4
extern UI_ID g_idMenuSetValues_DurationLayout;      // 0x007d64ce
extern UI_ID g_idMenuSetValues_AreaLayout;          // 0x007d64cc
extern UI_ID g_idMenuSetValues_OkButton;            // 0x007d64d2
extern UI_ID g_idMenuSetValues_Deletebutton;        // 0x007d6560
extern UI_ID g_idMenuSetValues_Cancelbutton;        // 0x007d6472
extern UI_ID g_idMenuSpecialization;                // 0x007d6878
extern UI_ID g_idMenuSpecialization_Number;         // 0x007d67f0
extern UI_ID g_idMenuSpecialization_Cancelbutton;   // 0x007d6880

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartButton();                     // 0x00639420
extern "C" void UI_CreatePartTextSelect();                     // 0x0064c180
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
void __cdecl UI_SetValuesAccept();                        // 0x0061c0d0
bool __cdecl UI_CloseSetValues();   // 0x0061c830
bool __cdecl TES3_UI_closeMenuSetValues(Element* pSource);   // 0x0061b870
bool UI_SpecializationPick(int, int, int, int, Element*);// 0x0061fdd0
bool UI_PickSpecialization(Element*, int, int, int, Element*);// 0x0061f890
bool UI_CloseSpecializationMenuHandler(Element*);// 0x0061f850

void UI_BuildSetValuesMenu(Element* pMenu) {   // 0x0061a690
    pMenu->CreateWidget(g_idMenuSetValues, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kMaxHeight;
    kMaxHeight.m_iInteger = 0x116;
    pMenu->SetProperty(UI_PROPERTY_MAX_HEIGHT, kMaxHeight, 1);
    PropertyValue kMaxWidth;
    kMaxWidth.m_iInteger = 0x15E;
    pMenu->SetProperty(UI_PROPERTY_MAX_WIDTH, kMaxWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0x116;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x15E;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kMinHeight;
    kMinHeight.m_iInteger = 0x116;
    pMenu->SetProperty(UI_PROPERTY_MIN_HEIGHT, kMinHeight, 1);
    PropertyValue kMinWidth;
    kMinWidth.m_iInteger = 0x15E;
    pMenu->SetProperty(UI_PROPERTY_MIN_WIDTH, kMinWidth, 1);
    pMenu->m_fAbsolutePositionAlignX = 0.5f;
    pMenu->m_fAbsolutePositionAlignY = 0.5f;
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetMenuAlpha(1.0f);
    Element* pName = pMenu->CreateBlock(g_idMenuSetValues_NameLayout, 0);
    pName->SetWidth(0x12C);
    pName->SetAutoHeight(true);
    Element* pRange = pMenu->CreateBlock(g_idMenuSetValues_RangeLayout, 0);
    pRange->m_fUnknown118 = 1.0f;
    pRange->SetAutoHeight(true);
    PropertyValue kRangeGap;
    kRangeGap.m_iInteger = 5;
    pRange->SetProperty(UI_PROPERTY_BORDER_TOP, kRangeGap, 1);
    Element* pMagnitude = pMenu->CreateBlock(g_idMenuSetValues_MagnitudeLayout, 0);
    pMagnitude->m_fUnknown118 = 1.0f;
    pMagnitude->SetAutoHeight(true);
    Element* pDuration = pMenu->CreateBlock(g_idMenuSetValues_DurationLayout, 0);
    pDuration->m_fUnknown118 = 1.0f;
    pDuration->SetAutoHeight(true);
    PropertyValue kDurationGap;
    kDurationGap.m_iInteger = 8;
    pDuration->SetProperty(UI_PROPERTY_BORDER_TOP, kDurationGap, 1);
    Element* pArea = pMenu->CreateBlock(g_idMenuSetValues_AreaLayout, 0);
    pArea->m_fUnknown118 = 1.0f;
    pArea->SetAutoHeight(true);
    PropertyValue kAreaGap;
    kAreaGap.m_iInteger = 8;
    pArea->SetProperty(UI_PROPERTY_BORDER_TOP, kAreaGap, 1);
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->m_fUnknown11C = 1.0f;
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kBottom;
    kBottom.m_fFloat = 1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_Y, kBottom, 2);
    pFooter->m_iBorderAllSides = 2;
    pFooter->m_iBorderBottom = 0;
    Element* pOk = pFooter->CreateWidget(g_idMenuSetValues_OkButton, (int)UI_CreatePartButton, 0);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_SetValuesAccept, 0x20);
    pOk->m_iBorderAllSides = 0;
    pOk->m_iBorderRight = 2;
    Element* pDelete = pFooter->CreateWidget(g_idMenuSetValues_Deletebutton, (int)UI_CreatePartButton, 0);
    pDelete->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sDelete));
    pDelete->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseSetValues, 0x20);
    pDelete->m_iBorderAllSides = 0;
    pDelete->m_iBorderRight = 2;
    Element* pCancel = pFooter->CreateWidget(g_idMenuSetValues_Cancelbutton, (int)UI_CreatePartButton, 0);
    pCancel->SetProperty(UI_PROPERTY_CLICK, (int)TES3_UI_closeMenuSetValues, 0x20);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
    pCancel->m_iBorderAllSides = 0;
}

#define SPECIALIZATION_CHOICE(button, iName, iNumber) \
    Element* button = pList->CreateWidget((UI_ID)UI_PROPERTY_NULL, (int)UI_CreatePartTextSelect, 0); \
    button->SetText((const char*)g_pWorldController->GetGameSettingValue(iName)); \
    button->SetProperty(UI_PROPERTY_HELP, (int)UI_SpecializationPick, 0x20); \
    button->SetProperty(UI_PROPERTY_CLICK, (int)UI_PickSpecialization, 0x20); \
    PropertyValue button##Number; \
    button##Number.m_iInteger = iNumber; \
    button->SetProperty((Property)(unsigned short)g_idMenuSpecialization_Number, button##Number, 1);

void UI_BuildSpecializationMenu(Element* pMenu) {   // 0x0061f490
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuSpecialization, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    PropertyValue kAlpha;
    kAlpha.m_fFloat = 1.0f;
    pMenu->SetProperty(UI_PROPERTY_ALPHA, kAlpha, 2);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xDC;
    pHeader->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    pHeader->SetAutoHeight(true);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    pHeader->m_iBorderAllSides = 4;
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpecializationMenu1), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    Element* pList = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kListWidth;
    kListWidth.m_iInteger = 0xDC;
    pList->SetProperty(UI_PROPERTY_WIDTH, kListWidth, 1);
    pList->SetAutoHeight(true);
    PropertyValue kListCentre;
    kListCentre.m_fFloat = 0.5f;
    pList->SetProperty(UI_PROPERTY_ALIGN_X, kListCentre, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_TOP_TO_BOTTOM;
    pList->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    pList->m_iBorderAllSides = 4;
    SPECIALIZATION_CHOICE(pCombat, 0xD, 0)
    SPECIALIZATION_CHOICE(pMagic, 0xE, 1)
    SPECIALIZATION_CHOICE(pStealth, 0xF, 2)
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    pFooter->m_iBorderAllSides = 4;
    Element* pCancel = pFooter->CreateWidget(g_idMenuSpecialization_Cancelbutton, (int)UI_CreatePartButton, 0);
    pCancel->SetAutoWidth(true);
    pCancel->SetAutoHeight(true);
    pCancel->SetProperty(UI_PROPERTY_NAME, (int)"MenuSpecialization_Cancelbutton", 8);
    pCancel->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseSpecializationMenuHandler, 0x20);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
    pMenu->PerformLayout(1);
}
