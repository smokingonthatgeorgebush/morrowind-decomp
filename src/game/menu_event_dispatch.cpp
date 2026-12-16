// Event handler: forwards the event to the stat menu path when the stat review menu is
// open, otherwise opens the class choice.
#include <game/ui.h>

extern UI_ID g_idMenuStatReview;                // 0x007d6f1e

void UI_CloseStatReview();                       // 0x0062cda0
void FUN_0060b750(Element* pElement, int iEvent, int iA, int iB, int iC);   // 0x0060b750

bool UI_StatReviewEvent(Element* pElement, int iEvent, int iA, int iB, int iC) {
    if (pElement) {
        FUN_0060b750(pElement, iEvent, iA, iB, iC);
        if (UI_FindMenu(g_idMenuStatReview)) {
            UI_CloseStatReview();
            UI_WrappedPickerEvent((int)pElement, iEvent, iA, iB, iC);
        } else {
            UI_ShowClassChoiceMenu();
        }
    }
    return true;
}
