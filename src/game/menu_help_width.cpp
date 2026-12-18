// Sizing the help menu to a given width, or to the map menu's frame while in
// menu mode. Function names are working names.
#include <stdlib.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMulti;                         // 0x007d4ab0
extern UI_ID g_idMenuMulti_help_box;                // 0x007d4a60
extern UI_ID g_idPartHelpMenu_main;                 // 0x007d7b60

static inline int UI_WidthOf(Element* p) {
    if (p->m_pParent && p->m_iWidth == -0x7F33) return p->m_pParent->GetInheritedWidth();
    return abs(p->m_iWidth);
}
static inline int UI_InnerWidth(Element* p, int iWidth) {
    int iLeft = p->m_iPaddingLeft;
    if (iLeft <= 0) iLeft = p->m_iPaddingAllSides;
    int iRight = p->m_iPaddingRight;
    if (iRight <= 0) iRight = p->m_iPaddingAllSides;
    return iWidth - iRight - iLeft;
}
static inline void UI_SetMaximumWidth(Element* p, int iWidth) {
    if (p->m_iUnknown104 != iWidth) {
        p->m_bFlagSizeChanged = true;
        p->m_iUnknown104 = iWidth;
    }
}

static inline void UI_SetPropertyOf(Element* p, int iProperty, int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    p->SetProperty((Property)iProperty, kValue, 0x10);
}

// NOT MATCHING YET (0x0063fcb0): the padding getters come out 2 bytes long (ternary)
// or 6 short (if form); the original mixes the two register patterns.
void __cdecl UI_SizeHelpMenu(int iWidth) {   // 0x0063fcb0
    Element* pHelp = UI_FindHelpLayerMenu((UI_ID)0xFFFF8105);
    if (!pHelp) {
        return;
    }
    Element* pMain = pHelp->FindChild(g_idPartHelpMenu_main);
    UI_SetMaximumWidth(pHelp, iWidth);
    UI_SetMaximumWidth(pMain, UI_InnerWidth(pMain, iWidth));
    if (g_pWorldController->m_bFlagMenuMode) {
        Element* pHud = UI_FindMenu(g_idMenuMulti);
        if (pHud) {
            Element* pFrame = pHud->FindChild(g_idMenuMulti_help_box);
            if (pFrame) {
                UI_SetPropertyOf(pHelp, 0xFFFF8083, 0xFFFF80BD);
                UI_SetMaximumWidth(pHelp, UI_WidthOf(pFrame));
                pHelp->SetWidth(UI_WidthOf(pFrame));
                pHelp->SetAutoWidth(false);
                UI_SetMaximumWidth(pMain, UI_InnerWidth(pHelp, UI_WidthOf(pFrame)));
                pMain->SetWidth(UI_InnerWidth(pHelp, UI_WidthOf(pFrame)));
                pMain->SetAutoWidth(false);
                UI_SetPropertyOf(pMain, 0xFFFF8061, 0xFFFF80BD);
            }
        }
    }
}
