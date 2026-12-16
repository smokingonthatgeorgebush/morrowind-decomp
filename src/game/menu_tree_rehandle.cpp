// Walks a menu tree and replaces two known event handlers with a third.
#include <game/ui.h>

void FUN_005d70c0();                            // 0x005d70c0
void FUN_006361b0();                            // 0x006361b0
void FUN_006416a0();                            // 0x006416a0

void UI_ReplaceTreeHandlers(Element* pParent) {
    if (!pParent) return;
    Element** pp = pParent->m_vChildren.begin();
    if (pp == pParent->m_vChildren.end()) return;
    do {
        void* pHandler = (*pp)->GetProperty((Property)0xFFFF8035, 0x20, (int)*pp, 0).m_pPointer;
        UI_ReplaceTreeHandlers(*pp);
        if (pHandler == (void*)&FUN_006361b0 || pHandler == (void*)&FUN_006416a0) {
            (*pp)->SetProperty((Property)0xFFFF8035, (int)&FUN_005d70c0, 0x20);
        }
        ++pp;
    } while (pp != pParent->m_vChildren.end());
}
