// UI_UpdateCurrentMagicFromEquipmentStack.
#include <game/actor.h>
#include <game/ui.h>

void UI_UpdateCurrentMagicFromEquipmentStack(void* pUnused1, void* pUnused2, EquipmentStack* pStack) {
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        Element* pLayout = pMenu->FindChild(g_idMenuMulti_magic_layout);
        pLayout->SetProperty((Property)0xFFFF8063, (int)&UI_CurrentMagicHelpEvent, 0x20);
        Element* pWeapon = pMenu->FindChild(g_idMenuMulti_weapon_icon);
        Element* pMagic = pMenu->FindChild(g_idMenuMulti_magic_icon);
        pWeapon->FUN_00589680(g_idMenuMulti_magic_icon);
        pMagic->FUN_00589680(g_idMenuMulti_weapon_icon);
        UI_SetCurrentMagicIcon(pStack);
        pWeapon->FUN_00589680(g_idMenuMulti_weapon_icon);
        pMagic->FUN_00589680(g_idMenuMulti_magic_icon);
    }
}
