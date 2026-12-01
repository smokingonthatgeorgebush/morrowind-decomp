// UI scroll pane helpers.
#include <game/ui.h>

extern UI_ID g_idPartScrollPane_pane;

Element* WidgetScrollPane_GetContentPane(Element* pScrollPane) {
    return pScrollPane->FindChild(g_idPartScrollPane_pane);
}
