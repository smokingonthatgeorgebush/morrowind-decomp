// Opening the topic menu for an actor. Function names are working names.
#include <game/ui.h>

extern UI_ID g_idMenuTopic;                         // 0x007d75c4
extern UI_ID g_idMenuTopic_scroll_pane;             // 0x007d75d0
extern UI_ID g_idMenuTopic_button_close;            // 0x007d75b0
extern UI_ID g_idPartDragMenu_on_end_drag;          // 0x007d7946
extern UI_ID g_idPartDragMenu_on_end_resize;        // 0x007d7a2c
extern UI_ID g_idPartHyperText_actor;               // 0x007d7c78

bool FUN_00587970(Element* pElement, UI_ID idA, UI_ID idB, int iC, int iD);   // 0x00587970
void __cdecl FUN_00635d00(Element* pMenu);          // 0x00635d00
void __cdecl LoadMenuPosition(Element* pMenu, int iArg);   // 0x005972c0
void __cdecl FUN_00636270();                        // 0x00636270
void __cdecl UI_ScrollSetCurrent(Element* pElement, int iValue);   // 0x00649da0
void UI_TopicScroll();                              // 0x00649bb0: working name
void UI_TopicGeometry();                            // 0x0063d760
void UI_TopicHidden();                              // 0x00636660: working name
void UI_TopicClose();                               // 0x00636160: working name
void UI_TopicReflow();                              // 0x00636540

// NOT MATCHING YET (0x00635fa0): 1 byte short; the original cleans up the stack
// separately after creating the menu and after the content check, ours merges the two.
void __cdecl UI_OpenTopicMenu(int iActor) {   // 0x00635fa0
    if (iActor) {
        Element* pMenu = UI_FindMenu(g_idMenuTopic);
        if (!pMenu) {
            pMenu = UI_CreateMenu(g_idMenuTopic);
            if (!FUN_00587970(pMenu, g_idMenuTopic, g_idMenuTopic_scroll_pane, (short)g_idMenuTopic_button_close, 0xFFFF80B4)) {
                FUN_00635d00(pMenu);
            }
            pMenu->SetProperty((Property)0xFFFF8036, (int)UI_TopicScroll, 0x20);
            pMenu->SetProperty((Property)0xFFFF8037, (int)UI_TopicScroll, 0x20);
            pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_on_end_drag, (int)UI_TopicGeometry, 0x20);
            pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_on_end_resize, (int)UI_TopicGeometry, 0x20);
            pMenu->SetProperty((Property)0xFFFF8076, (int)UI_TopicHidden, 0x20);
            Element* pClose = pMenu->Get58(g_idMenuTopic_button_close);
            pClose->SetProperty((Property)0xFFFF8035, (int)UI_TopicClose, 0x20);
            pClose->m_iBorderBottom = 0;
            pMenu->SetProperty((Property)0xFFFF8044, (int)UI_TopicReflow, 0x20);
        }
        pMenu->TimingUpdate();
        LoadMenuPosition(pMenu, 0);
        pMenu->SetProperty((Property)(unsigned short)g_idPartHyperText_actor, iActor, 8);
        FUN_00636270();
        UI_ScrollSetCurrent(pMenu->Get58(g_idMenuTopic_scroll_pane), 0);
        pMenu->PerformLayout(1);
    }
}
