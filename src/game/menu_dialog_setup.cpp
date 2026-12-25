// Building the dialogue menu and installing its handlers. Function names are
// working names.
#include <game/ui.h>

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

void __cdecl UI_BuildDialogMenu(Element* pMenu);          // 0x005bdd90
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
                      (short)g_idMenuDialog_button_bye, UI_PROPERTY_NULL)) {
        UI_BuildDialogMenu(pMenu);
    }
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_on_end_resize, (int)UI_DialogResize, 0x20);
    pMenu->SetProperty(UI_PROPERTY_UPDATE, (int)UI_DialogReflow, 0x20);
    pMenu->SetProperty(UI_PROPERTY_DESTROY, (int)UI_DialogDestroy, 8);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_DialogVisibility, 0x20);
    pMenu->SetProperty(UI_PROPERTY_LEAVE_MENU_MODE, (int)UI_DialogKey, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_DialogScroll, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_DialogScroll, 0x20);
    Element* pBye = pMenu->Get58(g_idMenuDialog_button_bye);
    pBye->SetProperty(UI_PROPERTY_CLICK, (int)UI_DialogByeClick, 0x20);
    Element* pBar = pMenu->Get58(g_idPartScrollPane_vert_scrollbar);
    PropertyValue kHide;
    kHide.m_iInteger = UI_PROPERTY_FALSE;
    pBar->SetProperty((Property)(unsigned short)g_idPartScrollPane_hide_if_unneeded, kHide, 0x10);
    pMenu->Get58(g_idPartScrollPane_outer_frame);
    Element* pPane = pMenu->Get58(g_idPartScrollPane_pane);
    pPane->SetAutoWidth(false);
    PropertyValue kOff;
    kOff.m_iInteger = UI_PROPERTY_TRUE;
    pPane->SetProperty(UI_PROPERTY_WRAP_TEXT, kOff, 0x10);
}
