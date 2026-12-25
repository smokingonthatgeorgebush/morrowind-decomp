// Event handler: forwards the event to the stat menu path when the stat review menu is
// open, otherwise opens the class choice.
#include <game/ui.h>

void UI_CloseStatReview();                       // 0x0062cda0
void UI_FinishRaceSex(Element* pElement, int iEvent, int iA, int iB, int iC);   // 0x0060b750

bool UI_StatReviewEvent(Element* pElement, int iEvent, int iA, int iB, int iC) {
    if (pElement) {
        UI_FinishRaceSex(pElement, iEvent, iA, iB, iC);
        if (UI_FindMenu(g_idMenuStatReview)) {
            UI_CloseStatReview();
            UI_WrappedPickerEvent((int)pElement, iEvent, iA, iB, iC);
        } else {
            UI_ShowClassChoiceMenu();
        }
    }
    return true;
}
