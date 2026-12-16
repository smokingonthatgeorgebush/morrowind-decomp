// A dialog event filter: events from outside the dialog menu pass; inside it,
// they pass unless the answer block is shown without the flag set.
#include <game/ui.h>

extern UI_ID g_idMenuDialog;                    // 0x007d3442
extern UI_ID g_idMenuDialog_answer_block;       // 0x007d3430
extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern UI_ID g_idMenuSave;                      // 0x007d5c20
extern UI_ID g_idMenuInputSave;                 // 0x007d381c
extern UI_ID g_idMenuPersuasion;                // 0x007d5050
extern bool g_bUnknown7D3568;                   // 0x007d3568

bool UI_DialogEventFilter(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    if (pSource) {
        if (pSource->m_id != g_idMenuDialog) return true;
        if (!pSource->FindChild(g_idMenuDialog_answer_block) || g_bUnknown7D3568) {
            if (UI_FindMenu(g_idMenuPersuasion)) return true;
            if (pTarget == pSource) return true;
        }
    }
    return false;
}

bool UI_BarterEventFilter(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    if (pSource) {
        if (pSource->m_id != g_idMenuBarter) return true;
        if (pTarget == UI_FindMenu(g_idMenuInventory)) return true;
    }
    return false;
}

bool UI_SaveEventFilter(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    if (pSource) {
        if (pSource->m_id != g_idMenuSave) return true;
        if (pTarget == UI_FindMenu(g_idMenuInputSave)) return true;
    }
    return false;
}

// NOT MATCHING YET (0x00636210): a topic-menu event filter, same shape as the filters
// above but with two UI_FindMenu comparisons (journal, dialog) before "pTarget == pSource".
// The original pushes esi only after the early returns and the id compare (93 bytes);
// every form tried (nested ifs, early returns, one combined ||) saves esi in the prologue
// (90-99 bytes).
// NOT MATCHING YET (0x005e1910): void wrapper that calls 0x005e6020 with its five
// arguments when MenuInputController::m_iUnknown9C & 4. The original builds an ebp
// frame and reads the arguments through ebp; the plain C++ form uses esp-relative reads
// and no frame (57 vs 56 bytes).
