// UI scroll pane helpers.
#include <game/ui_id.h>

extern UI_ID g_idPartScrollPane_pane;

class Element {
public:
    Element* FUN_00582de0(UI_ID id);   // find a child by id
};

Element* WidgetScrollPane_GetContentPane(Element* pScrollPane) {
    return pScrollPane->FUN_00582de0(g_idPartScrollPane_pane);
}
