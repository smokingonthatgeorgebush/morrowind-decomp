// UI element id registration.
#include <string>
#include <game/ui_id.h>

UI_ID UI_LookUpID(std::string kName, int iUnknown);   // look up or add a name

UI_ID UI_RegisterID(const char* pcName) {
    // A loop in the original: VC6 tests the literal's address against NULL.
    while (!pcName) pcName = " ";
    return UI_LookUpID(pcName, 0);
}
