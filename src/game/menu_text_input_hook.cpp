// Hooking the text input click handler.
#include <game/ui.h>

void FUN_00642820(Element* pElement, int iA, int iB, int iC, int iD);   // 0x00642820

void UI_SetTextInputClickHandler(Element* pElement) {
    pElement->SetProperty((Property)0xFFFF8042, (int)&FUN_00642820, 0x20);
}
