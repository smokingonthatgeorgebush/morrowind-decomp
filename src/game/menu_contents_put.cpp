// Putting the dragged item into the contents menu of a container or an actor.
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/asset_files.h>
#include <game/game_setting_ids.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartHelpMenu_originallocation;      // 0x007d7bc8
extern UI_ID g_idMenuContents_Actor;                 // 0x007d3024
extern UI_ID g_idMenuContents_Object;                // 0x007d3148
extern UI_ID g_idMenuContents_ObjectContainer;       // 0x007d313c
extern UI_ID g_idMenuContents_ObjectRefr;            // 0x007d3048
extern UI_ID g_idMenuContents_PickPocket;            // 0x007d3120
extern UI_ID g_idMenuContents_Thing;                 // 0x007d308c
extern UI_ID g_idMenuContents_containerweight;       // 0x007d2fac
extern UI_ID g_idMenuContents_count;                 // 0x007d3168
extern UI_ID g_idMenuContents_extra;                 // 0x007d2fc4
extern UI_ID g_idMenuContents_scrollpane;            // 0x007d2fe4
extern UI_ID g_idMenuContents_totalweight;           // 0x007d30b8
extern float g_fUnknown7D3184;                       // 0x007d3184
extern float g_fCompanionValue;                      // 0x007d3188

bool UI_InventoryOnUpdateDrag(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cb530
bool UI_ContentsTileClicked(Element* pElement, int iA, int iB, int iC, Element* pSource);     // 0x005b4bd0
bool UI_ContentsItemHover(int iA, int iB, int iC, int iD, Element* pSource);                  // 0x005b6f70
void UI_UpdateContentsEncumbrance();                 // 0x005b7830

enum {
    GMST_sContentsMessage2 = 0x27D,
    GMST_sContentsMessage3 = 0x27E
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyKey KeyOf(UI_ID& id) {
    PropertyKey kKey = *(PropertyKey*)&id;
    return kKey;
}

static inline void SetInteger(Element* pElement, Property eProperty, int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    pElement->SetProperty(eProperty, kValue, 1);
}

static inline void SetPointer(Element* pElement, Property eProperty, void* pValue) {
    PropertyValue kValue;
    kValue.m_pPointer = pValue;
    pElement->SetProperty(eProperty, kValue, 8);
}

static inline void SetState(Element* pElement, Property eProperty, Property eValue) {
    PropertyValue kValue;
    kValue.m_iInteger = eValue;
    pElement->SetProperty(eProperty, kValue, 0x10);
}

// A part of the tile takes the click and hover handlers and the item from the tile.
#define INHERIT_TILE(pPart) \
    do { \
        SetState(pPart, UI_PROPERTY_CLICK, UI_PROPERTY_INHERIT); \
        SetState(pPart, UI_PROPERTY_HELP, UI_PROPERTY_INHERIT); \
        SetState(pPart, (Property)(unsigned short)g_idMenuContents_Thing, UI_PROPERTY_INHERIT); \
        SetState(pPart, (Property)(unsigned short)g_idMenuContents_extra, UI_PROPERTY_INHERIT); \
        SetState(pPart, (Property)(unsigned short)g_idMenuContents_Object, UI_PROPERTY_INHERIT); \
        SetState(pPart, (Property)(unsigned short)g_idMenuContents_count, UI_PROPERTY_INHERIT); \
    } while (0)

// Says why the item can not go in and puts it into the inventory instead.
static inline void RefuseTile(Element* pMenu, int iSetting) {
    UI_ShowMessageBox(SETTING_TEXT(iSetting), 0, true);
    UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
}

InventoryTile* UI_PutItemInContents(int iUnused, InventoryTile* pTile) {   // 0x005b5d00
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    if (pMenu) {
        Element* pCursor = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
        if (pCursor || pTile) {
            if (!pTile) {
                PropertyKey kOrigin;
                kOrigin.m_id = g_idPartHelpMenu_originallocation;
                pTile = (InventoryTile*)pCursor->GetProperty(kOrigin, 8, 0, 0).m_pPointer;
            }
            if (pTile) {
                PropertyKey kContainer;
                kContainer.m_id = g_idMenuContents_Container;
                Inventory* pInventory = (Inventory*)pMenu->GetProperty(kContainer, 8, 0, 0).m_pPointer;
                Actor* pObject = (Actor*)pMenu->GetProperty(KeyOf(g_idMenuContents_ObjectContainer), 8, 0, 0).m_pPointer;
                if (pObject) {
                    if (pObject->IsOrganic()) {
                        RefuseTile(pMenu, GMST_sContentsMessage2);
                        return pTile;
                    }
                    if (pObject->m_kObjectType.Get() == OBJECT_TYPE_CONTAINER) {
                        float fCapacity = pMenu->GetProperty(KeyOf(g_idMenuContents_containerweight), 2, 0, 0).m_fFloat;
                        if (fCapacity != -1.0f) {
                            float fWeight = pMenu->GetProperty(KeyOf(g_idMenuContents_totalweight), 2, 0, 0).m_fFloat;
                            fWeight += pTile->GetItem()->GetWeight() * pTile->GetCount();
                            if (fWeight > fCapacity) {
                                RefuseTile(pMenu, GMST_sContentsMessage3);
                                return pTile;
                            }
                            PropertyValue kWeight;
                            kWeight.m_fFloat = fWeight;
                            pMenu->SetProperty((Property)(unsigned short)g_idMenuContents_totalweight, kWeight, 2);
                        }
                    }
                }
                if (pTile->m_bIsBoundItem) {
                    RefuseTile(pMenu, GMST_sContentsMessage1);
                    return pTile;
                }
                if (pMenu->GetProperty(KeyOf(g_idMenuContents_PickPocket), 1, 0, 0).m_iInteger) return pTile;

                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 1, 0);
                char* pcBuffer = g_kThreadSafeStringBuffer.Get();
                int iCount = pTile->m_iCount;
                ItemData* pItemData = pTile->m_pItemData;
                BaseObject* pItem = pTile->m_pItem;
                Actor* pPlayer = g_pWorldController->GetMobilePlayer()->GetNPCInstance();
                pPlayer->m_kInventory.RemoveItemCount(g_pWorldController->GetMobilePlayer(), pItem, pItemData, iCount, true);
                pTile->m_iTileType = 4;   // a tile of the contents menu
                MobileActor* pActor = (MobileActor*)pMenu->GetProperty(KeyOf(g_idMenuContents_Actor), 8, 0, 0).m_pPointer;
                Reference* pReference = (Reference*)pMenu->GetProperty(KeyOf(g_idMenuContents_ObjectRefr), 8, 0, 0).m_pPointer;
                pInventory->AddItem(pActor, pTile->m_pItem, pTile->m_iCount, false, &pTile->m_pItemData);
                if (pObject->m_kObjectType.Get() == OBJECT_TYPE_NPC) {
                    int iType = pTile->GetItem()->m_kObjectType.Get();
                    if (iType == OBJECT_TYPE_ARMOR || iType == OBJECT_TYPE_CLOTHING) {
                        pObject->UnequipAllItems(pActor);
                        pObject->ReevaluateEquipment();
                    }
                    int iIndex;
                    if (pReference->GetItemDataScript()
                        && ((Script*)pReference->GetItemDataScript())->GetLocalVarIndexAndType("minimumprofit", &iIndex) == 'f') {
                        char* pcID = g_kThreadSafeStringBuffer.Get();
                        sprintf(pcID, pTile->m_szItemID);
                        if (!strnicmp(pcID, "Gold_", 5)) g_fCompanionValue += pTile->m_iCount;
                        else g_fCompanionValue += pTile->GetItem()->GetValue() * pTile->GetCount();
                    }
                    if (g_fUnknown7D3184 != 0.0f) UI_UpdateContentsEncumbrance();
                }

                InventoryTile* pMerged = 0;
                if (pTile->m_cUnknown14 && (pMerged = g_pWorldController->m_pInventoryData->AddTile(pTile)) != 0 && pMerged != pTile) {
                    // Only the count of the tile that was already there changes.
                    Element* pElement = pMerged->m_pElement;
                    char* pcCount = g_kThreadSafeStringBuffer.Get();
                    if (pElement) {
                        Element* pInventoryMenu = UI_FindMenu(g_idMenuInventory);
                        bool bBusy = pInventoryMenu->m_iUpdateReqTimestamp != 0;
                        pInventoryMenu->TimingUpdate();
                        sprintf(pcCount, "%d", pMerged->m_iCount);
                        Element* pCount = pElement->Get58((unsigned short)g_idMenuContents_count);
                        if (pMerged->m_iCount > 1 && pCount) {
                            pCount->SetText(pcCount);
                        } else if (pMerged->m_iCount > 1) {
                            Element* pPicture = pElement->m_vChildren[1];
                            pCount = pPicture->CreateLabel(g_idMenuContents_count, pcCount, false, false);
                            pCount->m_fAbsolutePositionAlignX = 1.0f;
                            pCount->m_fAbsolutePositionAlignY = 1.0f;
                            INHERIT_TILE(pCount);
                            pCount->SetPaletteColour(UI_PROPERTY_COUNT_COLOR);
                        } else if (pCount) {
                            delete pCount;
                        }
                        if (!bBusy) pInventoryMenu->PerformLayout(1);
                    }
                } else {
                    Element* pPane = WidgetScrollPane_GetContentPane(pMenu->Get58((unsigned short)g_idMenuContents_scrollpane));
                    pTile->SetFlags(1);
                    BaseObject* pTileItem = pTile->GetItem();
                    bool bEmpty = false;
                    // The original queries the path once before checking its length.
                    pTileItem->GetIconPath();
                    if (!strlen(pTileItem->GetIconPath())) bEmpty = true;
                    char* pcIcon = g_kThreadSafeStringBuffer.Get();
                    sprintf(pcIcon, "%s\\%s", "Icons", pTileItem->GetIconPath());
                    if (!ResolveAssetPath(pcIcon, 0) || bEmpty) sprintf(pcIcon, "%s\\Default Icon.tga", "Icons");

                    Element* pColumn = pPane->m_vChildren[0];
                    if (!pColumn) {
                        pColumn = pPane->CreateBlock(UI_PROPERTY_NULL, false);
                        pColumn->SetAutoWidth(true);
                        pColumn->SetAutoHeight(true);
                        SetState(pColumn, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
                    }
                    Element* pElement = pColumn->CreateImage(UI_PROPERTY_NULL, "Textures\\menu_icon_none.tga", false);
                    SetInteger(pElement, UI_PROPERTY_BORDER, 0);
                    SetInteger(pElement, UI_PROPERTY_WIDTH, 44);
                    SetInteger(pElement, UI_PROPERTY_HEIGHT, 44);
                    pElement->SetProperty(UI_PROPERTY_CLICK, (int)UI_ContentsTileClicked, 0x20);
                    pElement->SetProperty(UI_PROPERTY_HELP, (int)UI_ContentsItemHover, 0x20);
                    SetPointer(pElement, (Property)(unsigned short)g_idMenuContents_Thing, pTile);
                    SetPointer(pElement, (Property)(unsigned short)g_idMenuContents_extra, pTile->GetItemData());
                    SetPointer(pElement, (Property)(unsigned short)g_idMenuContents_Object, pTile->GetItem());
                    pElement->m_bFlagExtendImageToBounds = false;
                    pTile->m_pElement = pElement;

                    Element* pShadow = pElement->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
                    SetState(pShadow, UI_PROPERTY_SCALE, UI_PROPERTY_SCALE);
                    SetInteger(pShadow, UI_PROPERTY_WIDTH, 32);
                    SetInteger(pShadow, UI_PROPERTY_HEIGHT, 32);
                    INHERIT_TILE(pShadow);
                    pShadow->m_fAbsolutePositionAlignX = 0.0f;
                    pShadow->m_fAbsolutePositionAlignY = 0.0f;
                    SetInteger(pShadow, UI_PROPERTY_NODE_OFFSET_X, 10);
                    SetInteger(pShadow, UI_PROPERTY_NODE_OFFSET_Y, -10);
                    pShadow->SetColour(0, 0, 0, -1.0f);
                    pShadow->SetMenuAlpha(0.5f);
                    pShadow->m_bFlagExtendImageToBounds = true;

                    Element* pIcon = pElement->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
                    SetInteger(pIcon, UI_PROPERTY_BORDER, 6);
                    SetInteger(pIcon, UI_PROPERTY_WIDTH, 32);
                    SetInteger(pIcon, UI_PROPERTY_HEIGHT, 32);
                    INHERIT_TILE(pIcon);

                    int iStyle = 0;
                    if (pTile->GetFlags() == TILE_FLAGS_EQUIPPED || pTile->GetFlags() == TILE_FLAGS_EQUIPPED + 1) iStyle = 1;
                    if (pTile->GetItem() && pTile->GetItem()->GetEnchantment()) iStyle += 2;
                    if (iStyle == 1) pElement->SetIcon("Textures\\menu_icon_equip.tga");
                    else if (iStyle == 2) pElement->SetIcon("Textures\\menu_icon_magic.tga");
                    else if (iStyle == 3) pElement->SetIcon("Textures\\menu_icon_magic_equip.tga");
                    if (pTile->GetFlags() == TILE_FLAGS_BARTERED) pElement->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR);

                    if (pTile->m_iCount > 1) {
                        sprintf(pcBuffer, "%i", pTile->m_iCount);
                        Element* pCount = pIcon->CreateLabel(g_idMenuContents_count, pcBuffer, false, false);
                        pCount->m_fAbsolutePositionAlignX = 1.0f;
                        pCount->m_fAbsolutePositionAlignY = 1.0f;
                        INHERIT_TILE(pCount);
                        pCount->SetPaletteColour(UI_PROPERTY_COUNT_COLOR);
                    }
                }
                if (pCursor) delete pCursor;
                return pTile;
            }
        }
    }
    return 0;
}
