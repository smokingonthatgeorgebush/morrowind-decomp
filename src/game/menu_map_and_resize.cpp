// Saving a map note and keeping a resized menu in place. Function names are
// working names.
#include <stdio.h>
#include <string>
#include <game/cell.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuNote;                          // 0x007d4800
extern UI_ID g_idMenuNote_x;                        // 0x007d47f4
extern UI_ID g_idMenuNote_y;                        // 0x007d47b0
extern UI_ID g_idMenuNote_text;                     // 0x007d4878
extern UI_ID g_idMenuNote_cell;                     // 0x007d47da
extern UI_ID g_idMenuMulti;                         // 0x007d4ab0
extern UI_ID g_idMenuMulti_main;                    // 0x007d4b02

std::string __cdecl UI_GetInputText(Element* pElement);   // 0x006435b0: working name
void UI_UpdateMapNotes();                           // 0x005e99c0: working name

bool UI_SaveMapNote() {   // 0x005f0ab0
    Element* pMenu = UI_FindMenu(g_idMenuNote);
    char* pcText = g_kThreadSafeStringBuffer.Get();
    float afPosition[2];
    PropertyKey kX = *(PropertyKey*)&g_idMenuNote_x;
    afPosition[0] = (float)pMenu->GetProperty(kX, 1, 0, 0).m_iInteger;
    PropertyKey kY = *(PropertyKey*)&g_idMenuNote_y;
    afPosition[1] = (float)pMenu->GetProperty(kY, 1, 0, 0).m_iInteger;
    sprintf(pcText, "%s", UI_GetInputText(pMenu->Get58(g_idMenuNote_text)).c_str());
    PropertyKey kCell;
    kCell.m_id = g_idMenuNote_cell;
    Cell* pCell = (Cell*)pMenu->GetProperty(kCell, 8, 0, 0).m_pPointer;
    if (pcText[0]) pCell->AddMapNote(afPosition, 1, pcText);
    else pCell->RemoveMapNote(afPosition);
    Element* pNote = UI_FindMenu(g_idMenuNote);
    if (pNote) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
        delete pNote;
    }
    UI_UpdateMapNotes();
    return true;
}

// NOT MATCHING YET (0x0063db70): 4 bytes short; the original keeps the pending flag and
// the property temporaries in other slots. Tried PropertyValue locals.
bool __cdecl UI_KeepMenuPosition(Element* pElement) {   // 0x0063db70
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pHud = UI_FindMenu(g_idMenuMulti);
    if (pHud) {
        pHud->Get58(g_idMenuMulti_main);
        bool bPending = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        PropertyValue kNone;
        kNone.m_iInteger = 0xFFFF80BE;
        pMenu->SetProperty((Property)0xFFFF8074, kNone, 0x10);
        int iWidth = pMenu->GetProperty((int)0xFFFF807A, 1, 0, 0).m_iInteger;
        int iHeight = pMenu->GetProperty((int)0xFFFF807B, 1, 0, 0).m_iInteger;
        int iX = pMenu->GetProperty((int)0xFFFF8078, 1, 0, 0).m_iInteger;
        int iY = pMenu->GetProperty((int)0xFFFF8079, 1, 0, 0).m_iInteger;
        pMenu->SetWidth(iWidth);
        pMenu->SetHeight(iHeight);
        pMenu->SetPosition(iX, iY);
        pMenu->SetVisible(true);
        if (!bPending) pMenu->PerformLayout(1);
    }
    return true;
}
