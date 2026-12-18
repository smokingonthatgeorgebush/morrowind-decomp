// Building the load and save menus. Function names are working names.
#include <stdio.h>
#include <game/game.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuLoad;                          // 0x007d4080
extern UI_ID g_idMenuLoad_savelabel;                // 0x007d4098
extern UI_ID g_idMenuLoad_SaveScroll;               // 0x007d4070
extern UI_ID g_idMenuLoad_Okbutton;                 // 0x007d4068
extern UI_ID g_idMenuSave;                          // 0x007d5c20
extern UI_ID g_idMenuSave_savelabel;                // 0x007d5bc8
extern UI_ID g_idMenuSave_SaveScroll;               // 0x007d5c0c
extern UI_ID g_idMenuSave_Cancelbutton;             // 0x007d5da8
extern UI_ID g_idMenuMulti_uses_small_help;         // 0x007d4ae8
extern char g_acUnknown7D5C44[];                    // 0x007d5c44: the save menu's title text

void __cdecl UI_CreatePartNonDragMenu();                        // 0x00642550
extern "C" void UI_CreatePartHorizontalScrollPane();                     // 0x00648fd0
extern "C" void UI_CreatePartButton();                     // 0x00639420
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
void UI_FreeLoadMenuFiles(Element*);            // 0x005dd170
bool __cdecl UI_CancelLoadMenu();   // 0x005dd6b0
bool UI_SaveEventFilter(Element*, int, int, int, Element*);// 0x006116b0
void UI_FreeSaveMenuFiles(Element*);            // 0x006116f0
bool UI_SaveOverClick(int, int, int, int, Element*);// 0x00611770
bool __cdecl UI_CancelSaveMenu();   // 0x00611c70

void UI_BuildLoadMenu(Element* pMenu) {   // 0x005dce20
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuLoad, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0x186;
    pMenu->SetProperty((Property)0xFFFF802C, kHeight, 1);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x138;
    pMenu->SetProperty((Property)0xFFFF802B, kWidth, 1);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_IsConsoleEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_FreeLoadMenuFiles, 8);
    PropertyValue kHelp;
    kHelp.m_iInteger = 0xFFFF80BD;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_uses_small_help, kHelp, 0x10);
    Element* pList = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    PropertyValue kFlow;
    kFlow.m_iInteger = 0xFFFF80CC;
    pList->SetProperty((Property)0xFFFF8059, kFlow, 0x10);
    pList->CreateLabel(g_idMenuLoad_savelabel, (const char*)g_pWorldController->GetGameSettingValue(0x57), 0, 0);
    pList->CreateWidget(g_idMenuLoad_SaveScroll, (int)UI_CreatePartHorizontalScrollPane, 0);
    Element* pFooter = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kButtonFlow;
    kButtonFlow.m_iInteger = 0xFFFF80CC;
    pFooter->SetProperty((Property)0xFFFF8059, kButtonFlow, 0x10);
    PropertyValue kAlign;
    kAlign.m_fFloat = 1.0f;
    pFooter->SetProperty((Property)0xFFFF8054, kAlign, 2);
    Element* pOk = pFooter->CreateWidget(g_idMenuLoad_Okbutton, (int)UI_CreatePartButton, 0);
    pOk->SetProperty((Property)0xFFFF8035, (int)UI_CancelLoadMenu, 0x20);
    PropertyValue kBorder;
    kBorder.m_iInteger = 5;
    pOk->SetProperty((Property)0xFFFF800B, kBorder, 1);
    pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(0x34));
}

void UI_BuildSaveMenu(Element* pMenu) {   // 0x00611350
    sprintf(g_acUnknown7D5C44, (const char*)g_pWorldController->GetGameSettingValue(0x5A));
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuSave, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0x186;
    pMenu->SetProperty((Property)0xFFFF802C, kHeight, 1);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0x138;
    pMenu->SetProperty((Property)0xFFFF802B, kWidth, 1);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_SaveEventFilter, 0x20);
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_FreeSaveMenuFiles, 8);
    pMenu->SetProperty((Property)0xFFFF803F, (int)UI_SaveOverClick, 0x20);
    PropertyValue kHelp;
    kHelp.m_iInteger = 0xFFFF80BD;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_uses_small_help, kHelp, 0x10);
    Element* pList = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pList->m_fUnknown118 = 1.0f;
    pList->m_fUnknown11C = 1.0f;
    PropertyValue kFlow;
    kFlow.m_iInteger = 0xFFFF80CC;
    pList->SetProperty((Property)0xFFFF8059, kFlow, 0x10);
    pList->CreateLabel(g_idMenuSave_savelabel, (const char*)g_pWorldController->GetGameSettingValue(0x56), 0, 0);
    pList->CreateWidget(g_idMenuSave_SaveScroll, (int)UI_CreatePartHorizontalScrollPane, 0);
    Element* pFooter = pMenu->CreateBlock((UI_ID)0xFFFF80B4, 0);
    pFooter->m_fUnknown118 = 1.0f;
    pFooter->SetAutoHeight(true);
    PropertyValue kButtonFlow;
    kButtonFlow.m_iInteger = 0xFFFF80CC;
    pFooter->SetProperty((Property)0xFFFF8059, kButtonFlow, 0x10);
    PropertyValue kAlign;
    kAlign.m_fFloat = 1.0f;
    pFooter->SetProperty((Property)0xFFFF8054, kAlign, 2);
    Element* pCancel = pFooter->CreateWidget(g_idMenuSave_Cancelbutton, (int)UI_CreatePartButton, 0);
    pCancel->SetProperty((Property)0xFFFF8035, (int)UI_CancelSaveMenu, 0x20);
    PropertyValue kBorder;
    kBorder.m_iInteger = 5;
    pCancel->SetProperty((Property)0xFFFF800B, kBorder, 1);
    pCancel->SetText((const char*)g_pWorldController->GetGameSettingValue(0x34));
}
