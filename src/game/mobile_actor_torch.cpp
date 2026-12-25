// TES3::MobileActor: a carried light burning out.
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/mobile_actor_base.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// Stops the flames under a node and makes its materials black. Working name.
void ExtinguishLightModel(NiNode* pNode);   // 0x004d26d0
extern bool g_bUpdateInventoryImage;        // 0x007b6d04

// Takes the light off and out of the inventory.
void MobileActor::BurnOutLight() {   // 0x00525100
    if (m_pTorchSlot && m_pReference->GetAttachedLightData()) {
        ExtinguishLightModel(m_pReference->m_spSceneNode);
        m_pReference->GetAttachedLightData()->m_fFlickerPhase = 0.0f;
        if (m_pTorchSlot->m_pItemData) m_pTorchSlot->m_pItemData->m_fTimeLeft = 0.0f;
        BaseObject* pLight = m_pTorchSlot->m_pObject;
        ItemData* pItemData = m_pTorchSlot->m_pItemData;
        InventoryTile* pTile = 0;
        if (m_cActorType == 2) pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pLight, pItemData, 2);
        GetActorBaseInline()->UnequipItem(pLight, true, this, true, pItemData);
        GetActorBaseInline()->m_kInventory.RemoveItemCount(this, pLight, pItemData, 1, false);
        m_pReference->UpdateShield();
        m_pReference->RemoveLightAttachment();
        if (m_cActorType == 2) {
            g_bUpdateInventoryImage = false;
            g_pWorldController->m_pInventoryData->RemoveTile(pTile, false);
            UI_UpdateInventoryTiles();
            UI_UpdateInventoryWindowTitle();
            g_bUpdateInventoryImage = true;
        }
        m_uiActorFlags &= ~0x80000;
    }
}
