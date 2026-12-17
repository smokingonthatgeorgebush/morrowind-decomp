// Building the message box, loading bar, repair, map note and topic menus.
// Function names are working names.
#include <game/game.h>
#include <game/ui.h>
#include <game/world_controller.h>

struct OwnedElement {
    void SetOwner(Element* pOwner);                 // 0x0057b850: working name
};

extern UI_ID g_idMenuMessage;                       // 0x007d492c
extern UI_ID g_idMenuMessage_imageframe;            // 0x007d48c0
extern UI_ID g_idMenuMessage_image;                 // 0x007d496c
extern UI_ID g_idMenuMessage_message;               // 0x007d48d0
extern UI_ID g_idMenuMessage_brick_frame;           // 0x007d48e4
extern UI_ID g_idMenuMessage_button_layout;         // 0x007d4994
extern UI_ID g_idMenuLoading;                       // 0x007d4238
extern UI_ID g_idMenuLoading_label;                 // 0x007d4204
extern UI_ID g_idMenuLoading_fill;                  // 0x007d41ea
extern UI_ID g_idMenuRepair;                        // 0x007d596c
extern UI_ID g_idMenuRepair_object_layout;          // 0x007d59ae
extern UI_ID g_idMenuRepair_title;                  // 0x007d59e4
extern UI_ID g_idMenuRepair_ServiceList;            // 0x007d59f8
extern UI_ID g_idMenuRepair_Okbutton;               // 0x007d5940
extern UI_ID g_idMenuMapNoteEdit;                   // 0x007d4800
extern UI_ID g_idMenuMapNoteEdit_text_input;        // 0x007d4878
extern UI_ID g_idMenuMapNoteEdit_button_delete;     // 0x007d4814
extern UI_ID g_idMenuMapNoteEdit_button_cancel;     // 0x007d47bc
extern UI_ID g_idMenuMapNoteEdit_button_ok;         // 0x007d48a4
extern UI_ID g_idMenuTopic;                         // 0x007d75c4
extern UI_ID g_idMenuTopic_scroll_pane;             // 0x007d75d0
extern UI_ID g_idMenuTopic_button_close;            // 0x007d75b0
extern UI_ID g_idMenuTopic_bucket;                  // 0x007d7568
extern UI_ID g_idPartScrollPane_hide_if_unneeded;   // 0x007d81a4
extern UI_ID g_idPartScrollPane_pane;               // 0x007d821c
extern UI_ID g_idPartFillbar_current;               // 0x007d7ad8
extern UI_ID g_idPartFillbar_max;                   // 0x007d7ad6
extern UI_ID g_idPartFillbar_red;                   // 0x007d7b44
extern UI_ID g_idPartFillbar_green;                 // 0x007d7ad4
extern UI_ID g_idPartFillbar_blue;                  // 0x007d7a6c
extern UI_ID g_idPartFillbar_show_text;             // 0x007d7af4
extern int g_iUnknown7B88C0;                        // 0x007b88c0
extern bool g_bUnknown7B2CB4;                       // 0x007b2cb4
extern bool g_bUnknown7B2CB5;                       // 0x007b2cb5

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartHorizontalScrollPane();                     // 0x00648fd0
extern "C" void UI_CreatePartButton();                     // 0x00639420
extern "C" void UI_CreatePartFillbar(void* pValue);         // 0x0063e640
extern "C" void UI_CreatePartParagraphInput(void* pValue);         // 0x00643130
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
Element* __cdecl FUN_00642850(Element* pMenu);      // 0x00642850
Element* __cdecl WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0
bool UI_ScrollStepEvent(Element* pSource, int iA, int iB, int iC);   // 0x00649bb0
void __cdecl FUN_0060efa0();                        // 0x0060efa0
void __cdecl FUN_0060e110();                        // 0x0060e110
void __cdecl FUN_005f0c00();                        // 0x005f0c00
void __cdecl FUN_005f0d40();                        // 0x005f0d40
void __cdecl FUN_005f0ab0();                        // 0x005f0ab0
void __cdecl FUN_0063b5e0();                        // 0x0063b5e0
void __cdecl FUN_00636210();                        // 0x00636210
void __cdecl FUN_00636160();                        // 0x00636160

void UI_BuildMessageMenu(Element* pMenu) {   // 0x005f18c0
    g_bUnknown7B2CB4 = true;
    g_bUnknown7B2CB5 = true;
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuMessage, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_IsConsoleEvent, 0x20);
    Element* pFrame = FUN_00642850(pMenu);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pFrame->SetProperty((Property)0xFFFF8054, kCentre, 2);
    PropertyValue kWrap;
    kWrap.m_iInteger = 0x190;
    pFrame->SetProperty((Property)0xFFFF802F, kWrap, 1);
    Element* pImageFrame = pMenu->CreateNif(g_idMenuMessage_imageframe, "menu_thin_border.NIF", 0);
    pImageFrame->SetAutoWidth(true);
    pImageFrame->SetAutoHeight(true);
    PropertyValue kFlow;
    kFlow.m_iInteger = 0xFFFF80CC;
    pImageFrame->SetProperty((Property)0xFFFF8059, kFlow, 0x10);
    pImageFrame->m_iBorderAllSides = 4;
    pImageFrame->SetFlag57F2(0);
    pImageFrame->CreateImage(g_idMenuMessage_image, "", 0)->m_iBorderAllSides = 4;
    Element* pText = pMenu->CreateLabel(g_idMenuMessage_message, "", 0, 0);
    PropertyValue kJustify;
    kJustify.m_iInteger = 5;
    pText->SetProperty((Property)0xFFFF800B, kJustify, 1);
    Element* pBricks = pMenu->CreateBlock(g_idMenuMessage_brick_frame, 0);
    pBricks->SetAutoWidth(true);
    pBricks->SetAutoHeight(true);
    Element* pButtons = pMenu->CreateBlock(g_idMenuMessage_button_layout, 0);
    PropertyValue kRow;
    kRow.m_iInteger = 0xFFFF80CB;
    pButtons->SetProperty((Property)0xFFFF8059, kRow, 0x10);
    pButtons->m_fUnknown118 = 1.0f;
    pButtons->SetAutoWidth(true);
    pButtons->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pButtons->SetProperty((Property)0xFFFF8054, kAlign, 2);
    g_iUnknown7B88C0 = -1;
    g_bUnknown7B2CB4 = false;
    g_bUnknown7B2CB5 = false;
}

void UI_BuildLoadingMenu(Element* pMenu) {   // 0x005deb50
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuLoading, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->m_fAbsolutePositionAlignX = 0.5f;
    pMenu->m_fAbsolutePositionAlignY = 0.99f;
    Element* pFrame = FUN_00642850(pMenu);
    PropertyValue kCentre;
    kCentre.m_fFloat = 0.5f;
    pFrame->SetProperty((Property)0xFFFF8054, kCentre, 2);
    Element* pText = pMenu->CreateLabel(g_idMenuLoading_label, "", 0, 0);
    PropertyValue kMargin;
    kMargin.m_iInteger = 5;
    pText->SetProperty((Property)0xFFFF800E, kMargin, 1);
    PropertyValue kOn;
    kOn.m_iInteger = 0xFFFF80BD;
    pText->SetProperty((Property)0xFFFF8068, kOn, 0x10);
    Element* pBar = pMenu->CreateWidget(g_idMenuLoading_fill, (int)UI_CreatePartFillbar, 0);
    pBar->SetAutoWidth(false);
    pBar->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xFA;
    pBar->SetProperty((Property)0xFFFF802B, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 6;
    pBar->SetProperty((Property)0xFFFF802C, kHeight, 1);
    PropertyValue kShow;
    kShow.m_iInteger = 0xFFFF80BE;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_show_text, kShow, 0x10);
    PropertyValue kMax;
    kMax.m_fFloat = 100.0f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
    PropertyValue kCurrent;
    kCurrent.m_fFloat = 0.0f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCurrent, 2);
    PropertyValue kRed;
    kRed.m_fFloat = 0.0f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kRed, 2);
    PropertyValue kBlue;
    kBlue.m_fFloat = 0.8f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, kBlue, 2);
    PropertyValue kGreen;
    kGreen.m_fFloat = 0.8f;
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, kGreen, 2);
}

void UI_BuildRepairMenu(Element* pMenu) {   // 0x0060d330
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuRepair, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x14A;
    pMenu->SetProperty((Property)0xFFFF802B, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xFA;
    pMenu->SetProperty((Property)0xFFFF802C, kHeight, 1);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8044, (int)FUN_0060efa0, 0x20);
    Element* pHeader = pMenu->CreateBlock(UI_RegisterID("title layout"), 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    Element* pObject = pHeader->CreateBlock(g_idMenuRepair_object_layout, 0);
    PropertyValue kObjectWidth;
    kObjectWidth.m_iInteger = 0x22;
    pObject->SetProperty((Property)0xFFFF802B, kObjectWidth, 1);
    PropertyValue kObjectHeight;
    kObjectHeight.m_iInteger = 0x22;
    pObject->SetProperty((Property)0xFFFF802C, kObjectHeight, 1);
    Element* pTitle = pHeader->CreateBlock(g_idMenuRepair_title, 0);
    pTitle->m_fUnknown118 = 1.0f;
    pTitle->SetAutoHeight(true);
    Element* pList = pMenu->CreateWidget(g_idMenuRepair_ServiceList, (int)UI_CreatePartHorizontalScrollPane, 0);
    PropertyValue kMinWidth;
    kMinWidth.m_iInteger = 0xC8;
    pList->SetProperty((Property)0xFFFF802D, kMinWidth, 1);
    Element* pContent = WidgetScrollPane_GetContentPane(pList);
    PropertyValue kFlow;
    kFlow.m_iInteger = 0xFFFF80CC;
    pContent->SetProperty((Property)0xFFFF8059, kFlow, 0x10);
    pContent->SetAutoWidth(true);
    pContent->SetAutoHeight(true);
    Element* pFooter = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty((Property)0xFFFF8054, kRight, 2);
    PropertyValue kBottom;
    kBottom.m_fFloat = -1.0f;
    pFooter->SetProperty((Property)0xFFFF8055, kBottom, 2);
    Element* pOk = pFooter->CreateWidget(g_idMenuRepair_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetAutoHeight(true);
    pOk->SetAutoHeight(true);   // original bug: the width is never set
    pOk->SetProperty((Property)0xFFFF800A, (int)"MenuRepair_Cancelbutton", 8);
    pOk->SetProperty((Property)0xFFFF8035, (int)FUN_0060e110, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(0x34));
}

void UI_BuildMapNoteEditMenu(Element* pMenu) {   // 0x005f06d0
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuMapNoteEdit, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
    PropertyValue kAlpha;
    kAlpha.m_fFloat = 1.0f;
    pMenu->SetProperty((Property)0xFFFF8050, kAlpha, 2);
    PropertyValue kOn;
    kOn.m_iInteger = 0xFFFF80BD;
    pMenu->SetProperty((Property)0xFFFF80B3, kOn, 0x10);
    pMenu->CreateLabel((UI_ID)0xFFFF80B4, (const char*)g_pWorldController->GetGameSettingValue(0x336), 0, 0)
        ->m_iBorderAllSides = 4;
    Element* pBox = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pBox->SetAutoWidth(true);
    pBox->SetAutoHeight(true);
    pBox->m_iBorderAllSides = 4;
    Element* pInput = pBox->CreateWidget(g_idMenuMapNoteEdit_text_input, (int)UI_CreatePartParagraphInput, 0);
    pInput->SetWidth(0x12C);
    pInput->SetHeight(0x96);
    pInput->m_fUnknown118 = -1.0f;
    pInput->m_fUnknown11C = -1.0f;
    pInput->SetAutoWidth(false);
    pInput->SetAutoHeight(false);
    pInput->SetText("|");
    pInput->m_iBorderLeft = 5;
    pInput->m_iBorderRight = 5;
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pInput;
    Element* pFooter = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty((Property)0xFFFF8054, kRight, 2);
    pFooter->m_iBorderAllSides = 4;
    Element* pDelete = pFooter->CreateWidget(g_idMenuMapNoteEdit_button_delete, (int)UI_CreatePartButton, 0);
    pDelete->SetProperty((Property)0xFFFF8035, (int)FUN_005f0c00, 0x20);
    pDelete->SetText((const char*)g_pWorldController->GetGameSettingValue(0x34B));
    Element* pCancel = pFooter->CreateWidget(g_idMenuMapNoteEdit_button_cancel, (int)UI_CreatePartButton, 0);
    pCancel->SetProperty((Property)0xFFFF8035, (int)FUN_005f0d40, 0x20);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(0x34));
    Element* pOk = pFooter->CreateWidget(g_idMenuMapNoteEdit_button_ok, (int)UI_CreatePartButton, 0);
    pOk->SetProperty((Property)0xFFFF8035, (int)FUN_005f0ab0, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(0x1A));
}

// NOT MATCHING YET (0x00635d00): 12 bytes differ, all in the order of the
// instructions around the close button's CreateWidget call. Tried: reusing the
// element variables, the id in a local and moving the padding local.
void UI_BuildTopicMenu(Element* pMenu) {
    g_bUnknown7B2CB4 = true;
    g_bUnknown7B2CB5 = true;
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuTopic, (int)FUN_0063b5e0, 1);
    PropertyValue kX;
    kX.m_iInteger = -140;
    pMenu->SetProperty((Property)0xFFFF8018, kX, 1);
    PropertyValue kY;
    kY.m_iInteger = 0x3C;
    pMenu->SetProperty((Property)0xFFFF8019, kY, 1);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x96;
    pMenu->SetProperty((Property)0xFFFF802B, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0x12C;
    pMenu->SetProperty((Property)0xFFFF802C, kHeight, 1);
    PropertyValue kMinWidth;
    kMinWidth.m_iInteger = 0x64;
    pMenu->SetProperty((Property)0xFFFF802D, kMinWidth, 1);
    PropertyValue kMinHeight;
    kMinHeight.m_iInteger = 0x82;
    pMenu->SetProperty((Property)0xFFFF802E, kMinHeight, 1);
    PropertyValue kMaxWidth;
    kMaxWidth.m_fFloat = g_pWorldController->m_iViewWidth * 0.85f;
    pMenu->SetProperty((Property)0xFFFF802F, kMaxWidth, 2);
    PropertyValue kMaxHeight;
    kMaxHeight.m_fFloat = g_pWorldController->m_iViewHeight * 0.85f;
    pMenu->SetProperty((Property)0xFFFF8030, kMaxHeight, 2);
    pMenu->SetProperty((Property)0xFFFF8043, (int)FUN_00636210, 0x20);
    pMenu->SetText((const char*)g_pWorldController->GetGameSettingValue(0x3F));
    PropertyValue kOn;
    kOn.m_iInteger = 0xFFFF80BD;
    pMenu->SetProperty((Property)0xFFFF8072, kOn, 0x10);
    Element* pPane = pMenu->CreateWidget(g_idMenuTopic_scroll_pane, (int)UI_CreatePartHorizontalScrollPane, 0);
    pPane->SetIcon("");
    PropertyValue kBorder;
    kBorder.m_iInteger = 4;
    pPane->m_fUnknown118 = 1.0f;
    pPane->m_fUnknown11C = 1.0f;
    pPane->SetProperty((Property)0xFFFF800B, kBorder, 1);
    PropertyValue kHide;
    kHide.m_iInteger = 0xFFFF80BD;
    pPane->SetProperty((Property)(unsigned short)g_idPartScrollPane_hide_if_unneeded, kHide, 0x10);
    Element* pContent = pPane->Get58(g_idPartScrollPane_pane);
    pContent->m_fUnknown118 = 1.0f;
    pContent->SetAutoWidth(true);
    pContent->SetAutoHeight(true);
    Element* pFooter = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = 1.0f;
    pFooter->SetProperty((Property)0xFFFF8054, kRight, 2);
    Element* pClose = pFooter->CreateWidget(g_idMenuTopic_button_close, (int)UI_CreatePartButton, 0);
    PropertyValue kClosePadding;
    kClosePadding.m_iInteger = 4;
    pClose->SetProperty((Property)0xFFFF800B, kClosePadding, 1);
    pClose->SetProperty((Property)0xFFFF8035, (int)FUN_00636160, 0x20);
    pClose->SetText((const char*)g_pWorldController->GetGameSettingValue(0x1B));
    Element* pBucket = pMenu->CreateBlock(g_idMenuTopic_bucket, 0);
    pBucket->SetFlag57F2(0);
    g_bUnknown7B2CB4 = false;
    g_bUnknown7B2CB5 = false;
}
