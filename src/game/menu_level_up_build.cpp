// The menu in which the player raises attributes after resting: the picture of the
// level reached, the three coins to spend, and the two columns of attributes.
// Function names are working names.
#include <windows.h>
#include <stdio.h>
#include <game/asset_files.h>
#include <game/game_setting_ids.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/statistic.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern char g_szTextures[];                     // 0x00775a58: "Textures"
extern char g_szDefaultIconFormat[];            // 0x00775a64: "%s\\Default Icon.tga"
extern char g_szIconsDir[];                     // 0x00775a80: "Icons"
extern char g_szFormatInt775D8C[];              // 0x00775d8c: "%d"
extern char g_szLevelUpPathFormat[];            // 0x007b7d38: "%s\\levelup\\%s"
extern const char* g_apcLevelUpSkillIcons[];    // 0x007b7b34
extern char g_acLevelUpSkillIconPath[];         // 0x007d3e6c

extern UI_ID g_idMenuMulti_uses_small_help;
extern UI_ID g_idMenuLevelUp;                   // 0x007d4010
extern UI_ID g_idMenuLevelUp_Picture;           // 0x007d3e3c
extern UI_ID g_idMenuLevelUp_Message;           // 0x007d3e5c
extern UI_ID g_idMenuLevelUp_IconTop;           // 0x007d4040
extern UI_ID g_idMenuLevelUp_IconOne;           // 0x007d3fb4
extern UI_ID g_idMenuLevelUp_IconTwo;           // 0x007d3e3e
extern UI_ID g_idMenuLevelUp_IconThree;         // 0x007d3fd4
extern UI_ID g_idMenuLevelUp_IconList;          // 0x007d3fb6
extern UI_ID g_idMenuLevelUp_FirstAttributes;   // 0x007d3e28
extern UI_ID g_idMenuLevelUp_SecondAttributes;  // 0x007d3e34
extern UI_ID g_idMenuLevelUp_FirstNumberList;   // 0x007d4048
extern UI_ID g_idMenuLevelUp_SecondNumberList;  // 0x007d3f8c
extern UI_ID g_idMenuLevelUp_ListNumber;        // 0x007d3ff4
extern UI_ID g_idMenuLevelUp_Okbutton;          // 0x007d3e4c

enum {
    GMST_sLevelUpMenu1 = 0x2A6,
    GMST_sLevelUp = 0x2AB,
    GMST_sLevel = 0x39D
};

void UI_IsConsoleEvent();                       // 0x0058f790
bool UI_LevelUpUndoPick(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005db100
bool UI_LevelUpPick(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);       // 0x005da870
bool UI_LevelUpAttributeHelp(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005dc100
bool UI_LevelUpDone(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);       // 0x005da190

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

// The picture of a level. menu_levelup_icons.cpp has the copy that is called.
static inline char* LevelUpSkillIcon(int iIndex) {
    char acPath[0x100];
    sprintf(acPath, g_szLevelUpPathFormat, g_szTextures, g_apcLevelUpSkillIcons[iIndex]);
    if (!ResolveAssetPath(acPath, g_acLevelUpSkillIconPath)) {
        sprintf(g_acLevelUpSkillIconPath, g_szDefaultIconFormat, g_szTextures);
    }
    return g_acLevelUpSkillIconPath;
}

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetHandler(Element* pElement, Property eEvent, void* pHandler) {
    pElement->SetProperty(eEvent, (int)pHandler, 0x20);
}

// One of the menu's own properties.
static inline void SetNumber(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

// The names and colours of the places a coin can go to.
static inline void SetCoinPlace(Element* pCell, int iPlace) {
    switch (iPlace) {
    case 0:
        pCell->SetProperty(UI_PROPERTY_NAME, (int)"Firstone", 8);
        pCell->m_fRed = 1.0f;
        pCell->m_fBlue = 0.0f;
        pCell->m_fGreen = 0.0f;
        pCell->m_bFlagColourChanged = true;
        break;
    case 1:
        pCell->SetProperty(UI_PROPERTY_NAME, (int)"Secondone", 8);
        pCell->m_fBlue = 1.0f;
        pCell->m_fRed = 0.0f;
        pCell->m_fGreen = 0.0f;
        pCell->m_bFlagColourChanged = true;
        break;
    case 2:
    case 3:
        pCell->SetProperty(UI_PROPERTY_NAME, (int)"Thirdone", 8);
        pCell->m_fGreen = 1.0f;
        pCell->m_fBlue = 0.0f;
        pCell->m_fRed = 0.0f;
        pCell->m_bFlagColourChanged = true;
        break;
    }
}

void UI_BuildLevelUpMenu(Element* pMenu) {   // 0x005d90a0
    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuLevelUp, UI_CreatePartNonDragMenu, true);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_uses_small_help, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (void*)UI_IsConsoleEvent);
    Element* pMain = UI_GetNonDragMenuMain(pMenu);
    pMain->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);

    int iLevel = g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetLevel() + 1;
    char* pcText = g_kThreadSafeStringBuffer.Get();
    char* pcLevel = g_kThreadSafeStringBuffer.GetSecondary();
    char* pcMessage = g_kThreadSafeStringBuffer.GetTertiary();

    Element* pPicture = pMenu->CreateNif(g_idMenuLevelUp_Picture, "menu_thin_border.NIF", false);
    pPicture->SetAutoWidth(true);
    pPicture->m_iPaddingAllSides = 4;
    pPicture->SetAutoHeight(true);
    pPicture->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pPicture->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    Element* pImage = pPicture->CreateImage(UI_PROPERTY_NULL, LevelUpSkillIcon(0), false);
    pImage->SetHeight(192);
    pImage->SetWidth(384);

    sprintf(pcText, "%s %d", SETTING_TEXT(GMST_sLevelUpMenu1), (unsigned short)((NPCInstance*)g_pWorldController->GetMobilePlayer()->GetNPCInstance())->m_pNPC->m_sLevel + 1);
    pMenu->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
    sprintf(pcText, SETTING_TEXT(GMST_sLevelUp));
    sprintf(pcLevel, "%s%d", SETTING_TEXT(GMST_sLevel), iLevel);

    Element* pMessage = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pMessage->SetProperty(UI_PROPERTY_MAX_WIDTH, IntegerValue(400), 1);
    pMessage->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(400), 1);
    pMessage->SetAutoHeight(true);
    pMessage->SetProperty(UI_PROPERTY_BORDER, IntegerValue(10), 1);
    pMessage->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    if (GetPrivateProfileStringA(pcText, pcLevel, "", pcMessage, 0x1000, ".\\Morrowind.ini")) {
        pMessage->CreateLabel(g_idMenuLevelUp_Message, pcMessage, false, false);
    } else if (GetPrivateProfileStringA(pcText, "Default", "", pcMessage, 0x1000, ".\\Morrowind.ini")) {
        pMessage->CreateLabel(g_idMenuLevelUp_Message, pcMessage, false, false);
    }

    Element* pCoins = pMenu->CreateBlock(g_idMenuLevelUp_IconTop, false);
    pCoins->m_fWidthProportional = 1.0f;
    pCoins->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(32), 1);
    pCoins->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
    pCoins->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    sprintf(pcText, "%s\\Tx_goldicon.tga", g_szIconsDir);
    Element* pCoinOne = pCoins->CreateImage(g_idMenuLevelUp_IconOne, pcText, false);
    pCoinOne->SetProperty(UI_PROPERTY_NAME, (int)"MenuLevelUp_IconOne", 8);
    pCoinOne->SetProperty(UI_PROPERTY_BORDER, IntegerValue(10), 1);
    pCoinOne->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(30), 1);
    pCoinOne->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
    pCoinOne->HideWithEvent(true);
    Element* pCoinTwo = pCoins->CreateImage(g_idMenuLevelUp_IconTwo, pcText, false);
    pCoinTwo->SetProperty(UI_PROPERTY_NAME, (int)"MenuLevelUp_IconTwo", 8);
    pCoinTwo->SetProperty(UI_PROPERTY_BORDER, IntegerValue(10), 1);
    pCoinTwo->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(30), 1);
    pCoinTwo->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
    pCoinTwo->HideWithEvent(true);
    Element* pCoinThree = pCoins->CreateImage(g_idMenuLevelUp_IconThree, pcText, false);
    pCoinThree->SetProperty(UI_PROPERTY_NAME, (int)"MenuLevelUp_IconThree", 8);
    pCoinThree->SetProperty(UI_PROPERTY_BORDER, IntegerValue(10), 1);
    pCoinThree->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(30), 1);
    pCoinThree->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
    pCoinThree->HideWithEvent(true);

    // The columns, from left to right: two of coins, the first four attributes,
    // two of coins, and the last four attributes.
    Element* pColumns = pMenu->CreateBlock(g_idMenuLevelUp_IconList, false);
    pColumns->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(400), 1);
    pColumns->SetAutoHeight(true);
    pColumns->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pColumns->SetProperty(UI_PROPERTY_BORDER_LEFT, IntegerValue(10), 1);
    int i;

    Element* pColumn = pColumns->CreateBlock(UI_RegisterID("1"), false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    for (i = 0; i < 4; i++) {
        sprintf(pcText, g_szFormatInt775D8C, i);
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetCoinPlace(pCell, i);
    }

    pColumn = pColumns->CreateBlock(UI_RegisterID("2"), false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    for (i = 0; i < 4; i++) {
        sprintf(pcText, g_szFormatInt775D8C, i);
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetCoinPlace(pCell, i);
    }

    pColumn = pColumns->CreateBlock(g_idMenuLevelUp_FirstAttributes, false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pColumn->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    for (i = 0; i < 4; i++) {
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        Element* pAttribute = pCell->CreateWidget(UI_RegisterID("list"), UI_CreatePartTextSelect, false);
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        sprintf(pcText, "%s %d", SETTING_TEXT(GMST_sAttributeStrength + i), (int)pPlayer->m_akAttributes[i].GetBase());
        pAttribute->SetText(pcText);
        pPlayer = g_pWorldController->GetMobilePlayer();
        if ((int)pPlayer->m_akAttributes[i].GetBase() < 100) {
            SetHandler(pAttribute, UI_PROPERTY_CLICK, (void*)UI_LevelUpPick);
        }
        SetNumber(pAttribute, g_idMenuLevelUp_ListNumber, i);
        pAttribute->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetNumber(pAttribute, g_idMenuLevelUp_IconList, 2);
        SetHandler(pAttribute, UI_PROPERTY_HELP, (void*)UI_LevelUpAttributeHelp);
        PropertyKey kList = *(PropertyKey*)&g_idMenuLevelUp_FirstNumberList;
        Element* pList = (Element*)pMenu->GetProperty(kList, 8, 0, 0).m_pPointer;
        pAttribute->SetProperty((Property)(unsigned short)g_idMenuLevelUp_Message, (int)pList, 8);
    }

    pColumn = pColumns->CreateBlock(UI_RegisterID("6"), false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
    pColumn->SetProperty(UI_PROPERTY_BORDER_LEFT, IntegerValue(5), 1);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    for (i = 0; i < 4; i++) {
        sprintf(pcText, g_szFormatInt775D8C, i);
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetCoinPlace(pCell, i);
    }

    pColumn = pColumns->CreateBlock(UI_RegisterID("6"), false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    for (i = 0; i < 4; i++) {
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(20), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetCoinPlace(pCell, i);
    }

    pColumn = pColumns->CreateBlock(g_idMenuLevelUp_SecondAttributes, false);
    pColumn->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
    pColumn->SetAutoHeight(true);
    pColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    for (i = 4; i < 8; i++) {
        Element* pCell = pColumn->CreateBlock(UI_RegisterID(pcText), false);
        SetHandler(pCell, UI_PROPERTY_CLICK, (void*)UI_LevelUpUndoPick);
        pCell->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
        pCell->SetProperty(UI_PROPERTY_WIDTH, IntegerValue(150), 1);
        pCell->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        Element* pAttribute = pCell->CreateWidget(UI_RegisterID("list2"), UI_CreatePartTextSelect, false);
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        sprintf(pcText, "%s %d", SETTING_TEXT(GMST_sAttributeStrength + i), (int)pPlayer->m_akAttributes[i].GetBase());
        pAttribute->SetText(pcText);
        pPlayer = g_pWorldController->GetMobilePlayer();
        if ((int)pPlayer->m_akAttributes[i].GetBase() < 100) {
            SetHandler(pAttribute, UI_PROPERTY_CLICK, (void*)UI_LevelUpPick);
        }
        SetNumber(pAttribute, g_idMenuLevelUp_ListNumber, i);
        pAttribute->SetProperty(UI_PROPERTY_HEIGHT, IntegerValue(20), 1);
        SetNumber(pAttribute, g_idMenuLevelUp_IconList, 5);
        SetHandler(pAttribute, UI_PROPERTY_HELP, (void*)UI_LevelUpAttributeHelp);
        PropertyKey kList = *(PropertyKey*)&g_idMenuLevelUp_SecondNumberList;
        Element* pList = (Element*)pMenu->GetProperty(kList, 8, 0, 0).m_pPointer;
        pAttribute->SetProperty((Property)(unsigned short)g_idMenuLevelUp_Message, (int)pList, 8);
    }

    Element* pButtons = pMenu->CreateBlock(UI_PROPERTY_NULL, false);
    pButtons->m_fWidthProportional = 1.0f;
    pButtons->SetHeight(40);
    pButtons->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
    Element* pOk = pButtons->CreateWidget(g_idMenuLevelUp_Okbutton, UI_CreatePartButton, false);
    pOk->SetProperty(UI_PROPERTY_NAME, (int)"MenuLevelUp_Okbutton", 8);
    SetHandler(pOk, UI_PROPERTY_CLICK, (void*)UI_LevelUpDone);
    pOk->SetProperty(UI_PROPERTY_BORDER, FloatValue(5.0f), 2);
    pOk->SetText(SETTING_TEXT(GMST_sOK));
}
