// Part drag menu: the resize start and end handlers.
#include <game/ui.h>

extern UI_ID g_idPartDragMenu_curr_x;           // 0x007d78f8
extern UI_ID g_idPartDragMenu_curr_y;           // 0x007d79c0
extern UI_ID g_idPartDragMenu_on_start_resize;  // 0x007d79ac
extern UI_ID g_idPartDragMenu_on_end_resize;    // 0x007d7a2c
extern UI_ID g_idPartDragMenu_has_changed;      // 0x007d78fa
extern UI_ID g_idPartDragMenu_on_start_drag;    // 0x007d79d2
extern bool g_b7D207D;                          // 0x007d207d

typedef bool (*UIEventFn)(Element*, UI_ID, int, int, Element*);

void UI_SetResizeCursor(Element* pElement);   // 0x0063d460
void UpdateScrollPaneScrollBars(Element* pElement);   // 0x00649e40

bool UI_DragMenuStartResize(Element* pElement, int iB, int iX, int iY, int iE) {
    Element* pMenu = pElement->GetTopLevelParent();
    pMenu->SetProperty(g_idPartDragMenu_curr_x, iX, 1);
    pMenu->SetProperty(g_idPartDragMenu_curr_y, iY, 1);
    UI_SetResizeCursor((Element*)iE);
    g_b7D207D = true;
    UIEventFn pfn = (UIEventFn)pMenu->GetProperty((unsigned short)g_idPartDragMenu_on_start_resize, 0x20, 0, 0).m_pPointer;
    if (pfn) pfn(pMenu, g_idPartDragMenu_on_start_resize, 0, 0, pMenu);
    return true;
}

bool UI_DragMenuEndResize(Element* pElement) {
    Element* pMenu = pElement->GetTopLevelParent();
    PropertyValue kZero;
    kZero.m_iInteger = 0;
    pMenu->SetProperty(g_idPartDragMenu_curr_x, kZero, 1);
    PropertyValue kZero2;
    kZero2.m_iInteger = 0;
    pMenu->SetProperty(g_idPartDragMenu_curr_y, kZero2, 1);
    UI_SetResizeCursor(0);
    g_b7D207D = false;
    UIEventFn pfn = (UIEventFn)pMenu->GetProperty((unsigned short)g_idPartDragMenu_on_end_resize, 0x20, 0, 0).m_pPointer;
    if (pfn) pfn(pMenu, g_idPartDragMenu_on_end_resize, 0, 0, pMenu);
    UpdateScrollPaneScrollBars(pMenu);
    return true;
}

bool UI_DragMenuStartDrag(Element* pElement, int iB, int iX, int iY, int iE) {
    Element* pMenu = pElement->GetTopLevelParent();
    pMenu->SetProperty(g_idPartDragMenu_curr_x, iX, 1);
    pMenu->SetProperty(g_idPartDragMenu_curr_y, iY, 1);
    PropertyValue kZero;
    kZero.m_iInteger = 0;
    pMenu->SetProperty(g_idPartDragMenu_has_changed, kZero, 1);
    UIEventFn pfn = (UIEventFn)pMenu->GetProperty((unsigned short)g_idPartDragMenu_on_start_drag, 0x20, 0, 0).m_pPointer;
    if (pfn) pfn(pMenu, g_idPartDragMenu_on_start_drag, 0, 0, pMenu);
    g_b7D207D = true;
    return true;
}
