// Element sibling order and the handler-pointer properties.
#include <game/ui.h>

// NOT MATCHING YET (0x00583420): swaps this with the previous sibling wherever it
// appears (the loop does not stop). The original keeps the parent in edx and
// the loop index in esi; ours differs by one byte (62 against 63). Tried
// size(), end() - begin(), a slot pointer, for and while forms.
void Element::MoveTowardsFront(int iUnused) {
    Element* pParent = m_pParent;
    if (!pParent) return;
    unsigned int i = 1;
    for (;;) {
        Element** ppChildren = pParent->m_vChildren.begin();
        if (!ppChildren) return;
        if (i >= (unsigned int)(pParent->m_vChildren.end() - ppChildren)) return;
        Element* pCurrent = ppChildren[i];
        Element** ppSlot = &ppChildren[i];
        if (pCurrent == this) {
            Element* pPrevious = ppSlot[-1];
            ppSlot[-1] = this;
            pParent->m_vChildren.begin()[i] = pPrevious;
        }
        i++;
    }
}

typedef void (__cdecl *ElementHandler)(Element* pElement, UI_ID idEvent, int iA, int iB);

void Element::CallHandler5D(UI_ID idEvent, int iA, int iB) {
    if (idEvent > (UI_ID)0x8108) {
        ElementHandler pHandler = (ElementHandler)GetProperty((Property)0xFFFF805D, 0x40, 0, 0).m_pPointer;
        if (pHandler) pHandler(this, idEvent, iA, iB);
    }
}
