// Picking up a placed reference.
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/inventory_gold.h>
#include <game/item_data.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/string_buffer.h>

// What a pile of gold is worth; 1 for everything else.
static inline int GetGoldPileValue(BaseObject* pObject) {
    if (pObject->m_kObjectType.Get() == 'CSIM') {
        char* pcID = g_kThreadSafeStringBuffer.Get();
        sprintf(pcID, "%s", pObject->GetObjectID());
        if (!_strnicmp(pcID, "Gold_", 5)) {
            for (int i = 1; i < 5; i++) {
                if (pObject == g_akGoldPiles[i].m_pObject) return g_akGoldPiles[i].m_iValue;
            }
        }
    }
    return 1;
}

// NOT MATCHING YET (0x00497bc0): ours keeps piCount in ebp and spills this,
// where the original does the reverse (1 byte longer). A reference parameter
// and several control-flow shapes did not change it.
ItemData* Inventory::AddItemByReference(MobileActor* pMobile, Reference* pReference, int* piCount) {
    BaseObject* pObject = pReference->m_pBaseObject;
    ItemData* pItemData = pReference->GetAttachedItemData();
    if (pItemData) {
        *piCount = pItemData->m_iCount;
        // Quirk: every reference gets this count before the stack test.
        pItemData->m_iCount = GetGoldPileValue(pObject);
        if (IsItemDataStackable(pItemData, pObject, false)) {
            delete pItemData;
            pItemData = 0;
            pReference->ClearAttachedItemData();
        } else {
            pItemData->m_iCount = *piCount;
        }
    }
    AddItem(pMobile, pObject, *piCount, false, &pItemData);
    return pItemData;
}
