// Small checks used as menu callbacks.
#include <game/ui.h>

extern UI_ID g_idMenuConsole;               // 0x007d2ecc

void UI_SaveMenuPositionIfAny(Element* pMenu) {
    if (pMenu) UI_SaveMenuPosition(pMenu, UI_PROPERTY_NULL);
}

