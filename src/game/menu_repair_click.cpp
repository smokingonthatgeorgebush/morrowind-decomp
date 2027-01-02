// Clicking an item in the repair menu. Function names are working names.
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/audio_controller.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/script.h>
#include <game/skill.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRepair;                  // 0x007d596c
extern UI_ID g_idMenuRepair_ListNumber;       // 0x007d59bc
extern UI_ID g_idMenuRepair_Object;           // 0x007d5980
extern UI_ID g_idMenuRepair_extra;            // 0x007d5942
extern UI_ID g_idMenuRepair_fill;             // 0x007d59ac
extern UI_ID g_idMenuRepair_object_layout;    // 0x007d59ae
extern UI_ID g_idMenuRepair_title;            // 0x007d59e4
extern UI_ID g_idMenuRepair_uses;             // 0x007d592c
extern UI_ID g_idPartFillbar_current;         // 0x007d7ad8

int UI_RollRepair();                          // 0x0060ecd0
float UI_RollSoulGemRecharge();               // 0x0060ee80
void UI_ShowRepairMenu(InventoryTile* pTile);   // 0x0060d580
bool UI_EquipInventoryTileToPlayer(InventoryTile* pTile, int iUnknown);   // 0x005ce130

enum {
    GMST_sUses = 0x26,
    GMST_sNotifyMessage51 = 0x230,
    GMST_sRepairFailed = 0x346,
    GMST_sRepairSuccess = 0x347
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

// What the menu stored on an element under a property id.
static inline void* GetStored(Element* pElement, const UI_ID& id) {
    PropertyKey kKey = *(PropertyKey*)&id;
    return pElement->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

static inline int GetStoredInt(Element* pElement, const UI_ID& id) {
    PropertyKey kKey = *(PropertyKey*)&id;
    return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

static inline int EffectsVolume() {
    AudioController* pAudio = g_pWorldController->m_pAudioController;
    return pAudio->m_ucVolumeMaster * pAudio->m_ucVolumeEffects / 250;
}

static inline void SetInteger(Element* pElement, UI_ID id, int iValue) {
    pElement->SetProperty((Property)(unsigned short)id, IntegerValue(iValue), 1);
}

bool UI_RepairClickItem(Element* pElement, int iEvent, int iA, int iB, Element* pSource) {   // 0x0060e260
    Element* pMenu = UI_FindMenu((unsigned short)g_idMenuRepair);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    g_pWorldController->GetMobilePlayer()->RemoveInvisibility();
    if (pMenu) {
        pMenu->TimingUpdate();
        ItemStack* pStack = (ItemStack*)GetStored(pSource, g_idMenuRepair_Object);
        BaseObject* pItem = (BaseObject*)GetStored(pMenu, g_idMenuRepair_Object);
        PropertyKey kExtra;
        kExtra.m_id = g_idMenuRepair_extra;
        ItemData* pItemData = (ItemData*)pMenu->GetProperty(kExtra, 8, 0, 0).m_pPointer;
        int iIndex = GetStoredInt(pSource, g_idMenuRepair_ListNumber);
        Element* pBar = (Element*)GetStored(pSource, g_idMenuRepair_fill);
        int iMax = pStack->m_pObject->GetDurability();
        if (pItem && pItemData) {
            if (pItem->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL) {
                pMenu->TimingUpdate();
                int iRepair = UI_RollRepair();
                pItemData->m_iCondition--;
                if (pStack->m_pVariables->m_pData[iIndex]->m_pScript) {
                    int iVariable;
                    if (((Script*)pStack->m_pVariables->m_pData[iIndex]->m_pScript)->GetLocalVarIndexAndType("OnPCRepair", &iVariable) == 's') {
                        pStack->m_pVariables->m_pData[iIndex]->m_pVariables->m_psShortValues[iVariable] = 1;
                    }
                }
                if (iRepair == -1) {
                    UI_ShowMessageBox(SETTING_TEXT(GMST_sRepairFailed), 0, true);
                    g_pDataHandler->AddSoundById("repair fail", 0, 0, EffectsVolume(), 1.0f, 0);
                } else {
                    UI_ShowMessageBox(SETTING_TEXT(GMST_sRepairSuccess), 0, true);
                    g_pDataHandler->AddSoundById("repair", 0, 0, EffectsVolume(), 1.0f, 0);
                    if (iRepair >= iMax - pStack->m_pVariables->m_pData[iIndex]->m_iCondition) {
                        pStack->m_pVariables->m_pData[iIndex]->m_iCondition = iMax;
                        Element* pRow = (Element*)GetStored(pSource, g_idMenuRepair_title);
                        if (pRow) delete pRow;
                        InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(
                            pStack->m_pObject, pStack->m_pVariables->m_pData[iIndex], TILE_TYPE_INVENTORY);
                        // The repaired item joins the tile of whole ones of its kind.
                        if (pTile != g_pWorldController->m_pInventoryData->FindTile(pStack->m_pObject)
                            && IsItemDataStackable(pStack->m_pVariables->m_pData[iIndex], pStack->m_pObject, false)) {
                            pTile->m_pItemData = 0;
                            g_pWorldController->m_pInventoryData->AddTile(pTile);
                            g_pWorldController->GetMobilePlayer()->GetNPCInstance()->m_kInventory.DeleteItemData(
                                pStack->m_pObject, pStack->m_pVariables->m_pData[iIndex]);
                            if (pItemData->m_iCondition <= 0) {
                                sprintf(pcBuffer, SETTING_TEXT(GMST_sNotifyMessage51), pItem->GetName());
                                UI_ShowMessageBox(pcBuffer, 0, true);
                                pTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, TILE_TYPE_INVENTORY);
                                Actor* pPlayer = g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
                                pPlayer->m_kInventory.RemoveItemCount(
                                    g_pWorldController->GetMobilePlayer(), pItem, pItemData, 1, true);
                                g_pWorldController->m_pInventoryData->RemoveTile(pTile, false);
                                Element* pLayout = pMenu->Get58((unsigned short)g_idMenuRepair_object_layout);
                                Element* pTitle = pMenu->Get58((unsigned short)g_idMenuRepair_title);
                                if (pLayout) delete pLayout;
                                if (pTitle) delete pTitle;
                                pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pItem, 0, TILE_TYPE_INVENTORY);
                                if (pTile) {
                                    Element* pOld = UI_FindMenu((unsigned short)g_idMenuRepair);
                                    if (pOld) delete pOld;
                                    UI_RequestMenuModeOff(0);
                                    UI_EquipInventoryTileToPlayer(pTile, 0);
                                    return true;
                                }
                                SetInteger(pMenu, g_idMenuRepair_Object, 0);
                                SetInteger(pMenu, g_idMenuRepair_extra, 0);
                            } else {
                                InventoryTile* pToolTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, TILE_TYPE_INVENTORY);
                                Element* pOld = UI_FindMenu((unsigned short)g_idMenuRepair);
                                if (pOld) delete pOld;
                                UI_RequestMenuModeOff(0);
                                if (pToolTile) {
                                    UI_ShowRepairMenu(pToolTile);
                                    return true;
                                }
                                DebugTrace("the item is no longer there but should be");
                            }
                        }
                    } else {
                        pStack->m_pVariables->m_pData[iIndex]->m_iCondition += iRepair;
                        SetInteger(pBar, g_idPartFillbar_current, pStack->m_pVariables->m_pData[iIndex]->m_iCondition);
                    }
                    float fProgress = g_pDataHandler->m_pNonDynamicData->GetSkill(SKILL_ARMORER)->GetProgressAction(0);
                    g_pWorldController->GetMobilePlayer()->ExerciseSkill(SKILL_ARMORER, fProgress);
                }
                if (pItemData->m_iCondition > 0) {
                    Element* pUses = pMenu->Get58((unsigned short)g_idMenuRepair_uses);
                    if (pUses) {
                        sprintf(pcBuffer, "%s %d", SETTING_TEXT(GMST_sUses), pItemData->m_iCondition);
                        pUses->SetText(pcBuffer);
                    } else {
                        DebugTrace("can't find uses brick in menu repair");
                    }
                } else {
                    sprintf(pcBuffer, SETTING_TEXT(GMST_sNotifyMessage51), pItem->GetName());
                    UI_ShowMessageBox(pcBuffer, 0, true);
                    InventoryTile* pToolTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, TILE_TYPE_INVENTORY);
                    Actor* pPlayer = g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
                    pPlayer->m_kInventory.RemoveItemCount(
                        g_pWorldController->GetMobilePlayer(), pItem, pItemData, 1, true);
                    g_pWorldController->m_pInventoryData->RemoveTile(pToolTile, false);
                    Element* pLayout = pMenu->Get58((unsigned short)g_idMenuRepair_object_layout);
                    Element* pTitle = pMenu->Get58((unsigned short)g_idMenuRepair_title);
                    if (pLayout) delete pLayout;
                    if (pTitle) delete pTitle;
                    InventoryTile* pNext = g_pWorldController->m_pInventoryData->FindTileForItem(pItem, 0, TILE_TYPE_INVENTORY);
                    if (pNext) {
                        Element* pOld = UI_FindMenu((unsigned short)g_idMenuRepair);
                        if (pOld) delete pOld;
                        UI_RequestMenuModeOff(0);
                        UI_EquipInventoryTileToPlayer(pNext, 0);
                        return true;
                    }
                    SetInteger(pMenu, g_idMenuRepair_Object, 0);
                    SetInteger(pMenu, g_idMenuRepair_extra, 0);
                }
            } else {
                float fCharge = (float)((Creature*)pItemData->m_iSoul)->m_kData.m_iSoul;
                fCharge *= UI_RollSoulGemRecharge();
                if (fCharge != 0.0f) {
                    g_pDataHandler->AddSoundById("enchant success", 0, 0, EffectsVolume(), 1.0f, 0);
                } else {
                    g_pDataHandler->AddSoundById("enchant fail", 0, 0, EffectsVolume(), 1.0f, 0);
                }
                pStack->m_pVariables->m_pData[iIndex]->m_fCharge += fCharge;
                Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
                if (pStack->m_pVariables->m_pData[iIndex]->m_fCharge >= pEnchantment->m_usMaxCharge) {
                    pStack->m_pVariables->m_pData[iIndex]->m_fCharge = pStack->m_pObject->GetEnchantment()->m_usMaxCharge;
                }
                sprintf(pcBuffer, SETTING_TEXT(GMST_sNotifyMessage51), pItem->GetName());
                UI_ShowMessageBox(pcBuffer, 0, true);
                InventoryTile* pGemTile = g_pWorldController->m_pInventoryData->FindTileExact(pItem, pItemData, TILE_TYPE_INVENTORY);
                // Azura's Star is only emptied.
                if (_stricmp(pItem->GetObjectID(), "Misc_SoulGem_Azura")) {
                    Actor* pPlayer = g_pWorldController->GetMobilePlayer()->m_pNPCInstance;
                    pPlayer->m_kInventory.RemoveItemCount(
                        g_pWorldController->GetMobilePlayer(), pItem, pItemData, 1, true);
                    g_pWorldController->m_pInventoryData->RemoveTile(pGemTile, true);
                } else {
                    pItemData->m_fCharge = -1.0f;
                }
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(pStack->m_pVariables->m_pData[iIndex]->m_fCharge), 2);
                Element* pLayout = pMenu->Get58((unsigned short)g_idMenuRepair_object_layout);
                Element* pTitle = pMenu->Get58((unsigned short)g_idMenuRepair_title);
                if (pLayout) delete pLayout;
                if (pTitle) delete pTitle;
                SetInteger(pMenu, g_idMenuRepair_Object, 0);
                SetInteger(pMenu, g_idMenuRepair_extra, 0);
                float fProgress = g_pDataHandler->m_pNonDynamicData->GetSkill(SKILL_ENCHANT)->GetProgressAction(0);
                g_pWorldController->GetMobilePlayer()->ExerciseSkill(SKILL_ENCHANT, fProgress);
            }
        }
        pMenu->PerformLayout(1);
    }
    return true;
}
