// The main menu (MenuOptions): a column of seven picture buttons, and the game's version in
// the corner of the screen. Each button is a block with a picture for each of its states.
#include <windows.h>
#include <stdio.h>
#include <game/screen_polygon.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

extern char g_szTextures[];                     // 0x00775a58: "Textures"
extern NiNode* g_pScreenTextRoot;               // 0x007c6cb0: working name
extern NiPointer<NiAVObject> g_spVersionText;   // 0x007d4f48: working name
extern bool g_bScreenTextWasHidden;             // 0x007d4fe4: working name
extern UI_ID g_idMenuMulti_hide_all_multimenu;
extern UI_ID g_idPartNonDragMenu_main;
extern UI_ID g_idMenuOptions_Return_container;
extern UI_ID g_idMenuOptions_Returnidlebutton;
extern UI_ID g_idMenuOptions_Returnoverbutton;
extern UI_ID g_idMenuOptions_Returnpressedbutton;
extern UI_ID g_idMenuOptions_New_container;
extern UI_ID g_idMenuOptions_Newidlebutton;
extern UI_ID g_idMenuOptions_Newoverbutton;
extern UI_ID g_idMenuOptions_Newpressedbutton;
extern UI_ID g_idMenuOptions_Save_container;
extern UI_ID g_idMenuOptions_Saveidlebutton;
extern UI_ID g_idMenuOptions_Saveoverbutton;
extern UI_ID g_idMenuOptions_Savepressedbutton;
extern UI_ID g_idMenuOptions_Load_container;
extern UI_ID g_idMenuOptions_Loadidlebutton;
extern UI_ID g_idMenuOptions_Loadoverbutton;
extern UI_ID g_idMenuOptions_Loadpressedbutton;
extern UI_ID g_idMenuOptions_Options_container;
extern UI_ID g_idMenuOptions_Optionsidlebutton;
extern UI_ID g_idMenuOptions_Optionsoverbutton;
extern UI_ID g_idMenuOptions_Optionspressedbutton;
extern UI_ID g_idMenuOptions_Credits_container;
extern UI_ID g_idMenuOptions_Creditsidlebutton;
extern UI_ID g_idMenuOptions_Creditsoverbutton;
extern UI_ID g_idMenuOptions_Creditspressedbutton;
extern UI_ID g_idMenuOptions_Exit_container;
extern UI_ID g_idMenuOptions_Exitidlebutton;
extern UI_ID g_idMenuOptions_Exitoverbutton;
extern UI_ID g_idMenuOptions_Exitpressedbutton;

int GetGameLanguage();                          // 0x004678f0: working name
// Replaces the text shown straight on the screen. Working name.
void ShowScreenText(NiPointer<NiAVObject>& spText, int iFont, float fX, float fY, const char* pcText,
                    int iFlags, const PackedColor* pColor);   // 0x00416870
void UI_IsConsoleEvent();                       // 0x0058f790
bool UI_DetachOptionsBackground(Element* pMenu);   // 0x005fcb30
bool UI_OptionsSaveNameFocus(int iA, int iB, int iC, int iD, Element* pSource);   // 0x005fd120
bool UI_OptionsReturnButton();
bool InitUI005fddc0();
bool InitUI005fde60();
bool InitUI005fdf00();
bool UI_OptionsNewButton();
bool UI_ShowNewButtonPressed();
bool InitUI005fce50();
bool InitUI005fcef0();
bool UI_OptionsSaveButton();
bool InitUI005fd080();
bool InitUI005fd190();
bool InitUI005fd230();
bool UI_OptionsReturn();
bool InitUI005fd310();
bool InitUI005fd3b0();
bool InitUI005fd450();
bool UI_OptionsToLastPage();
bool InitUI005fd560();
bool InitUI005fd600();
bool InitUI005fd6a0();
bool UI_PlayCredits();
bool InitUI005fd890();
bool InitUI005fd930();
bool InitUI005fd9d0();
bool UI_OptionsAskQuit();
bool InitUI005fdaf0();
bool InitUI005fdb90();
bool InitUI005fdc30();
bool UI_AskBeforeLeaving();

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

void UI_BuildOptionsMenu(Element* pMenu) {   // 0x005fb660
    // Language 1 has wider pictures for a new and a saved game.
    int iWidth;
    switch (GetGameLanguage()) {
    case 1:
        iWidth = 248;
        break;
    default:
        iWidth = 120;
        break;
    }

    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuOptions, UI_CreatePartNonDragMenu, true);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_hide_all_multimenu, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    pMenu->m_fAbsolutePositionAlignX = 0.5f;
    pMenu->m_fAbsolutePositionAlignY = 0.95f;
    pMenu->SetMenuAlpha(0.0f);
    pMenu->m_iPaddingAllSides = 0;
    pMenu->SetIcon("");
    pMenu->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_FALSE), 0x10);
    pMenu->SetHeight(350);
    pMenu->SetWidth(iWidth);
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (void*)UI_IsConsoleEvent);
    pMenu->SetProperty(UI_PROPERTY_DESTROY, (int)UI_DetachOptionsBackground, 8);
    SetHandler(pMenu, UI_PROPERTY_ENTER, (void*)UI_OptionsSaveNameFocus);
    Element* pMain = pMenu->Get58(g_idPartNonDragMenu_main);
    pMain->SetIcon("");
    pMain->m_iPaddingAllSides = 0;
    pMain->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pMain->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);

    Element* pColumn = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    pColumn->SetAutoWidth(true);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pColumn->m_iBorderAllSides = 0;
    pColumn->m_iPaddingAllSides = 0;
    pColumn->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pColumn->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
    char* pcPath = g_kThreadSafeStringBuffer.Get();

    Element* pButton = pColumn->CreateBlock(g_idMenuOptions_Return_container, false);
    pButton->SetWidth(120);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsReturnButton);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fddc0);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fde60);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fdf00);
    sprintf(pcPath, "%s\\menu_return.tga", g_szTextures);
    Element* pPicture = pButton->CreateImage(g_idMenuOptions_Returnidlebutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    sprintf(pcPath, "%s\\menu_return_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Returnoverbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_return_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Returnpressedbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    pButton = pColumn->CreateBlock(g_idMenuOptions_New_container, false);
    pButton->SetWidth(iWidth);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsNewButton);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)UI_ShowNewButtonPressed);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fce50);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fcef0);
    sprintf(pcPath, "%s\\menu_newgame.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Newidlebutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_newgame_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Newoverbutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_newgame_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Newpressedbutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    if (GetPrivateProfileIntA("General", "QuickStart", 0, ".\\Morrowind.ini") == 1) {
        Element* pQuickStart = pButton->CreateWidget(g_idMenuOptions_Newidlebutton, UI_CreatePartButton, false);
        pQuickStart->SetAutoWidth(false);
        pQuickStart->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(200), 1);
        pQuickStart->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pQuickStart->SetProperty(UI_PROPERTY_BORDER_BOTTOM, IntegerValue(5), 1);
        pQuickStart->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
        SetHandler(pQuickStart, UI_PROPERTY_CLICK, (void*)UI_AskBeforeLeaving);
        pQuickStart->SetText("QuickStart");
    } else {
        g_pWorldController->m_abFlagUnknownE4[2] = false;
    }

    pButton = pColumn->CreateBlock(g_idMenuOptions_Save_container, false);
    pButton->SetWidth(iWidth);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsSaveButton);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fd080);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fd190);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fd230);
    sprintf(pcPath, "%s\\menu_savegame.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Saveidlebutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_savegame_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Saveoverbutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_savegame_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Savepressedbutton, pcPath, false);
    pPicture->SetWidth(iWidth);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    pButton = pColumn->CreateBlock(g_idMenuOptions_Load_container, false);
    pButton->SetWidth(120);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsReturn);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fd310);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fd3b0);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fd450);
    sprintf(pcPath, "%s\\menu_loadgame.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Loadidlebutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_loadgame_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Loadoverbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_loadgame_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Loadpressedbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    pButton = pColumn->CreateBlock(g_idMenuOptions_Options_container, false);
    pButton->SetWidth(120);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsToLastPage);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fd560);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fd600);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fd6a0);
    sprintf(pcPath, "%s\\menu_options.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Optionsidlebutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_options_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Optionsoverbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_options_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Optionspressedbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    pButton = pColumn->CreateBlock(g_idMenuOptions_Credits_container, false);
    pButton->SetWidth(120);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_PlayCredits);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fd890);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fd930);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fd9d0);
    sprintf(pcPath, "%s\\menu_credits.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Creditsidlebutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_credits_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Creditsoverbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_credits_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Creditspressedbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    pButton = pColumn->CreateBlock(g_idMenuOptions_Exit_container, false);
    pButton->SetWidth(120);
    pButton->SetHeight(50);
    pButton->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    SetHandler(pButton, UI_PROPERTY_CLICK, (void*)UI_OptionsAskQuit);
    SetHandler(pButton, UI_PROPERTY_PRESSED, (void*)InitUI005fdaf0);
    SetHandler(pButton, UI_PROPERTY_OVER, (void*)InitUI005fdb90);
    SetHandler(pButton, UI_PROPERTY_IDLE, (void*)InitUI005fdc30);
    sprintf(pcPath, "%s\\menu_exitgame.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Exitidlebutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcPath, "%s\\menu_exitgame_over.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Exitoverbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);
    sprintf(pcPath, "%s\\menu_exitgame_pressed.tga", g_szTextures);
    pPicture = pButton->CreateImage(g_idMenuOptions_Exitpressedbutton, pcPath, false);
    pPicture->SetWidth(120);
    pPicture->SetHeight(50);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pPicture->m_bFlagConsumeMouseEvents = false;
    pPicture->SetVisible(false);

    DWORD dwHandle;
    DWORD dwSize = GetFileVersionInfoSizeA("Morrowind.EXE", &dwHandle);
    if (dwSize) {
        char* pcInfo = new char[dwSize];
        GetFileVersionInfoA("Morrowind.EXE", dwHandle, dwSize, pcInfo);
        char* pcVersion;
        UINT uiLength;
        VerQueryValueA(pcInfo, "\\StringFileInfo\\040904b0\\ProductVersion", (void**)&pcVersion, &uiLength);
        g_bScreenTextWasHidden = g_pScreenTextRoot->GetAppCulled();
        if (g_bScreenTextWasHidden) g_pScreenTextRoot->SetAppCulled(false);
        NiPoint3 kNormal(0.0f, 0.0f, 0.0f);
        UI_GetPaletteColour(kNormal, UI_PROPERTY_NORMAL_COLOR);
        PackedColor kColor(kNormal.x, kNormal.y, kNormal.z, 1.0f);
        ShowScreenText(g_spVersionText, 1, 1.0f - g_pWorldController->m_iViewWidth * 0.5f,
                       1.0f - g_pWorldController->m_iViewHeight * 0.5f, pcVersion, 1, &kColor);
        delete[] pcInfo;
    }
}
