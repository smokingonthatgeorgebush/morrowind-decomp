// Inventory select filter: is there a filter object that can be used (a non-miscellaneous
// object, or a soul gem whose extra data holds a real value)?
#include <game/ui.h>
#include <game/object.h>
#include <game/actor.h>

struct InventoryFilterExtra {
    char m_pad00[0x10];
    int m_iValue;                               // +0x10: 0xBF800000 (-1.0f) means none
};

bool UI_InventoryFilterUsable() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectFilterObject();
    InventoryFilterExtra* pExtra = (InventoryFilterExtra*)UI_GetInventorySelectFilterExtra();
    if (pObject) {
        if (pObject->m_kObjectType.Get() != 0x4353494D) return true;
        if (IsSoulGem(pObject) && pExtra && pExtra->m_iValue && pExtra->m_iValue != 0xBF800000) return true;
    }
    return false;
}
