// Walks a menu tree and replaces two known event handlers with a third.
#include <game/ui.h>

bool UI_JournalLinkClick(Element*, int, int, int, Element*);// 0x005d70c0
bool UI_HyperTextActorEvent(Element* pFirst, int iB, int iC, int iD, Element* pSecond);   // 0x006361b0
bool UI_HyperTextPick(Element* pElement, int iB, int iC, int iD);   // 0x006416a0

void UI_ReplaceTreeHandlers(Element* pParent) {
    if (!pParent) return;
    Element** pp = pParent->m_vChildren.begin();
    if (pp == pParent->m_vChildren.end()) return;
    do {
        void* pHandler = (*pp)->GetProperty((Property)0xFFFF8035, 0x20, (int)*pp, 0).m_pPointer;
        UI_ReplaceTreeHandlers(*pp);
        if (pHandler == (void*)&UI_HyperTextActorEvent || pHandler == (void*)&UI_HyperTextPick) {
            (*pp)->SetProperty((Property)0xFFFF8035, (int)&UI_JournalLinkClick, 0x20);
        }
        ++pp;
    } while (pp != pParent->m_vChildren.end());
}
