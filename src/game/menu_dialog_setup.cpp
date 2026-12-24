// Building the dialogue menu and installing its handlers. Function names are
// working names.
#include <game/ui.h>

extern UI_ID g_idMenuDialog;                        // 0x007d3442
extern UI_ID g_idMenuDialog_button_topics;          // 0x007d3520
extern UI_ID g_idMenuDialog_button_services;        // 0x007d34ec
extern UI_ID g_idMenuDialog_button_persuasion;      // 0x007d3528
extern UI_ID g_idMenuDialog_scroll_pane;            // 0x007d34d0
extern UI_ID g_idMenuDialog_button_bye;             // 0x007d34c2
extern UI_ID g_idPartDragMenu_on_end_resize;        // 0x007d7a2c
extern UI_ID g_idPartScrollPane_vert_scrollbar;     // 0x007d81cc
extern UI_ID g_idPartScrollPane_hide_if_unneeded;   // 0x007d81a4
extern UI_ID g_idPartScrollPane_outer_frame;        // 0x007d81c0
extern UI_ID g_idPartScrollPane_pane;               // 0x007d821c

bool UI_RestoreSavedLayout(Element* pElement, UI_ID idMenu, UI_ID idA, int iB, int iC, int iD, int iE, int iF);   // 0x00587970
void __cdecl FUN_005bdd90(Element* pMenu);          // 0x005bdd90
void UI_DialogResize();                             // 0x005bfdf0
void UI_DialogReflow();                             // 0x005bfcc0
void UI_DialogDestroy();                            // 0x005be610: working name
void UI_DialogVisibility();                         // 0x005be660: working name
void UI_DialogKey();                                // 0x00727b50: working name
void UI_DialogScroll();                             // 0x005bfb10: working name
void UI_DialogByeClick();                           // 0x005bf7c0: working name

void __cdecl UI_SetupDialogMenu(Element* pMenu) {   // 0x005bdc20
    if (!UI_RestoreSavedLayout(pMenu, g_idMenuDialog, g_idMenuDialog_button_topics, (short)g_idMenuDialog_button_services,
                      (short)g_idMenuDialog_button_persuasion, (short)g_idMenuDialog_scroll_pane,
                      (short)g_idMenuDialog_button_bye, 0xFFFF80B4)) {
        FUN_005bdd90(pMenu);
    }
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_on_end_resize, (int)UI_DialogResize, 0x20);
    pMenu->SetProperty((Property)0xFFFF8044, (int)UI_DialogReflow, 0x20);
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_DialogDestroy, 8);
    pMenu->SetProperty((Property)0xFFFF8043, (int)UI_DialogVisibility, 0x20);
    pMenu->SetProperty((Property)0xFFFF8040, (int)UI_DialogKey, 0x20);
    pMenu->SetProperty((Property)0xFFFF8036, (int)UI_DialogScroll, 0x20);
    pMenu->SetProperty((Property)0xFFFF8037, (int)UI_DialogScroll, 0x20);
    Element* pBye = pMenu->Get58(g_idMenuDialog_button_bye);
    pBye->SetProperty((Property)0xFFFF8035, (int)UI_DialogByeClick, 0x20);
    Element* pBar = pMenu->Get58(g_idPartScrollPane_vert_scrollbar);
    PropertyValue kHide;
    kHide.m_iInteger = 0xFFFF80BE;
    pBar->SetProperty((Property)(unsigned short)g_idPartScrollPane_hide_if_unneeded, kHide, 0x10);
    pMenu->Get58(g_idPartScrollPane_outer_frame);
    Element* pPane = pMenu->Get58(g_idPartScrollPane_pane);
    pPane->SetAutoWidth(false);
    PropertyValue kOff;
    kOff.m_iInteger = 0xFFFF80BD;
    pPane->SetProperty((Property)0xFFFF8061, kOff, 0x10);
}
