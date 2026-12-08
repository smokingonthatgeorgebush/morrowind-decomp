// A stack's tiles.
#include <stdlib.h>
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/object.h>

// NOT MATCHING YET (0x00633400): ours keeps the loop index in ebp and the
// count on the stack; the original does the reverse (1 byte longer). Loop and
// declaration variants did not change it.
int InventoryData::AddStackTiles(ItemStack* pStack, int iTileType, Inventory* pInventory, int iUnused,
                                 InventoryTile* pSource) {
    int iAdded = 0;
    bool bTraded = IsTradedKind(iTileType, pStack->m_pObject->m_kObjectType.Get());
    pSource->m_cUnknown14 = 1;
    if (pStack->m_pVariables) {
        int i;
        for (i = 0; i < (int)pStack->m_pVariables->m_uiSize; i++) {
            ItemData* pItemData = pStack->m_pVariables->m_pData[i];
            if (pStack->m_pObject) {
                iAdded += AddTile(pStack->m_pObject, pItemData, iTileType, pInventory, 1, bTraded, pSource) != 0;
                pSource = 0;
            }
        }
        int iCount = abs(pStack->m_iCount);
        if (i < iCount) {
            iAdded += AddTile(pStack->m_pObject, 0, iTileType, pInventory, iCount - i, bTraded, pSource) != 0;
        }
        return iAdded;
    }
    return AddTile(pStack->m_pObject, 0, iTileType, pInventory, abs(pStack->m_iCount), bTraded, pSource) != 0;
}
