// Building the character name, save name and attribute choice popups.
// Function names are working names.
#include <game/game.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuName;                          // 0x007d4c64
extern UI_ID g_idMenuName_NameSpace;                // 0x007d4bd0
extern UI_ID g_idMenuName_OkNextbutton;             // 0x007d4ba8
extern UI_ID g_idMenuInputSave;                     // 0x007d381c
extern UI_ID g_idMenuInputSave_NameSpace;           // 0x007d386c
extern UI_ID g_idMenuInputSave_OkNextbutton;        // 0x007d38b0
extern UI_ID g_idMenuInputSave_Cancelbutton;        // 0x007d3848
extern UI_ID g_idMenuAttributes;                    // 0x007d2388
extern UI_ID g_idMenuAttributes_Attributes;         // 0x007d23ba
extern UI_ID g_idMenuAttributes_Cancelbutton;       // 0x007d239c
extern UI_ID g_idPartTextInput_length_limit;        // 0x007d82dc
extern UI_ID g_idPartTextInput_on_enter;            // 0x007d82cc
extern UI_ID g_idPartTextInput_erase_on_first_key;  // 0x007d8258

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartButton();                     // 0x00639420
extern "C" void UI_CreatePartTextInput(void* pValue);         // 0x0064a8e0
extern "C" void UI_CreatePartTextSelect();                     // 0x0064c180
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
void __cdecl MenuName_OnAccept();          // 0x005f8090: working name; enter or OK
void __cdecl MenuInputSave_OnAccept();     // 0x005c8d70: working name; enter or OK
bool __cdecl UI_CloseInputSaveMenu();   // 0x005c9070
bool UI_AttributesPick(int, int, int, int, Element*);// 0x0059faa0
void __cdecl UI_AttributesChoose();                        // 0x0059f730

void UI_BuildNameMenu(Element* pMenu) {   // 0x005f7e00
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuName, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty(UI_PROPERTY_ENTER, (int)MenuName_OnAccept, 0x20);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    PropertyValue kAlpha;
    kAlpha.m_fFloat = 1.0f;
    pMenu->SetProperty(UI_PROPERTY_ALPHA, kAlpha, 2);
    PropertyValue kOn;
    kOn.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_REPEAT_KEYS, kOn, 0x10);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sName), 0, 0);
    Element* pBox = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x12C;
    pBox->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    pBox->SetAutoHeight(true);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pBox->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    Element* pBorder = pBox->CreateNif((UI_ID)UI_PROPERTY_NULL, "menu_thin_border.NIF", 0);
    PropertyValue kBorderWidth;
    kBorderWidth.m_iInteger = 0x12C;
    pBorder->SetProperty(UI_PROPERTY_WIDTH, kBorderWidth, 1);
    PropertyValue kBorderHeight;
    kBorderHeight.m_iInteger = 0x1E;
    pBorder->SetProperty(UI_PROPERTY_HEIGHT, kBorderHeight, 1);
    PropertyValue kLeft;
    kLeft.m_fFloat = 0.0f;
    pBorder->SetProperty(UI_PROPERTY_ALIGN_X, kLeft, 2);
    PropertyValue kMiddle;
    kMiddle.m_fFloat = 0.5f;
    pBorder->SetProperty(UI_PROPERTY_ALIGN_Y, kMiddle, 2);
    Element* pInput = pBorder->CreateWidget(g_idMenuName_NameSpace, (int)UI_CreatePartTextInput, 0);
    pInput->SetText("|");
    PropertyValue kPadLeft;
    kPadLeft.m_iInteger = 5;
    pInput->SetProperty(UI_PROPERTY_BORDER_LEFT, kPadLeft, 1);
    PropertyValue kPadTop;
    kPadTop.m_iInteger = 5;
    pInput->SetProperty(UI_PROPERTY_BORDER_RIGHT, kPadTop, 1);
    PropertyValue kLimit;
    kLimit.m_iInteger = 0x1F;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_length_limit, kLimit, 1);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pInput;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_on_enter, (int)MenuName_OnAccept, 0x20);
    PropertyValue kErase;
    kErase.m_iInteger = UI_PROPERTY_TRUE;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_erase_on_first_key, kErase, 0x10);
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    Element* pOk = pFooter->CreateWidget(g_idMenuName_OkNextbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)MenuName_OnAccept, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
}

void UI_BuildSaveNameMenu(Element* pMenu) {   // 0x005c89b0
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuInputSave, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty(UI_PROPERTY_ENTER, (int)MenuInputSave_OnAccept, 0x20);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    PropertyValue kAlpha;
    kAlpha.m_fFloat = 1.0f;
    pMenu->SetProperty(UI_PROPERTY_ALPHA, kAlpha, 2);
    PropertyValue kOn;
    kOn.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_REPEAT_KEYS, kOn, 0x10);
    Element* pBox = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x118;
    pBox->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    pBox->SetAutoHeight(true);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pBox->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    Element* pBorder = pBox->CreateNif((UI_ID)UI_PROPERTY_NULL, "menu_thin_border.NIF", 0);
    PropertyValue kBorderWidth;
    kBorderWidth.m_iInteger = 0x118;
    pBorder->SetProperty(UI_PROPERTY_WIDTH, kBorderWidth, 1);
    PropertyValue kBorderHeight;
    kBorderHeight.m_iInteger = 0x1E;
    pBorder->SetProperty(UI_PROPERTY_HEIGHT, kBorderHeight, 1);
    PropertyValue kLeft;
    kLeft.m_fFloat = 0.0f;
    pBorder->SetProperty(UI_PROPERTY_ALIGN_X, kLeft, 2);
    PropertyValue kMiddle;
    kMiddle.m_fFloat = 0.5f;
    pBorder->SetProperty(UI_PROPERTY_ALIGN_Y, kMiddle, 2);
    Element* pInput = pBorder->CreateWidget(g_idMenuInputSave_NameSpace, (int)UI_CreatePartTextInput, 0);
    PropertyValue kErase;
    kErase.m_iInteger = UI_PROPERTY_TRUE;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_erase_on_first_key, kErase, 0x10);
    PropertyValue kLimit;
    kLimit.m_iInteger = 0x1F;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_length_limit, kLimit, 1);
    pInput->SetText("|");
    PropertyValue kPadLeft;
    kPadLeft.m_iInteger = 5;
    pInput->SetProperty(UI_PROPERTY_BORDER_LEFT, kPadLeft, 1);
    PropertyValue kPadTop;
    kPadTop.m_iInteger = 5;
    pInput->SetProperty(UI_PROPERTY_BORDER_RIGHT, kPadTop, 1);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pInput;
    pInput->SetProperty((Property)(unsigned short)g_idPartTextInput_on_enter, (int)MenuInputSave_OnAccept, 0x20);
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    Element* pOk = pFooter->CreateWidget(g_idMenuInputSave_OkNextbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)MenuInputSave_OnAccept, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
    Element* pCancel = pFooter->CreateWidget(g_idMenuInputSave_Cancelbutton, (int)UI_CreatePartButton, 0);
    pCancel->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseInputSaveMenu, 0x20);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
    pMenu->PerformLayout(1);
}

void UI_BuildAttributesMenu(Element* pMenu) {   // 0x0059f3d0
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuAttributes, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetMenuAlpha(1.0f);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->SetWidth(0xBE);
    pHeader->SetAutoHeight(true);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    PropertyValue kJustify;
    kJustify.m_iInteger = 4;
    pHeader->SetProperty(UI_PROPERTY_BORDER, kJustify, 1);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sAttributesMenu1), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    Element* pList = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xAA;
    pList->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    pList->SetAutoHeight(true);
    PropertyValue kListCentre;
    kListCentre.m_fFloat = 0.5f;
    pList->SetProperty(UI_PROPERTY_ALIGN_X, kListCentre, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_TOP_TO_BOTTOM;
    pList->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    PropertyValue kListJustify;
    kListJustify.m_iInteger = 4;
    pList->SetProperty(UI_PROPERTY_BORDER, kListJustify, 1);
    for (int i = 0; i < 8; i++) {
        Element* pChoice = pList->CreateWidget((UI_ID)UI_PROPERTY_NULL, (int)UI_CreatePartTextSelect, 0);
        pChoice->SetProperty((Property)(unsigned short)g_idMenuAttributes_Attributes, i, 1);
        pChoice->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sAttributeStrength + i));
        pChoice->SetProperty(UI_PROPERTY_HELP, (int)UI_AttributesPick, 0x20);
        pChoice->SetProperty(UI_PROPERTY_CLICK, (int)UI_AttributesChoose, 0x20);
    }
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kFooterJustify;
    kFooterJustify.m_iInteger = 4;
    pFooter->SetProperty(UI_PROPERTY_BORDER, kFooterJustify, 1);
    Element* pCancel = pFooter->CreateWidget(g_idMenuAttributes_Cancelbutton, (int)UI_CreatePartButton, 0);
    pCancel->SetAutoWidth(true);
    pCancel->SetAutoHeight(true);
    pCancel->SetProperty(UI_PROPERTY_NAME, (int)"MenuAttributes_Cancelbutton", 8);
    pCancel->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseAttributesMenu, 0x20);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
    pMenu->PerformLayout(1);
}
