// Putting an ingredient into the alchemy menu's first empty slot. Function
// names are working names.
#include <game/ui.h>

extern UI_ID g_idMenuAlchemy;                       // 0x007d225c
extern UI_ID g_idMenuAlchemy_ingredient_one;        // 0x007d22f0: working names
extern UI_ID g_idMenuAlchemy_ingredient_two;        // 0x007d22f2
extern UI_ID g_idMenuAlchemy_ingredient_three;      // 0x007d22c0
extern UI_ID g_idMenuAlchemy_ingredient_four;       // 0x007d2292
extern UI_ID g_idMenuAlchemy_slot_one;              // 0x007d2234
extern UI_ID g_idMenuAlchemy_slot_two;              // 0x007d2290
extern UI_ID g_idMenuAlchemy_slot_three;            // 0x007d2316
extern UI_ID g_idMenuAlchemy_slot_four;             // 0x007d225e

static inline void* GetStored(Element* pElement, UI_ID id) {
    PropertyKey kKey;
    kKey.m_id = id;
    return pElement->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

static inline void Peek(Element* pElement, unsigned short id) {
    pElement->GetProperty((int)id, 8, 0, 0);
}

// NOT MATCHING YET (0x0059df40): the closing re-reads of the ids load a dword and mask
// it; the original zero-extends a word. Tried casts, unsigned externs and inline helpers.
// Retried with named PropertyKey locals: still differs.
void __cdecl UI_AlchemyAddIngredient(int iA, void* pTile) {   // 0x0059df40
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    if (pMenu) {
        PropertyKey kOne = *(PropertyKey*)&g_idMenuAlchemy_ingredient_one;
        void* pOne = pMenu->GetProperty(kOne, 8, 0, 0).m_pPointer;
        void* pTwo = GetStored(pMenu, g_idMenuAlchemy_ingredient_two);
        PropertyKey kThree = *(PropertyKey*)&g_idMenuAlchemy_ingredient_three;
        void* pThree = pMenu->GetProperty(kThree, 8, 0, 0).m_pPointer;
        void* pFour = GetStored(pMenu, g_idMenuAlchemy_ingredient_four);
        if (!pOne) pMenu->SetProperty((Property)(unsigned short)g_idMenuAlchemy_slot_one, (int)pTile, 8);
        else if (!pTwo) pMenu->SetProperty((Property)(unsigned short)g_idMenuAlchemy_slot_two, (int)pTile, 8);
        else if (!pThree) pMenu->SetProperty((Property)(unsigned short)g_idMenuAlchemy_slot_three, (int)pTile, 8);
        else if (!pFour) pMenu->SetProperty((Property)(unsigned short)g_idMenuAlchemy_slot_four, (int)pTile, 8);
        Peek(pMenu, g_idMenuAlchemy_ingredient_one);
        Peek(pMenu, g_idMenuAlchemy_ingredient_two);
        Peek(pMenu, g_idMenuAlchemy_ingredient_three);
        Peek(pMenu, g_idMenuAlchemy_ingredient_four);
    }
}
