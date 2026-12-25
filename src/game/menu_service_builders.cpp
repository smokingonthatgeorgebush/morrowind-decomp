// Building the repair, spell, training and travel service menus. Function names are
// working names.
#include <stdio.h>
#include <game/mobile.h>
#include <game/game.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuServiceRepair_ServiceList;     // 0x007d6054
extern UI_ID g_idMenuServiceRepair_Okbutton;        // 0x007d6008
extern UI_ID g_idMenuServiceSpells;                 // 0x007d6208
extern UI_ID g_idMenuServiceSpells_ServiceList;     // 0x007d61c2
extern UI_ID g_idMenuServiceSpells_Okbutton;        // 0x007d61b8
extern UI_ID g_idMenuServiceTraining;               // 0x007d6300
extern UI_ID g_idMenuServiceTraining_ServiceList;   // 0x007d6260
extern UI_ID g_idMenuServiceTraining_Okbutton;      // 0x007d62c8
extern UI_ID g_idMenuServiceTravel;                 // 0x007d6330
extern UI_ID g_idMenuServiceTravel_ServiceList;     // 0x007d63b0
extern UI_ID g_idMenuServiceTravel_Okbutton;        // 0x007d638e
extern UI_ID g_idMenuMulti_uses_small_help;         // 0x007d4ae8

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartHorizontalScrollPane();                     // 0x00648fd0
extern "C" void UI_CreatePartButton();                     // 0x00639420
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
bool __cdecl UI_CloseSpellsServiceMenu();   // 0x00616630
bool __cdecl UI_CloseTrainingServiceMenu();   // 0x00618130
bool __cdecl UI_CloseTravelServiceMenu();   // 0x00619590

struct OwnedElement {
    void SetOwner(Element* pOwner);                 // 0x0057b850: working name
};

void UI_BuildRepairServiceMenu(Element* pMenu) {   // 0x00614f20
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuServiceRepair, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x1A4;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xFA;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sServiceRepairTitle), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sRepairServiceTitle), 0, 0);
    Element* pList = pMenu->CreateWidget(g_idMenuServiceRepair_ServiceList, (int)UI_CreatePartHorizontalScrollPane, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_LEFT_TO_RIGHT;
    pFooter->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sGold),
        g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    pFooter->CreateLabel((UI_ID)UI_PROPERTY_NULL, pcBuffer, 0, 0);
    pMenu->SetMenuAlpha(g_pWorldController->m_fMenuAlpha);
    Element* pOk = pFooter->CreateWidget(g_idMenuServiceRepair_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseRepairServiceMenu, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
}

void UI_BuildSpellServiceMenu(Element* pMenu) {   // 0x00616120
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuServiceSpells, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x1C2;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0x122;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetMenuAlpha(g_pWorldController->m_fMenuAlpha);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sServiceSpellsTitle), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellServiceTitle), 0, 0);
    Element* pList = pMenu->CreateWidget(g_idMenuServiceSpells_ServiceList, (int)UI_CreatePartHorizontalScrollPane, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_LEFT_TO_RIGHT;
    pFooter->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sGold),
        g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    pFooter->CreateLabel((UI_ID)UI_PROPERTY_NULL, pcBuffer, 0, 0);
    Element* pOk = pFooter->CreateWidget(g_idMenuServiceSpells_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseSpellsServiceMenu, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
}

void UI_BuildTrainingServiceMenu(Element* pMenu) {   // 0x006178e0
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuServiceTraining, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x140;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xC8;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetMenuAlpha(g_pWorldController->m_fMenuAlpha);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sServiceTrainingTitle), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sTrainingServiceTitle), 0, 0);
    Element* pList = pMenu->CreateWidget(g_idMenuServiceTraining_ServiceList, (int)UI_CreatePartHorizontalScrollPane, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_LEFT_TO_RIGHT;
    pFooter->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sGold),
        g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    pFooter->CreateLabel((UI_ID)UI_PROPERTY_NULL, pcBuffer, 0, 0);
    Element* pOk = pFooter->CreateWidget(g_idMenuServiceTraining_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseTrainingServiceMenu, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOK));
}

void UI_BuildTravelServiceMenu(Element* pMenu) {   // 0x00618f00
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuServiceTravel, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x1F4;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xFA;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    PropertyValue kHelp;
    kHelp.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_uses_small_help, kHelp, 0x10);
    Element* pHeader = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pHeader->m_fUnknown118 = 1.0f;
    pHeader->SetAutoHeight(true);
    PropertyValue kAlign;
    kAlign.m_fFloat = 0.5f;
    pHeader->SetProperty(UI_PROPERTY_ALIGN_X, kAlign, 2);
    Element* pTitle = pHeader->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sServiceTravelTitle), 0, 0);
    pTitle->SetPaletteColour((UI_ID)UI_PROPERTY_HEADER_COLOR);
    pMenu->CreateLabel((UI_ID)UI_PROPERTY_NULL, (const char*)g_pWorldController->GetGameSettingValue(GMST_sTravelServiceTitle), 0, 0);
    PropertyValue kTitleAlign;
    kTitleAlign.m_fFloat = 0.5f;
    pTitle->SetProperty(UI_PROPERTY_ALIGN_X, kTitleAlign, 2);
    Element* pList = pMenu->CreateWidget(g_idMenuServiceTravel_ServiceList, (int)UI_CreatePartHorizontalScrollPane, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    Element* pFooter = pMenu->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kRight;
    kRight.m_fFloat = -1.0f;
    pFooter->SetProperty(UI_PROPERTY_ALIGN_X, kRight, 2);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_LEFT_TO_RIGHT;
    pFooter->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sGold),
        g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    pFooter->CreateLabel((UI_ID)UI_PROPERTY_NULL, pcBuffer, 0, 0);
    Element* pOk = pFooter->CreateWidget(g_idMenuServiceTravel_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetAutoWidth(true);
    pOk->SetAutoHeight(true);
    pOk->SetProperty(UI_PROPERTY_NAME, (int)"MenuServiceTravel_Cancelbutton", 8);
    pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_CloseTravelServiceMenu, 0x20);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sCancel));
}
