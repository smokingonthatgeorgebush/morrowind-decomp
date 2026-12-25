// EquipmentStack: copying a stack for the effects that remember what an actor
// wore. Kept apart from its callers, which do not inline it.
#include <string.h>
#include <game/actor.h>
#include <game/game_setting_ids.h>
#include <game/item_data.h>
#include <game/world_controller.h>

// Whether an object is the one that a game setting names.
static inline bool IsSettingObject(BaseObject* pObject, int iSetting) {
    return _stricmp(pObject->GetObjectID(), (const char*)g_pWorldController->GetGameSettingValue(iSetting)) == 0;
}

// The data is left out when it says nothing about the item, unless the item is
// a bound one, which is told from others of its kind by its data.
EquipmentStack* EquipmentStack::CanonicalCopy(EquipmentStack* pStack) {   // 0x00465420
    EquipmentStack* pCopy = 0;
    if (pStack) {
        pCopy = new EquipmentStack;
        if (pCopy) {
            pCopy->m_pObject = pStack->m_pObject;
            if (!IsSettingObject(pStack->m_pObject, GMST_sMagicBoundDaggerID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundLongswordID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundMaceID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundBattleAxeID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundSpearID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundLongbowID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundCuirassID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundHelmID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundBootsID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundShieldID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundLeftGauntletID)
                && !IsSettingObject(pStack->m_pObject, GMST_sMagicBoundRightGauntletID)
                && IsItemDataStackable(pStack->m_pItemData, pStack->m_pObject, false)) {
                pCopy->m_pItemData = 0;
            } else {
                pCopy->m_pItemData = pStack->m_pItemData;
            }
        }
    }
    return pCopy;
}
