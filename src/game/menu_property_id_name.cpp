// The name of the menu id an element's property holds. Function names are working
// names.
#include <string>
#include <game/ui.h>

std::string __cdecl UI_GetIDNameString(UI_ID id);   // 0x0057b120: working name

class UI_NamedElement {
public:
    const char* GetPropertyIDName(PropertyKey kProperty, int iUnknown);   // 0x0061d240: working name
};

const char* UI_NamedElement::GetPropertyIDName(PropertyKey kProperty, int iUnknown) {
    const char* pcName = UI_GetIDNameString((UI_ID)((Element*)this)->GetProperty(kProperty, 0x10, iUnknown, 0).m_iInteger).c_str();
    return pcName;   // points into the destroyed string, as shipped
}
