// Opening the map note editor on a new or existing note. Function names are
// working names.
#include <string>
#include <game/cell.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuNote;                          // 0x007d4800
extern UI_ID g_idMenuNote_x;                        // 0x007d47f4
extern UI_ID g_idMenuNote_y;                        // 0x007d47b0
extern UI_ID g_idMenuNote_text;                     // 0x007d4878
extern UI_ID g_idMenuNote_cell;                     // 0x007d47da
extern UI_ID g_idMenuNote_delete_button;            // 0x007d4814: working name

void __cdecl UI_BuildMapNoteEditMenu(Element*);   // 0x005f06d0
void __cdecl UI_ParagraphInputSetText(Element* pElement, std::string kText);   // 0x00643780

void __cdecl UI_OpenMapNoteMenu(Cell* pCell, int iX, int iY, MapNote* pNote) {   // 0x005f0950
    Element* pMenu = UI_FindMenu(g_idMenuNote);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuNote);
        UI_BuildMapNoteEditMenu(pMenu);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuNote_cell, (int)pCell, 8);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuNote_x, iX, 1);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuNote_y, iY, 1);
    Element* pText = pMenu->Get58(g_idMenuNote_text);
    if (pNote) {
        UI_ParagraphInputSetText(pText, std::string(pNote->m_pcText));
    } else {
        Element* pDelete = pMenu->Get58(g_idMenuNote_delete_button);
        PropertyValue kOn;
        kOn.m_iInteger = UI_PROPERTY_FALSE;
        pDelete->SetProperty(UI_PROPERTY_Y_VISIBLE, kOn, 0x10);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
