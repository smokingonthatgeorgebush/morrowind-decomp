// Options menu: give a text field the input focus.
#include <game/ui.h>
#include <game/world_controller.h>

bool UI_RaiseAndSelect(Element* pElement, int iA, int iB, int iC, int iD);   // 0x00642820
extern UI_ID g_idMenuInput_text_input;          // 0x007d3724
extern UI_ID g_idMenuOptions;                   // 0x007d4f10
extern UI_ID g_idMenuOptions_savegame;          // 0x007d4e9c
extern UI_ID g_idMenuOptions_file;              // 0x007d4f54

bool UI_OptionsSaveNameFocus(int iA, int iB, int iC, int iD, Element* pElement) {
    Element* pMenu = UI_FindMenu(g_idMenuOptions);
    if (pMenu) {
        PropertyKey kSave = *(PropertyKey*)&g_idMenuOptions_savegame;
        Element* pSave = (Element*)pMenu->GetProperty(kSave, 8, 0, 0).m_pPointer;
        PropertyKey kFile = *(PropertyKey*)&g_idMenuOptions_file;
        if (!pSave->GetProperty(kFile, 8, 0, 0).m_pPointer) {
            g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pElement;
            return true;
        }
    }
    return false;
}

bool UI_TextInputFocusClick(Element* pElement, int iA, int iB, int iC, int iD) {
    Element* pTop = pElement->GetTopLevelParent();
    Element* pInput = pTop->FindChild(g_idMenuInput_text_input);
    UI_RaiseAndSelect(pElement, iA, iB, iC, iD);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pInput;
    return false;
}
