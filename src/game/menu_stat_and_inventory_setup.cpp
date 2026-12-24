// Wiring up the stat menu's bars and the inventory menu's handlers. Function
// names are working names.
#include <game/game.h>
#include <game/mobile.h>
#include <game/statistic.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStat_health_fillbar;           // 0x007d6d74
extern UI_ID g_idMenuStat_magic_fillbar;            // 0x007d6d44
extern UI_ID g_idMenuStat_fatigue_fillbar;          // 0x007d6bf6
extern UI_ID g_idMenuStat_message;                  // 0x007d6b82
extern UI_ID g_idPartFillbar_current;               // 0x007d7ad8
extern UI_ID g_idPartFillbar_max;                   // 0x007d7ad6
extern UI_ID g_idMenuMulti_always_show_small_help;  // 0x007d4ae4
extern UI_ID g_idMenuInventory_bucket;              // 0x007d3908
extern UI_ID g_idMenuInventory_worn_filter;         // 0x007d3a9e
extern UI_ID g_idMenuInventory_FilterOnOff;         // 0x007d3a58
extern UI_ID g_idMenuInventory_weapon_filter;       // 0x007d394c
extern UI_ID g_idMenuInventory_apparel_filter;      // 0x007d3a18
extern UI_ID g_idMenuInventory_magic_filter;        // 0x007d3978
extern UI_ID g_idMenuInventory_misc_filter;         // 0x007d3914
extern UI_ID g_idMenuInventory_character_box;       // 0x007d3b5c
extern UI_ID g_idPartScrollPane_hor_scrollbar;      // 0x007d815c
extern UI_ID g_idPartScrollBar_step_x;              // 0x007d80a4
extern UI_ID g_idPartScrollBar_jump_x;              // 0x007d7ff8
extern int g_iUnknown7D3B74;                        // 0x007d3b74

void __cdecl FUN_005f3180(Element* pMenu);          // 0x005f3180
void __cdecl UI_SaveLastMenu();                        // 0x005f4830
void __cdecl FUN_005f6b40();                        // 0x005f6b40
void __cdecl FUN_005f6830();                        // 0x005f6830
bool UI_StatMessageClick(int, int, int, int, Element*);// 0x00627390
void __cdecl FUN_005c9f90(Element* pMenu);          // 0x005c9f90
void UI_TraceInventoryMenu(Element*);           // 0x005cab10
bool __cdecl MenuInventory_OnUpdate(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cadd0
bool __cdecl UI_InventoryFilterClick(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005cc4c0
bool UI_HudResized(Element*);                   // 0x005f5c90
bool UI_ScrollStepEvent(Element* pSource, int iA, int iB, int iC);   // 0x00649bb0
bool __cdecl ReturnTrueHandler(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50
void __cdecl UI_SetButtonState4(Element* pElement);   // 0x00639e40
bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x00639e60
Element* __cdecl FUN_00649cc0(Element* pMenu);      // 0x00649cc0
Element* __cdecl WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0

#define STAT_BAR(bar, id, iNumber, stat) \
    Element* bar = pMenu->Get58(id); \
    bar->SetProperty((Property)0xFFFF8063, (int)UI_StatMessageClick, 0x20); \
    PropertyValue bar##Message; \
    bar##Message.m_iInteger = iNumber; \
    bar->SetProperty((Property)(unsigned short)g_idMenuStat_message, bar##Message, 1); \
    PropertyValue bar##Max; \
    bar##Max.m_fFloat = g_pWorldController->GetMobilePlayer()->stat.GetBase(); \
    bar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, bar##Max, 2); \
    PropertyValue bar##Current; \
    bar##Current.m_fFloat = g_pWorldController->GetMobilePlayer()->stat.GetCurrent(); \
    bar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, bar##Current, 2);

// NOT MATCHING YET (0x005f2f50): 560 bytes. The original computes each statistic
// with "lea ecx" and loads the property id before storing the value; ours use
// "mov ecx,eax; add" (566 bytes). Tried: float locals, a pointer local, inline
// accessors and setter helpers, inline helpers taking the statistic or the world
// controller as an argument, and a float setter taking the value by argument.
void UI_SetUpStatBars(Element* pMenu) {
    FUN_005f3180(pMenu);
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_SaveLastMenu, 8);
    pMenu->SetProperty((Property)0xFFFF8040, (int)FUN_005f6b40, 0x20);
    pMenu->SetProperty((Property)0xFFFF8041, (int)FUN_005f6830, 0x20);
    STAT_BAR(pHealth, g_idMenuStat_health_fillbar, 0, m_kHealth)
    STAT_BAR(pMagicka, g_idMenuStat_magic_fillbar, 1, m_kMagicka)
    STAT_BAR(pFatigue, g_idMenuStat_fatigue_fillbar, 2, m_kFatigue)
}

#define FILTER_BUTTON(button, id) \
    Element* button = pMenu->Get58(id); \
    button->SetProperty((Property)0xFFFF8035, (int)UI_InventoryFilterClick, 0x20); \
    UI_WidgetButton_UpdateStateColor(button, 0xFFFF8032, 0, 0, button);

void UI_SetUpInventoryMenu(Element* pMenu) {   // 0x005c9ca0
    FUN_005c9f90(pMenu);
    g_iUnknown7D3B74 = 0;
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_TraceInventoryMenu, 8);
    pMenu->SetProperty((Property)0xFFFF8044, (int)MenuInventory_OnUpdate, 0x20);
    pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8038, (int)UI_HudResized, 0x20);
    pMenu->SetProperty((Property)0xFFFF80AE, (int)ReturnTrueHandler, 0x20);
    PropertyValue kHelp;
    kHelp.m_iInteger = 0xFFFF80BD;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_always_show_small_help, kHelp, 0x10);
    Element* pBucket = pMenu->CreateBlock(g_idMenuInventory_bucket, 0);
    pBucket->SetFlag57F2(0);
    Element* pWorn = pMenu->Get58(g_idMenuInventory_worn_filter);
    PropertyValue kOn;
    kOn.m_iInteger = 1;
    pWorn->SetProperty((Property)(unsigned short)g_idMenuInventory_FilterOnOff, kOn, 1);
    UI_SetButtonState4(pWorn);
    pWorn->SetProperty((Property)0xFFFF8035, (int)UI_InventoryFilterClick, 0x20);
    UI_WidgetButton_UpdateStateColor(pWorn, 0xFFFF8032, 0, 0, pWorn);
    FILTER_BUTTON(pWeapons, g_idMenuInventory_weapon_filter)
    FILTER_BUTTON(pApparel, g_idMenuInventory_apparel_filter)
    FILTER_BUTTON(pMagic, g_idMenuInventory_magic_filter)
    FILTER_BUTTON(pMisc, g_idMenuInventory_misc_filter)
    Element* pCharacter = pMenu->Get58(g_idMenuInventory_character_box);
    PropertyValue kX;
    kX.m_fFloat = 0.5f;
    pCharacter->SetProperty((Property)0xFFFF8054, kX, 2);
    PropertyValue kY;
    kY.m_fFloat = 0.5f;
    pCharacter->SetProperty((Property)0xFFFF8055, kY, 2);
    Element* pPane = FUN_00649cc0(pMenu);
    PropertyValue kMinHeight;
    kMinHeight.m_iInteger = 0x2C;
    pPane->SetProperty((Property)0xFFFF802E, kMinHeight, 1);
    PropertyValue kMinWidth;
    kMinWidth.m_iInteger = 0x2C;
    pPane->SetProperty((Property)0xFFFF802D, kMinWidth, 1);
    Element* pContent = WidgetScrollPane_GetContentPane(pPane);
    pContent->m_fUnknown118 = -1.0f;
    pContent->SetAutoWidth(true);
    pContent->SetAutoHeight(true);
    Element* pScroll = pMenu->Get58(g_idPartScrollPane_hor_scrollbar);
    PropertyValue kStep;
    kStep.m_iInteger = 0x2C;
    pScroll->SetProperty((Property)(unsigned short)g_idPartScrollBar_step_x, kStep, 1);
    PropertyValue kJump;
    kJump.m_iInteger = 0x3FFFFFFF;
    pScroll->SetProperty((Property)(unsigned short)g_idPartScrollBar_jump_x, kJump, 1);
}
