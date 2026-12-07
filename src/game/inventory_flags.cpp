// TES3::Inventory: what kinds of thing it holds. Apart from CopyFrom, which
// calls this.
#include <game/actor.h>
#include <game/misc_item.h>

// Bit 1: something is enchanted. Bit 2: there is a key.
void Inventory::UpdateContentFlags() {
    if (m_ucFlags & 1) {
        m_ucFlags &= ~6;
        for (IteratedList::Node* p = m_kItemStacks.GetFirst(); p; p = m_kItemStacks.GetNext()) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            if (pStack && pStack->m_pObject) {
                if (pStack->m_pObject->GetEnchantment()) m_ucFlags |= 2;
                if (pStack->m_pObject->m_kObjectType.Get() == 'CSIM' && ((Misc*)pStack->m_pObject)->IsKey()) m_ucFlags |= 4;
            }
        }
    }
}
