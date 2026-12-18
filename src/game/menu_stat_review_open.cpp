// Opening the swim fill bar menu when it is not already open. Function names are
// working names.
#include <string>
#include <game/ui.h>

extern UI_ID g_idMenuSwimFillBar;                     // 0x007d71d0

std::string __cdecl UI_GetIDNameString(UI_ID id);   // 0x0057b120: working name
Element* __cdecl CreateTooltipMenu(UI_ID id);       // 0x00595a40
void UI_BuildSwimFillBarMenu(Element* pMenu);       // 0x0062fdb0

// NOT MATCHING YET (0x0062ffe0): the original loads the menu after zeroing the
// destroyed string's fields, ours before; scoping and inline helpers did not move it.
void UI_ShowSwimFillBar() {   // 0x0062ffe0
    Element* pMenu = UI_FindHelpLayerMenu(g_idMenuSwimFillBar);
    if (!pMenu) {
        {
            std::string sName = UI_GetIDNameString(g_idMenuSwimFillBar);
            pMenu = CreateTooltipMenu(g_idMenuSwimFillBar);
            UI_BuildSwimFillBarMenu(pMenu);
        }
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
