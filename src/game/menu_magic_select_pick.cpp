// Magic select menu: choosing a spell for a quick slot.
#include <game/ui.h>

extern UI_ID g_idMenuMagicSelect_spell;         // 0x007d44f8
extern UI_ID g_idMenuMagicSelect;               // 0x007d4570

bool UI_MagicSelectPick(Element* pElement) {
    if (pElement) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuMagicSelect_spell;
        void* pSpell = pElement->GetProperty(kKey, 8, 0, 0).m_pPointer;
        UI_QuickMenuSetSlot(2, 0, 0, pSpell);
        Element* pMenu = UI_FindMenu(g_idMenuMagicSelect);
        if (pMenu) {
            PropertyValue kNone;
            kNone.m_iInteger = (short)0x80B4;
            pMenu->SetProperty((Property)0xFFFF8047, kNone, 0x10);
            delete pMenu;
        }
    }
    return true;
}
