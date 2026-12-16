// Inventory select filter: true when the filter object is of a type the menu can pick and has no
// enchantment.
#include <game/ui.h>
#include <game/object.h>
#include <game/book.h>

bool UI_InventoryFilterTypeOk() {
    Object* pObject = (Object*)UI_GetInventorySelectFilterObject();
    bool bOk = true;
    switch (pObject->m_kObjectType.Get()) {
    case 0x48434E45: case 0x424F5250: case 0x41504552: case 0x4353494D:
    case 0x4847494C: case 0x4F4D4D41: case 0x52474E49:
        bOk = false;
        break;
    case 0x41505041: bOk = false; break;
    case 0x48434C41: bOk = false; break;
    case 0x4B434F4C: bOk = false; break;
    case 0x4B4F4F42:
        if (((Book*)pObject)->m_iBookType == 0) return false;
        break;
    }
    if (pObject->GetEnchantment()) bOk = false;
    return bOk;
}
