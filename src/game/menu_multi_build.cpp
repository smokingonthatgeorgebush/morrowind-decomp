// The HUD's default layout: the map, weapon, spell, fill bars and magic effects in the
// bottom row, and the notices above it.
#include <stdio.h>
#include <string.h>
#include <game/asset_files.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern char g_szEmptyString[];                   // 0x007c6180
extern char g_szDefaultIconFormat[];             // 0x00775a64: "%s\\Default Icon.tga"
extern char g_szIconPathFormat[];                // 0x00775a78: "%s\\%s"
extern char g_szIconsDir[];                      // 0x00775a80: "Icons"
extern UI_ID g_idPartNonDragMenu_main;           // 0x007d7e50
extern UI_ID g_idPartFillbar_show_text;          // 0x007d7af4
extern UI_ID g_idMenuMulti_main;                 // 0x007d4b02
extern UI_ID g_idMenuMulti_map_notify;           // 0x007d4abc
extern UI_ID g_idMenuMulti_bottom_row;           // 0x007d4a38
extern UI_ID g_idMenuMulti_weapon_magic_notify;  // 0x007d4aea
extern UI_ID g_idMenuMulti_npc_health_bar;       // 0x007d4b20
extern UI_ID g_idMenuMulti_fillbars_layout;      // 0x007d4b3e
extern UI_ID g_idMenuStat_health_fillbar;        // 0x007d6d74
extern UI_ID g_idMenuStat_magic_fillbar;         // 0x007d6d44
extern UI_ID g_idMenuStat_fatigue_fillbar;       // 0x007d6bf6
extern UI_ID g_idMenuMulti_weapon_layout;        // 0x007d49fc
extern UI_ID g_idMenuMulti_enchantment_icon;     // 0x007d4b2e
extern UI_ID g_idMenuMulti_weapon_icon;          // 0x007d4aa8
extern UI_ID g_idMenuMulti_weapon_fill;          // 0x007d4a36
extern UI_ID g_idMenuMulti_magic_fill;           // 0x007d4a9c
extern UI_ID g_idMenuMulti_sneak_icon;           // 0x007d4a0c
extern UI_ID g_idMenuMulti_magic_icons_layout;   // 0x007d4a28
extern UI_ID g_idMenuMulti_magic_icons_box;      // 0x007d4a34
extern UI_ID g_idMenuMulti_magic_icons_1;        // 0x007d4a7c
extern UI_ID g_idMenuMulti_magic_icons_2;        // 0x007d4ab2
extern UI_ID g_idMenuMulti_magic_icons_3;        // 0x007d49f4
extern UI_ID g_idMenuMap_panel;                  // 0x007d45ae
extern UI_ID g_idMenuMap_pane;                   // 0x007d4750
extern UI_ID g_idMenuMap_map_pane;               // 0x007d45f0
extern UI_ID g_idMenuMap_local_player;           // 0x007d4642

bool UI_MapStartDrag(int iA, int iB, int iC, int iD, Element* pSource);               // 0x005eef60
bool UI_ClearMapDoor(Element* pElement, int iA, int iB, int iC, Element* pSource);    // 0x005ef550

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetShowText(Element* pBar, Property eShown) {
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_show_text, IntegerValue(eShown), 0x10);
}

static inline void SetBarColour(Element* pBar, int iColour) {
    PropertyValue kValue;
    kValue.m_fFloat = UI_GetColorRed(iColour);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kValue, 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(iColour)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(iColour)), 2);
}

static inline void BuildIconPath(char* pcPath, const char* pcIcon) {
    bool bEmpty = false;
    if (strlen(pcIcon) == 0) bEmpty = true;
    sprintf(pcPath, g_szIconPathFormat, g_szIconsDir, pcIcon);
    if (!ResolveAssetPath(pcPath, 0) || bEmpty) sprintf(pcPath, g_szDefaultIconFormat, g_szIconsDir);
}

void UI_BuildMultiMenu(Element* pMenu) {   // 0x005f3180
    char* pcPath = g_kThreadSafeStringBuffer.Get();
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    pMenu->ReattachToParent(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuMulti, UI_CreatePartNonDragMenu, true);
    pMenu->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_FALSE), 0x10);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    pMenu->m_fAbsolutePositionAlignY = pMenu->m_fAbsolutePositionAlignX = -1.0f;
    pMenu->m_bFlagConsumeMouseEvents = false;
    pMenu->SetWidth(g_pWorldController->m_iViewWidth);
    pMenu->SetHeight(g_pWorldController->m_iViewHeight);
    Element* pDefaultFrame = UI_GetNonDragMenuMain(pMenu);
    pDefaultFrame->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);

    Element* pFrame = pMenu->Get58(g_idPartNonDragMenu_main);
    pFrame->SetIcon(g_szEmptyString);
    pFrame->m_bFlagConsumeMouseEvents = false;

    Element* pMain = pFrame->CreateBlock(g_idMenuMulti_main, false);
    pMain->m_fHeightProportional = pMain->m_fWidthProportional = 1.0f;
    pMain->m_bFlagConsumeMouseEvents = false;
    pMain->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
    pMain->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    Element* pMapNotice = pMain->CreateLabel(g_idMenuMulti_map_notify, g_szEmptyString, false, false);
    pMapNotice->m_bFlagConsumeMouseEvents = false;
    pMapNotice->m_iBorderAllSides = 4;

    Element* pBottomRow = pFrame->CreateBlock(g_idMenuMulti_bottom_row, false);
    pBottomRow->m_fWidthProportional = 1.0f;
    pBottomRow->SetAutoHeight(true);
    pBottomRow->m_bFlagConsumeMouseEvents = false;
    pBottomRow->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    pBottomRow->m_iBorderTop = 4;

    Element* pLeft = pBottomRow->CreateBlock(UI_PROPERTY_NULL, false);
    pLeft->SetAutoWidth(true);
    pLeft->SetAutoHeight(true);
    pLeft->m_bFlagConsumeMouseEvents = false;
    pLeft->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    Element* pNotice = pLeft->CreateLabel(g_idMenuMulti_weapon_magic_notify, g_szEmptyString, false, false);
    pNotice->m_bFlagConsumeMouseEvents = false;
    pNotice->m_iBorderAllSides = 4;

    Element* pEnemyBack = pLeft->CreateRect(UI_PROPERTY_NULL, false, false);
    pEnemyBack->SetAutoWidth(true);
    pEnemyBack->SetAutoHeight(true);
    pEnemyBack->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pEnemyBack->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pEnemyBack->m_iBorderAllSides = 2;
    pEnemyBack->m_iBorderBottom = 0;
    Element* pEnemyBar = pEnemyBack->CreateWidget(g_idMenuMulti_npc_health_bar, UI_CreatePartFillbar, false);
    SetShowText(pEnemyBar, UI_PROPERTY_TRUE);
    pEnemyBar->SetWidth(65);
    pEnemyBar->SetHeight(12);
    pEnemyBar->m_iBorderAllSides = 0;
    SetBarColour(pEnemyBar, UI_PROPERTY_HEALTH_NPC_COLOR);
    SetShowText(pEnemyBar, UI_PROPERTY_FALSE);
    pEnemyBar->SetFlag57F2(0);

    Element* pRow = pLeft->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->SetAutoWidth(true);
    pRow->SetAutoHeight(true);
    pRow->m_bFlagConsumeMouseEvents = false;
    Element* pBars = pRow->CreateBlock(g_idMenuMulti_fillbars_layout, false);
    pBars->SetAutoWidth(true);
    pBars->SetAutoHeight(true);
    pBars->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pBars->SetProperty(UI_PROPERTY_CLICK, (int)UI_StatMenuPaneEvent, 0x20);

    Element* pHealthBack = pBars->CreateRect(UI_PROPERTY_NULL, false, false);
    pHealthBack->SetAutoWidth(true);
    pHealthBack->SetAutoHeight(true);
    pHealthBack->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pHealthBack->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pHealthBack->m_iBorderAllSides = 2;
    pHealthBack->m_iBorderBottom = 0;
    Element* pHealthBar = pHealthBack->CreateWidget(g_idMenuStat_health_fillbar, UI_CreatePartFillbar, false);
    SetShowText(pHealthBar, UI_PROPERTY_TRUE);
    pHealthBar->SetWidth(65);
    pHealthBar->SetHeight(12);
    pHealthBar->m_iBorderAllSides = 0;
    SetBarColour(pHealthBar, UI_PROPERTY_HEALTH_COLOR);
    SetShowText(pHealthBar, UI_PROPERTY_FALSE);

    Element* pMagicBack = pBars->CreateRect(UI_PROPERTY_NULL, false, false);
    pMagicBack->SetAutoWidth(true);
    pMagicBack->SetAutoHeight(true);
    pMagicBack->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pMagicBack->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMagicBack->m_iBorderAllSides = 2;
    pMagicBack->m_iBorderTop = 1;
    pMagicBack->m_iBorderBottom = 1;
    Element* pMagicBar = pMagicBack->CreateWidget(g_idMenuStat_magic_fillbar, UI_CreatePartFillbar, false);
    SetShowText(pMagicBar, UI_PROPERTY_TRUE);
    pMagicBar->SetWidth(65);
    pMagicBar->SetHeight(12);
    pMagicBar->m_iBorderAllSides = 0;
    SetBarColour(pMagicBar, UI_PROPERTY_MAGIC_COLOR);
    SetShowText(pMagicBar, UI_PROPERTY_FALSE);

    Element* pFatigueBack = pBars->CreateRect(UI_PROPERTY_NULL, false, false);
    pFatigueBack->SetAutoWidth(true);
    pFatigueBack->SetAutoHeight(true);
    pFatigueBack->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pFatigueBack->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pFatigueBack->m_iBorderTop = 0;
    pFatigueBack->m_iBorderAllSides = 2;
    Element* pFatigueBar = pFatigueBack->CreateWidget(g_idMenuStat_fatigue_fillbar, UI_CreatePartFillbar, false);
    SetShowText(pFatigueBar, UI_PROPERTY_TRUE);
    pFatigueBar->SetWidth(65);
    pFatigueBar->SetHeight(12);
    pFatigueBar->m_iBorderAllSides = 0;
    SetBarColour(pFatigueBar, UI_PROPERTY_FATIGUE_COLOR);
    SetShowText(pFatigueBar, UI_PROPERTY_FALSE);

    Element* pIconColumn = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pIconColumn->SetAutoWidth(true);
    pIconColumn->SetAutoHeight(true);
    pIconColumn->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pIconColumn->m_bFlagConsumeMouseEvents = false;
    Element* pSpace = pIconColumn->CreateBlock(UI_PROPERTY_NULL, false);
    pSpace->m_fHeightProportional = pSpace->m_fWidthProportional = 1.0f;
    Element* pIcons = pIconColumn->CreateBlock(UI_PROPERTY_NULL, false);
    pIcons->SetAutoWidth(true);
    pIcons->SetAutoHeight(true);

    Element* pWeapon = pIcons->CreateRect(g_idMenuMulti_weapon_layout, false, false);
    pWeapon->SetAutoWidth(true);
    pWeapon->SetAutoHeight(true);
    pWeapon->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pWeapon->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pWeapon->m_iBorderAllSides = 2;
    pWeapon->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pWeapon->SetProperty(UI_PROPERTY_HELP, (int)UI_CurrentMagicHelpEvent, 0x20);
    Element* pBorder = pWeapon->CreateNif(UI_PROPERTY_NULL, "menu_thin_border.NIF", false);
    pBorder->SetAutoWidth(true);
    pBorder->SetAutoHeight(true);
    pBorder->m_iPaddingAllSides = 2;
    pBorder->SetProperty(UI_PROPERTY_CLICK, (int)UI_InventoryMenuPaneEvent, 0x20);
    Element* pWeaponMark = pBorder->CreateImage(g_idMenuMulti_enchantment_icon, "Textures\\menu_icon_magic_mini.tga", false);
    pWeaponMark->SetWidth(32);
    pWeaponMark->SetHeight(32);
    pWeaponMark->m_fAbsolutePositionAlignY = pWeaponMark->m_fAbsolutePositionAlignX = 0.5f;
    pWeaponMark->SetFlag57F2(0);
    pWeaponMark->m_bFlagConsumeMouseEvents = false;
    BuildIconPath(pcPath, "k\\Stealth_HandToHand.tga");
    Element* pWeaponIcon = pBorder->CreateImage(g_idMenuMulti_weapon_icon, pcPath, false);
    pWeaponIcon->SetProperty(UI_PROPERTY_CLICK, (int)UI_InventoryMenuPaneEvent, 0x20);
    pWeaponIcon->SetWidth(32);
    pWeaponIcon->SetHeight(32);
    pWeaponIcon->m_bFlagConsumeMouseEvents = false;
    Element* pWeaponBar = pWeapon->CreateWidget(g_idMenuMulti_weapon_fill, UI_CreatePartFillbar, false);
    SetShowText(pWeaponBar, UI_PROPERTY_TRUE);
    pWeaponBar->SetWidth(36);
    pWeaponBar->SetHeight(6);
    pWeaponBar->m_iBorderAllSides = 0;
    // The blue and green parts are given the red one too.
    PropertyValue kWeaponRed;
    kWeaponRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_WEAPON_FILL_COLOR);
    pWeaponBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kWeaponRed, 2);
    pWeaponBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue,
        FloatValue(UI_GetColorRed(UI_PROPERTY_WEAPON_FILL_COLOR)), 2);
    pWeaponBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green,
        FloatValue(UI_GetColorRed(UI_PROPERTY_WEAPON_FILL_COLOR)), 2);
    SetShowText(pWeaponBar, UI_PROPERTY_FALSE);
    pWeaponBar->SetProperty(UI_PROPERTY_CLICK, (int)UI_InventoryMenuPaneEvent, 0x20);

    Element* pMagic = pIcons->CreateRect(g_idMenuMulti_magic_layout, false, false);
    pMagic->SetAutoWidth(true);
    pMagic->SetAutoHeight(true);
    pMagic->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pMagic->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMagic->m_iBorderAllSides = 2;
    pMagic->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMagic->SetProperty(UI_PROPERTY_HELP, (int)UI_MultiMagicIconEvent, 0x20);
    pBorder = pMagic->CreateNif(UI_PROPERTY_NULL, "menu_thin_border.NIF", false);
    pBorder->SetWidth(36);
    pBorder->SetHeight(36);
    pBorder->m_iPaddingAllSides = 2;
    pBorder->SetProperty(UI_PROPERTY_CLICK, (int)UI_MagicMenuPaneEvent, 0x20);
    Element* pMagicMark = pBorder->CreateImage(g_idMenuMulti_enchantment_icon, "Textures\\menu_icon_magic_mini.tga", false);
    pMagicMark->SetWidth(32);
    pMagicMark->SetHeight(32);
    pMagicMark->m_fAbsolutePositionAlignY = pMagicMark->m_fAbsolutePositionAlignX = 0.5f;
    pMagicMark->SetFlag57F2(0);
    pMagicMark->m_bFlagConsumeMouseEvents = false;
    BuildIconPath(pcPath, g_szEmptyString);
    Element* pMagicIcon = pBorder->CreateImage(g_idMenuMulti_magic_icon, pcPath, false);
    pMagicIcon->SetProperty(UI_PROPERTY_CLICK, (int)UI_MagicMenuPaneEvent, 0x20);
    pMagicIcon->SetWidth(32);
    pMagicIcon->SetHeight(32);
    pMagicIcon->SetFlag57F2(0);
    pMagicIcon->m_bFlagConsumeMouseEvents = false;
    Element* pCastBar = pMagic->CreateWidget(g_idMenuMulti_magic_fill, UI_CreatePartFillbar, false);
    SetShowText(pCastBar, UI_PROPERTY_TRUE);
    pCastBar->SetWidth(36);
    pCastBar->SetHeight(6);
    pCastBar->m_iBorderAllSides = 0;
    // Here they change places.
    PropertyValue kMagicRed;
    kMagicRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_MAGIC_FILL_COLOR);
    pCastBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kMagicRed, 2);
    pCastBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue,
        FloatValue(UI_GetColorGreen(UI_PROPERTY_MAGIC_FILL_COLOR)), 2);
    pCastBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green,
        FloatValue(UI_GetColorBlue(UI_PROPERTY_MAGIC_FILL_COLOR)), 2);
    SetShowText(pCastBar, UI_PROPERTY_FALSE);
    pCastBar->SetProperty(UI_PROPERTY_CLICK, (int)UI_MagicMenuPaneEvent, 0x20);

    Element* pSneak = pIcons->CreateRect(g_idMenuMulti_sneak_icon, false, false);
    pSneak->SetAutoWidth(true);
    pSneak->SetAutoHeight(true);
    pSneak->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pSneak->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pSneak->m_iBorderAllSides = 2;
    pSneak->m_iBorderBottom = 6;
    pSneak->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pSneak->SetFlag57F2(0);
    pBorder = pSneak->CreateNif(UI_PROPERTY_NULL, "menu_thin_border.NIF", false);
    pBorder->SetAutoWidth(true);
    pBorder->SetAutoHeight(true);
    pBorder->m_iPaddingAllSides = 2;
    pBorder->SetProperty(UI_PROPERTY_CLICK, (int)UI_InventoryMenuPaneEvent, 0x20);
    sprintf(pcPath, "%s\\k\\%s", g_szIconsDir, "Stealth_Sneak.tga");
    Element* pSneakIcon = pBorder->CreateImage(UI_PROPERTY_NULL, pcPath, false);
    pSneakIcon->SetWidth(32);
    pSneakIcon->SetHeight(32);
    pSneakIcon->m_bFlagConsumeMouseEvents = false;

    Element* pRight = pBottomRow->CreateBlock(UI_PROPERTY_NULL, false);
    pRight->m_fWidthProportional = 1.0f;
    pRight->SetAutoHeight(true);
    pRight->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    pRight->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    pRight->m_bFlagConsumeMouseEvents = false;
    Element* pEffects = pRight->CreateBlock(g_idMenuMulti_magic_icons_layout, false);
    pEffects->m_fWidthProportional = 1.0f;
    pEffects->SetAutoHeight(true);
    pEffects->m_bFlagConsumeMouseEvents = false;
    pEffects->m_iBorderAllSides = 2;
    pEffects->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    pEffects->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    Element* pEffectBox = pEffects->CreateBlock(g_idMenuMulti_magic_icons_box, false);
    pEffectBox->SetAutoWidth(true);
    pEffectBox->SetAutoHeight(true);
    pEffectBox->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pEffectBox->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(1.0f), 2);
    pEffectBox->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(1.0f), 2);
    pBorder = pEffectBox->CreateNif(g_idMenuMulti_magic_icons_3, "menu_thin_border.NIF", false);
    pBorder->SetAutoWidth(true);
    pBorder->SetAutoHeight(true);
    pBorder->m_iPaddingAllSides = 2;
    pBorder->m_iPaddingBottom = 0;
    pBorder = pEffectBox->CreateNif(g_idMenuMulti_magic_icons_2, "menu_thin_border.NIF", false);
    pBorder->SetAutoWidth(true);
    pBorder->SetAutoHeight(true);
    pBorder->m_iPaddingAllSides = 2;
    pBorder->m_iPaddingBottom = 0;
    pBorder = pEffectBox->CreateNif(g_idMenuMulti_magic_icons_1, "menu_thin_border.NIF", false);
    pBorder->SetAutoWidth(true);
    pBorder->SetAutoHeight(true);
    pBorder->m_iPaddingAllSides = 2;

    Element* pMap = pRight->CreateRect(UI_PROPERTY_NULL, false, false);
    pMap->SetAutoWidth(true);
    pMap->SetAutoHeight(true);
    pMap->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pMap->m_iBorderAllSides = 2;
    Element* pMapPanel = pMap->CreateNif(g_idMenuMap_panel, "menu_thin_border.NIF", false);
    pMapPanel->SetWidth(65);
    pMapPanel->SetHeight(65);
    pMapPanel->m_iPaddingAllSides = 2;
    pMapPanel->SetProperty(UI_PROPERTY_CHILD_OFFSET_X, FloatValue(0.0f), 2);
    pMapPanel->SetProperty(UI_PROPERTY_CHILD_OFFSET_Y, FloatValue(0.0f), 2);
    pMapPanel->SetProperty(UI_PROPERTY_CLICK, (int)UI_MapMenuPaneEvent, 0x20);
    Element* pMapBlock = pMapPanel->CreateBlock(UI_PROPERTY_NULL, false);
    pMapBlock->SetAutoWidth(true);
    pMapBlock->SetAutoHeight(true);
    Element* pMapPane = pMapBlock->CreateRect(g_idMenuMap_pane, false, false);
    pMapPane->SetAutoWidth(true);
    pMapPane->SetAutoHeight(true);
    pMapPane->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMapPane->SetPaletteColour(UI_PROPERTY_BACKGROUND_COLOR);
    pMapPane->SetProperty(UI_PROPERTY_USE_GLOBAL_ALPHA, IntegerValue(UI_PROPERTY_TRUE), 0x10);
    pMapPane->SetProperty(UI_PROPERTY_OVER, (int)UI_MapStartDrag, 0x20);
    pMapPane->SetProperty(UI_PROPERTY_IDLE, (int)UI_ClearMapDoor, 0x20);
    Element* pMapCells = pMapPane->CreateRect(g_idMenuMap_map_pane, false, false);
    pMapCells->SetAutoWidth(true);
    pMapCells->SetAutoHeight(true);
    pMapCells->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
    pMapCells->SetMenuAlpha(0.0f);
    pMapCells->m_bFlagConsumeMouseEvents = false;
    Element* pCompass = pMapPanel->CreateImage(g_idMenuMap_local_player, "Textures\\compass.tga", false);
    pCompass->m_fAbsolutePositionAlignY = pCompass->m_fAbsolutePositionAlignX = -99.0f;
    pCompass->SetProperty(UI_PROPERTY_NODE_OFFSET_X, IntegerValue(-16), 1);
    pCompass->SetProperty(UI_PROPERTY_NODE_OFFSET_Y, IntegerValue(16), 1);
    pCompass->m_bFlagConsumeMouseEvents = false;
    pCompass->SetColourFields(1.0f, 1.0f, 1.0f, 1.0f);

    pMenu->SetMenuAlpha(0.0f);
}
