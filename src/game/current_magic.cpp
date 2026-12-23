// Choosing and clearing the current magic from an enchanted item.
#include <game/actor.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x0052b2a0): VC6 keeps a zero in ebx for our stores; the
// original reuses the null pStack in eax. Tried: storing pStack itself (it is
// folded to the same constant), the property value as a PropertyValue local,
// as (int)pStack, and with the id cast to unsigned short.
void MobileActor::SetCurrentMagicFromEquipmentStack(EquipmentStack* pStack) {
    if (!pStack) {
        m_kCurrentEnchantedItem.m_pObject = 0;
        m_kCurrentEnchantedItem.m_pItemData = 0;
        if (this == g_pWorldController->GetMobilePlayer()) {
            Element* pMenu = UI_FindMenu(g_idMenuMagic);
            if (pMenu) {
                pMenu->SetProperty((Property)g_idMagicSelectedProperty, 0, 1);
            }
        }
        return;
    }
    m_kCurrentEnchantedItem.m_pObject = pStack->m_pObject;
    m_kCurrentEnchantedItem.m_pItemData = pStack->m_pItemData;
    Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
    if (!pEnchantment) {
        MagicSourceCombo* pCombo = &m_kCurrentSpell;
        pCombo->m_pGeneric = pEnchantment;
        *(int*)&pCombo->m_ucSourceType = (int)pEnchantment;
        return;
    }
    switch (pEnchantment->m_kObjectType.Get()) {
    case 'LEPS': m_kCurrentSpell.Set(pEnchantment, 1); break;
    case 'HCNE': m_kCurrentSpell.Set(pEnchantment, 2); break;
    case 'HCLA': m_kCurrentSpell.Set(pEnchantment, 3); break;
    }
}
