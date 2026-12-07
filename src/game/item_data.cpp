// TES3::ItemData: whether a stack's data still matters.
#include <game/actor.h>
#include <game/item_data.h>
#include <game/light.h>
#include <game/magic.h>
#include <game/misc_item.h>
#include <game/object.h>

// The soul value -1.0f, as bits, means no soul. Inlining this part keeps the
// null checks ahead of the register saves.
static inline bool IsPlainData(ItemData* pItemData, BaseObject* pObject, bool bIgnoreOwner) {
    bool bStackable = true;
    if (!bIgnoreOwner) {
        if (pItemData->m_pOwner || pItemData->m_pScript || pItemData->m_iCount != Misc_GetGoldStackCount((Misc*)pObject)) bStackable = false;
    } else {
        if (pItemData->m_pScript || pItemData->m_iCount != Misc_GetGoldStackCount((Misc*)pObject)) bStackable = false;
    }
    switch (pObject->m_kObjectType.Get()) {
    case 'CSIM':
        if (IsSoulGem(pObject) && pItemData->m_iSoul != (int)0xBF800000) bStackable = false;
        break;
    case 'HGIL':
        if (((Light*)pObject)->m_iTime != pItemData->m_fTimeLeft) bStackable = false;
        break;
    case 'PAEW':
        if (((Object*)pObject)->FUN_004f2480()) break;
    case 'OMRA':
        if (pObject->GetDurability() != pItemData->m_iCondition) bStackable = false;
        break;
    case 'APER':
    case 'BORP':
    case 'KCOL':
        if (pObject->GetUses() != pItemData->m_iCondition) bStackable = false;
        break;
    }
    if (bStackable && pObject->GetEnchantment() && pObject->GetEnchantment()->m_usMaxCharge != pItemData->m_fCharge) bStackable = false;
    return bStackable;
}

bool IsItemDataStackable(ItemData* pItemData, BaseObject* pObject, bool bIgnoreOwner) {
    if (pItemData && pObject) return IsPlainData(pItemData, pObject, bIgnoreOwner);
    return false;
}
