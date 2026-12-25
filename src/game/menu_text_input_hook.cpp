// Hooking the text input click handler.
#include <game/ui.h>

bool UI_RaiseAndSelect(Element* pElement, int iA, int iB, int iC, int iD);   // 0x00642820

void UI_SetTextInputClickHandler(Element* pElement) {
    pElement->SetProperty(UI_PROPERTY_FOCUS, (int)&UI_RaiseAndSelect, 0x20);
}
