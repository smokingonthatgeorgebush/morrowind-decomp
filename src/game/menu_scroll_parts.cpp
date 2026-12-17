// Scroll pane lookups: the pane part (vertical, then horizontal, then the plain one) and
// one of its children.
#include <game/ui.h>

extern UI_ID g_idUnknown7D8134;                 // 0x007d8134
extern UI_ID g_idUnknown7D8214;                 // 0x007d8214
extern UI_ID g_idUnknown7D8228;                 // 0x007d8228
extern UI_ID g_idUnknown7D81CC;                 // 0x007d81cc
extern UI_ID g_idPartScrollPane_hor_layout;                 // 0x007d8208

Element* UI_ScrollGetVertScrollbar(Element* pElement) {
    Element* pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8134);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8214);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8228);
    return pPart->FindChild(g_idUnknown7D81CC);
}

Element* UI_ScrollGetHorLayout(Element* pElement) {
    Element* pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8134);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8214);
    if (!pPart) pPart = pElement->FindPartRootOrComponent(g_idUnknown7D8228);
    return pPart->FindChild(g_idPartScrollPane_hor_layout);
}
