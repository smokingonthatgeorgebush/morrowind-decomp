// Checks on the object the inventory select menu is filtering for in the
// alchemy menu: which apparatus slot it is for, or an ingredient.
#include <game/ui.h>
#include <game/apparatus.h>
#include <game/object_type.h>

bool UI_IsFilterApparatusType2() {
    Apparatus* pApparatus = (Apparatus*)UI_GetInventorySelectFilterObject();
    if (pApparatus && pApparatus->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS && pApparatus->m_iType == 2) return true;
    return false;
}

bool UI_IsFilterApparatusType0() {
    Apparatus* pApparatus = (Apparatus*)UI_GetInventorySelectFilterObject();
    if (pApparatus && pApparatus->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS && pApparatus->m_iType == 0) return true;
    return false;
}

bool UI_IsFilterApparatusType3() {
    Apparatus* pApparatus = (Apparatus*)UI_GetInventorySelectFilterObject();
    if (pApparatus && pApparatus->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS && pApparatus->m_iType == 3) return true;
    return false;
}

bool UI_IsFilterApparatusType1() {
    Apparatus* pApparatus = (Apparatus*)UI_GetInventorySelectFilterObject();
    if (pApparatus && pApparatus->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS && pApparatus->m_iType == 1) return true;
    return false;
}

bool UI_IsFilterIngredient() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectFilterObject();
    if (!pObject) return false;
    return pObject->m_kObjectType.Get() == (int)OBJECT_TYPE_INGREDIENT ? true : false;
}
