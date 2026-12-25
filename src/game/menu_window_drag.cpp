// Dragging a window by its frame. Function names are working names.
#include <game/ui.h>

extern UI_ID g_idPartDragMenu_curr_x;               // 0x007d78f8
extern UI_ID g_idPartDragMenu_has_changed;          // 0x007d78fa
extern UI_ID g_idPartDragMenu_curr_y;               // 0x007d79c0
extern bool g_bUnknown7B2CB5;                       // 0x007b2cb5

// NOT MATCHING YET (0x0063d300): 4 bytes short; ours keeps the constant 1 in ebx where
// the original keeps a copy of the old x. Tried key locals and operand orders.
bool __cdecl UI_DragWindow(Element* pSource, int iEvent, int iX, int iY) {   // 0x0063d300
    Element* pMenu = pSource->GetTopLevelParent();
    pMenu->TimingUpdate();
    bool bWas = g_bUnknown7B2CB5;
    g_bUnknown7B2CB5 = true;
    int iOldX = pMenu->m_iPositionX;
    int iOldY = pMenu->m_iPositionY;
    int iNewX = iX - pMenu->GetProperty(*(PropertyKey*)&g_idPartDragMenu_curr_x, 1, 0, 0).m_iInteger + pMenu->m_iPositionX;
    pMenu->MovePositionX(iNewX);
    int iNewY = iY - pMenu->GetProperty(*(PropertyKey*)&g_idPartDragMenu_curr_y, 1, 0, 0).m_iInteger + pMenu->m_iPositionY;
    pMenu->MovePositionY(iNewY);
    if (iOldX != pMenu->m_iPositionX || iOldY != pMenu->m_iPositionY) pMenu->RequestRelayout();
    PropertyValue kChanged;
    kChanged.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_has_changed, kChanged, 0x10);
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_curr_x, iX, 1);
    g_bUnknown7B2CB5 = bWas;
    pMenu->SetProperty((Property)(unsigned short)g_idPartDragMenu_curr_y, iY, 1);
    pMenu->m_bUnknown083 = true;
    pMenu->PerformLayout(1);
    pMenu->m_bUnknown083 = false;
    return true;
}
