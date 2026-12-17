// Console menu: first call builds the text input in the scroll pane; then it takes the
// text-input focus and forwards the event.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuConsole_text_input;        // 0x007d2f64
extern UI_ID g_idMenuConsole_scroll_pane;       // 0x007d2eb4
extern UI_ID g_idPartScrollPane_pane;           // 0x007d821c
extern UI_ID g_idPartTextInput_no_limit;        // 0x007d8284

extern "C" void UI_CreatePartTextInput(void* pValue);     // 0x0064a8e0: text input event handler
void UI_ScrollSetCurrent(Element* pElement, int iValue);   // 0x00649da0
bool UI_RaiseAndSelect(Element* pElement, int iA, int iB, int iC, int iD);   // 0x00642820

bool UI_ConsoleTextInputEvent(Element* pMenu, int iA, int iB, int iC, int iD) {
    if (!pMenu->FindChild(g_idMenuConsole_text_input)) {
        Element* pScroll = pMenu->FindChild(g_idMenuConsole_scroll_pane);
        Element* pPane = pMenu->FindChild(g_idPartScrollPane_pane);
        Element* pInput = pPane->CreateWidget(g_idMenuConsole_text_input, (int)&UI_CreatePartTextInput, 0);
        PropertyValue kUsed;
        kUsed.m_iInteger = (short)0x80BD;
        pInput->SetProperty(g_idPartTextInput_no_limit, kUsed, 0x10);
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pInput->SetProperty((Property)0xFFFF8016, kOne, kOne.m_iInteger);
        UI_ScrollSetCurrent(pScroll, 0x3FFFFFFF);
        pMenu->PerformLayout(1);
    }
    g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pMenu;
    UI_RaiseAndSelect(pMenu, iA, iB, iC, iD);
    return true;
}
