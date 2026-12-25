// Inventory select filter: true when the filter object is of a type the menu can pick and has no
// enchantment.
#include <game/ui.h>
#include <game/object.h>
#include <game/book.h>
#include <game/object_type.h>

bool UI_InventoryFilterTypeOk() {
    Object* pObject = (Object*)UI_GetInventorySelectFilterObject();
    bool bOk = true;
    switch (pObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_ENCHANTMENT: case OBJECT_TYPE_PROBE: case OBJECT_TYPE_REPAIR_TOOL: case OBJECT_TYPE_MISC_ITEM:
    case OBJECT_TYPE_LIGHT: case OBJECT_TYPE_AMMO: case OBJECT_TYPE_INGREDIENT:
        bOk = false;
        break;
    case OBJECT_TYPE_APPARATUS: bOk = false; break;
    case OBJECT_TYPE_ALCHEMY: bOk = false; break;
    case OBJECT_TYPE_LOCKPICK: bOk = false; break;
    case OBJECT_TYPE_BOOK:
        if (((Book*)pObject)->m_iBookType == 0) return false;
        break;
    }
    if (pObject->GetEnchantment()) bOk = false;
    return bOk;
}
