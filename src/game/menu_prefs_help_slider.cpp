// Preferences menu: the help-delay slider.
// NOT MATCHING YET (0x00595f30): 115 vs 119 bytes. The original keeps the slider value
// in a stack int (push ecx frame) and doubles the scaled float with "fadd st,st"; folding
// *0.01f*2 gives one fmul, and "f + f" forms drop the int copy. Tried int/long locals, a
// separate float local, and the word-key form. The inline-conversion idiom
// gives the fadd but still no `push ecx` slot (117 bytes).
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuPrefs_HelpSlider;          // 0x007d517c
extern UI_ID g_idPartScrollBar_current;         // 0x007d8078

bool UI_PrefsHelpSlider(Element* pElement) {
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pSlider = pMenu->FindChild(g_idMenuPrefs_HelpSlider);
    PropertyKey kKey;
    kKey.m_id = g_idPartScrollBar_current;
    long lValue = pSlider->GetProperty(kKey, 1, 0, 0).m_iInteger;
    g_pWorldController->m_pMenuController->m_fHelpDelay = (float)lValue * 0.01f * 2;
    g_pWorldController->m_fHelpDelay = g_pWorldController->m_pMenuController->m_fHelpDelay;
    return true;
}
