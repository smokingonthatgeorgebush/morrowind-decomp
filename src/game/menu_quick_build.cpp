// The quick keys menu (MenuQuick): two lines of instructions, ten slots in two rows
// and the OK button.
#include <stdio.h>
#include <game/game_setting_ids.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuQuick_Quick_One;      // 0x007d55e4
extern UI_ID g_idMenuQuick_Quick_Two;      // 0x007d5750
extern UI_ID g_idMenuQuick_Quick_Three;    // 0x007d565c
extern UI_ID g_idMenuQuick_Quick_Four;     // 0x007d55b4
extern UI_ID g_idMenuQuick_Quick_Five;     // 0x007d5628
extern UI_ID g_idMenuQuick_Quick_Six;      // 0x007d55f8
extern UI_ID g_idMenuQuick_Quick_Seven;    // 0x007d56ae
extern UI_ID g_idMenuQuick_Quick_Eight;    // 0x007d560c
extern UI_ID g_idMenuQuick_Quick_Nine;     // 0x007d55d8
extern UI_ID g_idMenuQuick_Quick_Zero;     // 0x007d5690
extern UI_ID g_idMenuQuick_button_cancel;  // 0x007d56ac
extern char g_szIconsDir[];                // 0x00775a80: "Icons"

Element* __cdecl CreateSkillsMenu(UI_ID id);    // 0x00595400: creates a menu; working name
bool UI_AskAssignQuickKey(int iA, int iB, int iC, int iD, int iValue);   // 0x006076c0
// Shows what a slot holds in a tooltip. Working name.
bool UI_QuickKeyHelp(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x00607bc0
bool UI_CloseQuickMenu(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x006077b0

// Settings that game_setting_ids.h does not list yet.
enum { GMST_sQuickMenuTitle = 0x356, GMST_sQuickMenuInstruc = 0x357 };

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetWidthProportional(Element* pElement, float fShare) {
    pElement->m_fWidthProportional = fShare;
}

static inline void SetHeightProportional(Element* pElement, float fShare) {
    pElement->m_fHeightProportional = fShare;
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

void UI_BuildQuickMenu(Element* pExisting) {   // 0x006067b0
    Element* pMenu = pExisting;
    char* pcPath = g_kThreadSafeStringBuffer.Get();
    if (!pMenu) pMenu = CreateSkillsMenu((unsigned short)g_idMenuQuick);
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    pMenu->ReattachToParent(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuQuick, UI_CreatePartNonDragMenu, true);
    pMenu->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    SetWidthProportional(pMenu, -1.0f);
    SetHeightProportional(pMenu, -1.0f);
    pMenu->SetWidth(380);
    pMenu->SetAutoHeight(true);
    pMenu->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pMenu->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);

    Element* pText = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pText->SetWidth(360);
    pText->SetAutoHeight(true);
    pText->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pText->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pText->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pText->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sQuickMenuTitle), false, false);
    pText->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sQuickMenuInstruc), false, false);

    // Keys 1 to 5.
    Element* pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoHeight(true);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    Element* pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_One, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(1), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    Element* pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "1", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Two, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(2), 1);
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "2", false, false);
    pNumber->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pNumber->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Three, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(3), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "3", false, false);
    pNumber->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pNumber->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Four, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(4), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "4", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Five, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(5), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "5", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    // Keys 6 to 0.
    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoHeight(true);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Six, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(6), 1);
    pSlot->m_iPaddingAllSides = 6;
    pSlot->m_iBorderAllSides = 4;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "6", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Seven, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(7), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "7", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Eight, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(8), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "8", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Nine, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 6;
    SetHandler(pSlot, UI_PROPERTY_HELP, (void*)UI_QuickKeyHelp);
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(9), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    SetHandler(pSlot, UI_PROPERTY_CLICK, (void*)UI_AskAssignQuickKey);
    pNumber = pSlot->CreateLabel(UI_PROPERTY_NULL, "9", false, false);
    pNumber->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pNumber->m_iBorderLeft = 20;
    pNumber->m_bFlagConsumeMouseEvents = false;

    pSlot = pRow->CreateNif((unsigned short)g_idMenuQuick_Quick_Zero, "menu_thin_border.NIF", false);
    pSlot->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(60), 1);
    pSlot->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(60), 1);
    pSlot->m_iBorderAllSides = 4;
    pSlot->m_iPaddingAllSides = 10;
    pSlot->SetProperty((Property)(unsigned short)g_idMenuQuick_quickobject, IntegerValue(10), 1);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pSlot->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    // The last key always stands for the bare hands.
    sprintf(pcPath, "%s\\k\\%s", g_szIconsDir, "Stealth_HandToHand.tga");
    Element* pIcon = pSlot->CreateImage(UI_PROPERTY_NULL, pcPath, false);
    pIcon->SetWidth(32);
    pIcon->SetHeight(32);
    pIcon->m_iBorderAllSides = 4;
    pIcon->m_bFlagConsumeMouseEvents = false;

    pRow = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    SetWidthProportional(pRow, 1.0f);
    pRow->SetAutoHeight(true);
    pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    Element* pButton = pRow->CreateWidget((unsigned short)g_idMenuQuick_button_cancel, UI_CreatePartButton, false);
    pButton->SetText(SETTING_TEXT(GMST_sOK));
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_CloseQuickMenu);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(4), 1);
    pButton->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
}
