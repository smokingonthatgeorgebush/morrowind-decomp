// Building the class choice, persuasion, rest and breath bar menus. Function
// names are working names.
#include <stdio.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/mouse_controller.h>
#include <game/shadow_manager.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

struct DeferredCall {
    Element* m_pElement;
    void (*m_pfnHandler)();
    int m_iUnused;                                  // left unset
};
struct CallSink {
    void Push(DeferredCall kCall);                  // 0x0058e560
};
struct OwnedElement {
    void SetOwner(Element* pOwner);                 // 0x0057b850: working name
};

extern UI_ID g_idMenuClassChoice;                   // 0x007d2ce0
extern UI_ID g_idMenuClassChoice_Questionbutton;    // 0x007d2d20
extern UI_ID g_idMenuClassChoice_PickClassbutton;   // 0x007d2d4c
extern UI_ID g_idMenuClassChoice_CreateClassbutton; // 0x007d2ca4
extern UI_ID g_idMenuClassChoice_Backbutton;        // 0x007d2cb8
extern UI_ID g_idMenuMulti_hide_all_multimenu;      // 0x007d4b3c
extern UI_ID g_idMenuMulti_uses_small_help;         // 0x007d4ae8
extern UI_ID g_idMenuPersuasion;                    // 0x007d5050
extern UI_ID g_idMenuPersuasion_ServiceList;        // 0x007d506a
extern UI_ID g_idMenuPersuasion_Okbutton;           // 0x007d5014
extern UI_ID g_idMenuTimePass;                      // 0x007d7448
extern UI_ID g_idMenuTimePass_scrollbar;            // 0x007d74a4
extern int g_iUnknown7D752C;                        // 0x007d752c: the hours to pass
extern UI_ID g_idMenuSwimFillBar;                   // 0x007d71d0
extern UI_ID g_idMenuSwimFillBar_pulse;             // 0x007d715c
extern UI_ID g_idMenuSwimFillBar_fillbar;           // 0x007d718c
extern UI_ID g_idPartNonDragMenu_main;              // 0x007d7e50
extern UI_ID g_idPartFillbar_alpha;                 // 0x007d7b30
extern UI_ID g_idPartFillbar_show_text;             // 0x007d7af4

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartButton();                     // 0x00639420
extern "C" void UI_CreatePartFillbar(void* pValue);         // 0x0063e640
void __cdecl UI_UpdateTimePass();                        // 0x00634d40
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
Element* __cdecl FUN_00642850(Element* pMenu);      // 0x00642850

#define CHOICE_BUTTON(button, id, path, handler, iName) \
    Element* button = pMenu->CreateWidget(id, (int)UI_CreatePartButton, 0); \
    button->SetAutoHeight(true); \
    button->SetProperty(UI_PROPERTY_NAME, (int)path, 8); \
    button->SetProperty(UI_PROPERTY_CLICK, (int)handler, 0x20); \
    button->m_iPaddingAllSides = 0xB; \
    button->m_iPaddingTop = 3; \
    button->m_iPaddingBottom = 6; \
    button->SetText((const char*)g_pWorldController->GetGameSettingValue(iName));

void UI_BuildClassChoiceMenu(Element* pMenu) {   // 0x005b04c0
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuClassChoice, (int)UI_CreatePartNonDragMenu, 1);
    PropertyValue kHide;
    kHide.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_hide_all_multimenu, kHide, 0x10);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    Element* pFrame = FUN_00642850(pMenu);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pFrame->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    g_pWorldController->m_pMouseController->SetCursor(0, 0);
    PropertyValue kHelp;
    kHelp.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_uses_small_help, kHelp, 0x10);
    CHOICE_BUTTON(pQuestions, g_idMenuClassChoice_Questionbutton, "MenuClassChoice_Questionbutton", UI_ClassChoiceCloseB, 0x1F8)
    CHOICE_BUTTON(pPick, g_idMenuClassChoice_PickClassbutton, "MenuClassChoice_PickClassbutton", UI_ClassChoiceCloseC, 0x1F9)
    CHOICE_BUTTON(pCreate, g_idMenuClassChoice_CreateClassbutton, "MenuClassChoice_PickClassbutton", UI_ClassChoiceCloseD, 0x1FA)
    Element* pBack = pMenu->CreateWidget(g_idMenuClassChoice_Backbutton, (int)UI_CreatePartButton, 0);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pBack->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kBottom;
    kBottom.m_fFloat = 1.0f;
    pBack->SetProperty(UI_PROPERTY_ALIGN_Y, kBottom, 2);
    pBack->SetProperty(UI_PROPERTY_NAME, (int)"MenuClassChoice_Backbutton", 8);
    pBack->SetProperty(UI_PROPERTY_CLICK, (int)UI_ClassChoiceCloseA, 0x20);
    pBack->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sBack));
}

void UI_BuildPersuasionMenu(Element* pMenu) {   // 0x005ffaa0
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuPersuasion, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(true);
    pMenu->SetWidth(0xDC);
    pMenu->SetMenuAlpha(1.0f);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sPersuasionMenuTitle), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    pTitle->m_iBorderBottom = 4;
    Element* pList = pMenu->CreateNif(g_idMenuPersuasion_ServiceList, "menu_thin_border.NIF", 0);
    pList->m_fUnknown118 = 1.0f;
    pList->SetAutoHeight(true);
    pList->m_iPaddingAllSides = 4;
    pList->m_iBorderAllSides = 4;
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_TOP_TO_BOTTOM;
    pList->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kMiddle;
    kMiddle.m_fFloat = 0.5f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_Y, kMiddle, 2);
    PropertyValue kRow;
    kRow.m_iInteger = UI_PROPERTY_LEFT_TO_RIGHT;
    pFooter->SetProperty(UI_PROPERTY_FLOW, kRow, 0x10);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sGold),
        g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    Element* pGold = pFooter->CreateLabel((UI_ID)UI_PROPERTY_NULL, pcBuffer, 0, 0);
    pGold->m_iBorderAllSides = 4;
    Element* pOk = pFooter->CreateWidget(g_idMenuPersuasion_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_ClosePersuasionMenuEvent, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
    pOk->m_iBorderAllSides = 4;
}

void UI_BuildTimePassMenu(Element* pMenu) {   // 0x00634980
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuTimePass, (int)UI_CreatePartNonDragMenu, 1);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_TOP_TO_BOTTOM;
    pMenu->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(false);
    Element* pMain = pMenu->Get58(g_idPartNonDragMenu_main);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pMain->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    g_iUnknown7D752C = g_pWorldController->GetMobilePlayer()->m_iRestHoursRemaining;
    Element* pBlock = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xC8;
    pBlock->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    pBlock->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pBlock->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pBar = pBlock->CreateWidget(g_idMenuTimePass_scrollbar, (int)UI_CreatePartFillbar, 0);
    PropertyValue kMax;
    kMax.m_fFloat = (float)g_iUnknown7D752C;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
    PropertyValue kCurrent;
    kCurrent.m_fFloat = 0.0f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCurrent, 2);
    PropertyValue kRed;
    kRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_MAGIC_COLOR);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kRed, 2);
    float fGreen = UI_GetColorGreen(UI_PROPERTY_MAGIC_COLOR);
    PropertyValue kGreen;
    kGreen.m_fFloat = fGreen;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, kGreen, 2);
    float fBlue = UI_GetColorBlue(UI_PROPERTY_MAGIC_COLOR);
    PropertyValue kBlue;
    kBlue.m_fFloat = fBlue;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, kBlue, 2);
    DeferredCall kCall;
    kCall.m_pElement = pMenu;
    kCall.m_pfnHandler = UI_UpdateTimePass;
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Push(kCall);
}

void UI_BuildSwimFillBarMenu(Element* pMenu) {   // 0x0062fdb0
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuSwimFillBar, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->m_fAbsolutePositionAlignX = 0.5f;
    pMenu->m_fAbsolutePositionAlignY = 0.05f;
    PropertyValue kPulse;
    kPulse.m_fFloat = 0.0f;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuSwimFillBar_pulse, kPulse, 2);
    Element* pFrame = FUN_00642850(pMenu);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pFrame->SetProperty(UI_PROPERTY_ALIGN_X, kCentre, 2);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sBreath), 0, 0);
    Element* pBar = pMenu->CreateWidget(g_idMenuSwimFillBar_fillbar, (int)UI_CreatePartFillbar, 0);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xC8;
    pBar->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xA;
    pBar->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    PropertyValue kBorder;
    kBorder.m_iInteger = 5;
    pBar->SetProperty(UI_PROPERTY_BORDER, kBorder, 1);
    PropertyValue kPadding;
    kPadding.m_iInteger = 2;
    pBar->SetProperty(UI_PROPERTY_PADDING, kPadding, 1);
    float fRed = UI_GetColorRed(UI_PROPERTY_MISC_COLOR);
    PropertyValue kRed;
    kRed.m_fFloat = fRed;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kRed, 2);
    float fGreen = UI_GetColorGreen(UI_PROPERTY_MISC_COLOR);
    PropertyValue kGreen;
    kGreen.m_fFloat = fGreen;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, kGreen, 2);
    float fBlue = UI_GetColorBlue(UI_PROPERTY_MISC_COLOR);
    PropertyValue kBlue;
    kBlue.m_fFloat = fBlue;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, kBlue, 2);
    PropertyValue kAlpha;
    kAlpha.m_fFloat = 0.8f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_alpha, kAlpha, 2);
    PropertyValue kMax;
    kMax.m_fFloat = g_pWorldController->GetFloatGameSetting(GMST_fHoldBreathTime);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
    PropertyValue kCurrent;
    kCurrent.m_fFloat = g_pWorldController->GetMobilePlayer()->GetHoldBreathTime();
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCurrent, 2);
    PropertyValue kShow;
    kShow.m_iInteger = UI_PROPERTY_FALSE;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_show_text, kShow, 0x10);
}
