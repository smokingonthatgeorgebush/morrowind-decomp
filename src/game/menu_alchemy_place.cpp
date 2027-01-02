// Putting the item under the cursor into the alchemy menu: an apparatus into
// its slot, or an ingredient into the clicked one.
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/apparatus.h>
#include <game/asset_files.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuAlchemy_mortar_slot;       // 0x007d221c
extern UI_ID g_idMenuAlchemy_extra;             // 0x007d2240
extern UI_ID g_idMenuAlchemy_alembic_slot;      // 0x007d2270
extern UI_ID g_idMenuAlchemy_calcinator_slot;   // 0x007d2298
extern UI_ID g_idMenuAlchemy_count;             // 0x007d22b4
extern UI_ID g_idMenuAlchemy_retort_slot;       // 0x007d2314
extern UI_ID g_idMenuAlchemy_number_icons;      // 0x007d232c
extern UI_ID g_idMenuAlchemy_object;            // 0x007d2344
extern UI_ID g_idMenuAlchemy_thing;             // 0x007d2354
extern UI_ID g_idPartHelpMenu_originallocation; // 0x007d7bc8
extern char g_szIconPathFormat[];               // 0x00775a78
extern char g_szIconsDir[];                     // 0x00775a80
extern char g_szDefaultIconFormat[];            // 0x00775a64
extern char g_szFormatInt775D8C[];              // 0x00775d8c: "%d"

bool UI_AlchemySlotClick(int iA, int iB, int iC, int iD, Element* pSource);     // 0x00599b00: working name
bool UI_AlchemyObjectEvent(int iA, int iB, int iC, int iD, Element* pElement);  // 0x0059e0c0
void UI_AlchemyAddIngredient(int iA, void* pTile);                              // 0x0059df40
void UI_RefreshAlchemyMenu();                                                   // 0x0059e120

#define PLAYER g_pWorldController->GetMobilePlayer()

enum {
    GMST_sNotifyMessage19 = 0x210,   // "Only one apparatus can be placed in each slot of the alchemy menu."
    GMST_sNotifyMessage20 = 0x211,   // "Please remove the object already in the morter and pestal slot."
    GMST_sNotifyMessage21 = 0x212,   // the same for the alembic slot
    GMST_sNotifyMessage22 = 0x213,   // the same for the calcinator slot
    GMST_sNotifyMessage23 = 0x214    // the same for the retort slot
};
enum { ALCHEMY_TILE = 4 };   // InventoryTile::m_iTileType of a tile in this menu
enum { MORTAR, ALEMBIC, CALCINATOR, RETORT };   // Apparatus::m_iType

static inline Actor* GetActor(MobilePlayer* pPlayer) { Actor* pActor = pPlayer->m_pNPCInstance; return pActor; }
static inline void SetTileType(InventoryTile* pTile, int iTileType) { pTile->m_iTileType = iTileType; }

static inline int GetInt(Element* pElement, PropertyKey kKey) { return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger; }
static inline void* GetPointer(Element* pElement, PropertyKey kKey) { return pElement->GetProperty(kKey, 8, 0, 0).m_pPointer; }

static inline void SetInt(Element* pElement, Property eProperty, int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    pElement->SetProperty(eProperty, kValue, 1);
}

static inline void SetPointer(Element* pElement, Property eProperty, void* pValue) {
    PropertyValue kValue;
    kValue.m_pPointer = pValue;
    pElement->SetProperty(eProperty, kValue, 8);
}

static inline void SetInherited(Element* pElement, Property eProperty) {
    PropertyValue kValue;
    kValue.m_iInteger = UI_PROPERTY_INHERIT;
    pElement->SetProperty(eProperty, kValue, UI_PROPERTY_TYPE_PROPERTY);
}

static inline void ShowMessage(int iSetting) {
    UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(iSetting), 0, true);
}

// Leaves the path of an object's icon, or of the default icon, in the string
// buffer: UI_SetObjectIconOrDefault of menu_icon_check.cpp, inline.
static inline void WriteIconPath(BaseObject* pObject) {
    char cEmpty = 0;
    pObject->GetIconPath();
    if (strlen(pObject->GetIconPath()) == 0) cEmpty = 1;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, g_szIconPathFormat, g_szIconsDir, pObject->GetIconPath());
    if (!ResolveAssetPath(pcBuffer, 0) || cEmpty) sprintf(pcBuffer, g_szDefaultIconFormat, g_szIconsDir);
}

// The tile is the one under the cursor if there is none. Returns it, or 0 if there is nothing to place.
InventoryTile* UI_AlchemyPlaceItem(int iA, InventoryTile* pTile, int iCount, Element* pSlot) {   // 0x0059ac20
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pCursor = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
        if (pCursor || pTile) {
            if (!pTile) {
                PropertyKey kOrigin;
                kOrigin.m_id = g_idPartHelpMenu_originallocation;
                pTile = (InventoryTile*)pCursor->GetProperty(kOrigin, 8, 0, 0).m_pPointer;
                if (!pTile) pTile = 0;   // sic: the original keeps this test
            }
            BaseObject* pObject = pTile->GetItem();
            if (pObject->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS) {
                if (iCount > 1) {
                    ShowMessage(GMST_sNotifyMessage19);
                    return pTile;
                }
                Element* pAlchemy = UI_FindMenu(g_idMenuAlchemy);
                if (pAlchemy) {
                    if (((Apparatus*)pObject)->m_iType == MORTAR) {
                        Element* pFound = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_mortar_slot);
                        if (!GetPointer(pFound, *(PropertyKey*)&g_idMenuAlchemy_object)) {
                            WriteIconPath(pObject);
                            Element* pParent = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_mortar_slot);
                            Element* pImage = pParent->CreateImage(UI_RegisterID("Mortar"), pcBuffer, false);
                            pImage->SetProperty(UI_PROPERTY_CLICK, (int)UI_AlchemySlotClick, 0x20);
                            pImage->SetProperty(UI_PROPERTY_HELP, (int)UI_AlchemyObjectEvent, 0x20);
                            pImage->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                            SetTileType(pTile, ALCHEMY_TILE);
                            pTile->SetElement(pImage);
                            PLAYER->m_apLastUsedApparatus[MORTAR] = pObject;
                            GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pObject, 0, 1, false);
                        } else {
                            ShowMessage(GMST_sNotifyMessage20);
                            return pTile;
                        }
                    }
                    if (((Apparatus*)pObject)->m_iType == ALEMBIC) {
                        Element* pFound = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_alembic_slot);
                        if (!GetPointer(pFound, *(PropertyKey*)&g_idMenuAlchemy_object)) {
                            WriteIconPath(pObject);
                            Element* pParent = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_alembic_slot);
                            Element* pImage = pParent->CreateImage(UI_RegisterID("Alembic"), pcBuffer, false);
                            pImage->SetProperty(UI_PROPERTY_CLICK, (int)UI_AlchemySlotClick, 0x20);
                            pImage->SetProperty(UI_PROPERTY_HELP, (int)UI_AlchemyObjectEvent, 0x20);
                            pImage->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                            SetTileType(pTile, ALCHEMY_TILE);
                            pTile->SetElement(pImage);
                            PLAYER->m_apLastUsedApparatus[ALEMBIC] = pObject;
                            GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pObject, 0, 1, false);
                        } else {
                            ShowMessage(GMST_sNotifyMessage21);
                            return pTile;
                        }
                    }
                    if (((Apparatus*)pObject)->m_iType == CALCINATOR) {
                        Element* pFound = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_calcinator_slot);
                        if (!GetPointer(pFound, *(PropertyKey*)&g_idMenuAlchemy_object)) {
                            WriteIconPath(pObject);
                            Element* pParent = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_calcinator_slot);
                            Element* pImage = pParent->CreateImage(UI_RegisterID("Calcinator"), pcBuffer, false);
                            pImage->SetProperty(UI_PROPERTY_CLICK, (int)UI_AlchemySlotClick, 0x20);
                            pImage->SetProperty(UI_PROPERTY_HELP, (int)UI_AlchemyObjectEvent, 0x20);
                            pImage->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                            SetTileType(pTile, ALCHEMY_TILE);
                            pTile->SetElement(pImage);
                            PLAYER->m_apLastUsedApparatus[CALCINATOR] = pObject;
                            GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pObject, 0, 1, false);
                        } else {
                            ShowMessage(GMST_sNotifyMessage22);
                            return pTile;
                        }
                    }
                    if (((Apparatus*)pObject)->m_iType == RETORT) {
                        Element* pFound = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_retort_slot);
                        if (!GetPointer(pFound, *(PropertyKey*)&g_idMenuAlchemy_object)) {
                            WriteIconPath(pTile->GetItem());
                            Element* pParent = pAlchemy->FindChild((unsigned short)g_idMenuAlchemy_retort_slot);
                            Element* pImage = pParent->CreateImage(UI_RegisterID("Retort"), pcBuffer, false);
                            pImage->SetProperty(UI_PROPERTY_CLICK, (int)UI_AlchemySlotClick, 0x20);
                            pImage->SetProperty(UI_PROPERTY_HELP, (int)UI_AlchemyObjectEvent, 0x20);
                            pImage->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_object, (int)pObject, 8);
                            pParent->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                            SetTileType(pTile, ALCHEMY_TILE);
                            pTile->SetElement(pImage);
                            PLAYER->m_apLastUsedApparatus[RETORT] = pObject;
                            GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pObject, 0, 1, false);
                        } else {
                            ShowMessage(GMST_sNotifyMessage23);
                            return pTile;
                        }
                    }
                }
                Element* pIcon = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
                if (pIcon) delete pIcon;
                pAlchemy->PerformLayout(1);
                return pTile;
            }

            int iIcons = GetInt(pMenu, *(PropertyKey*)&g_idMenuAlchemy_number_icons);
            GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pTile->GetItem(), pTile->GetItemData(), pTile->GetCount(), true);
            SetTileType(pTile, ALCHEMY_TILE);
            InventoryTile* pListed;
            if (pTile->GetUnknown14() && (pListed = g_pWorldController->m_pInventoryData->AddTile(pTile)) != 0 && pListed != pTile) {
                Element* pElement = pListed->GetElement();
                Element* pAlchemy = UI_FindMenu(g_idMenuAlchemy);
                if (pAlchemy && pElement) {
                    pAlchemy->TimingUpdate();
                    Element* pCount = pElement->FindChild((unsigned short)g_idMenuAlchemy_count);
                    if (pCount) {
                        sprintf(pcBuffer, g_szFormatInt775D8C, pListed->GetCount());
                        pCount->SetText(pcBuffer);
                    } else {
                        sprintf(pcBuffer, "%i", pListed->GetCount());
                        pCount = pElement->CreateLabel((unsigned short)g_idMenuAlchemy_count, pcBuffer, false, false);
                        pCount->m_fAbsolutePositionAlignY = pCount->m_fAbsolutePositionAlignX = 0.6f;
                        SetInherited(pCount, UI_PROPERTY_CLICK);
                        SetInherited(pCount, UI_PROPERTY_HELP);
                        SetInherited(pCount, (unsigned short)g_idMenuAlchemy_thing);
                        SetInherited(pCount, (unsigned short)g_idMenuAlchemy_extra);
                        SetInherited(pCount, (unsigned short)g_idMenuAlchemy_object);
                        SetInherited(pCount, (unsigned short)g_idMenuAlchemy_count);
                        pCount->SetPaletteColour(UI_PROPERTY_COUNT_COLOR);
                    }
                    pAlchemy->PerformLayout(1);
                }
                UI_AlchemyAddIngredient((int)pTile->GetItem(), pElement);
            } else {
                WriteIconPath(pObject);
                Element* pBorder = pSlot->CreateImage(UI_PROPERTY_NULL, "Textures\\menu_icon_none.tga", false);
                pBorder->SetAutoWidth(true);
                pBorder->SetAutoHeight(true);
                SetPointer(pSlot, (unsigned short)g_idMenuAlchemy_object, pTile->GetItem());
                SetPointer(pSlot, (unsigned short)g_idMenuAlchemy_extra, pTile->GetItemData());
                pSlot->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                SetPointer(pBorder, (unsigned short)g_idMenuAlchemy_object, pTile->GetItem());
                pBorder->SetProperty(UI_PROPERTY_CLICK, (int)UI_AlchemySlotClick, 0x20);
                pBorder->SetProperty(UI_PROPERTY_HELP, (int)UI_AlchemyObjectEvent, 0x20);
                SetPointer(pBorder, (unsigned short)g_idMenuAlchemy_extra, pTile->GetItemData());
                SetInt(pBorder, UI_PROPERTY_BORDER, 0);
                SetInt(pBorder, UI_PROPERTY_WIDTH, 56);
                SetInt(pBorder, UI_PROPERTY_HEIGHT, 56);
                pBorder->SetProperty((unsigned short)g_idMenuAlchemy_thing, (int)pTile, 8);
                SetTileType(pTile, ALCHEMY_TILE);
                pTile->SetElement(pBorder);
                Element* pImage = pBorder->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
                SetInt(pImage, UI_PROPERTY_BORDER, 8);
                SetInt(pImage, UI_PROPERTY_WIDTH, 40);
                SetInt(pImage, UI_PROPERTY_HEIGHT, 40);
                SetInherited(pImage, UI_PROPERTY_CLICK);
                SetInherited(pImage, UI_PROPERTY_HELP);
                SetInherited(pImage, (unsigned short)g_idMenuAlchemy_thing);
                SetInherited(pImage, (unsigned short)g_idMenuAlchemy_extra);
                SetInherited(pImage, (unsigned short)g_idMenuAlchemy_object);
                SetInherited(pImage, (unsigned short)g_idMenuAlchemy_count);
                if (pTile->GetCount() > 1) {
                    sprintf(pcBuffer, "%i", pTile->GetCount());
                    Element* pCount = pImage->CreateLabel((unsigned short)g_idMenuAlchemy_count, pcBuffer, false, false);
                    pCount->m_fAbsolutePositionAlignY = pCount->m_fAbsolutePositionAlignX = 0.7f;
                    SetInherited(pCount, UI_PROPERTY_CLICK);
                    SetInherited(pCount, UI_PROPERTY_HELP);
                    SetInherited(pCount, (unsigned short)g_idMenuAlchemy_thing);
                    SetInherited(pCount, (unsigned short)g_idMenuAlchemy_extra);
                    SetInherited(pCount, (unsigned short)g_idMenuAlchemy_object);
                    SetInherited(pCount, (unsigned short)g_idMenuAlchemy_count);
                    pCount->SetPaletteColour(UI_PROPERTY_COUNT_COLOR);
                }
                UI_AlchemyAddIngredient((int)pTile->GetItem(), pBorder);
                iIcons++;
            }
            Element* pIcon = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
            if (pIcon) delete pIcon;
            pMenu->SetProperty((unsigned short)g_idMenuAlchemy_number_icons, iIcons, 1);
            pMenu->PerformLayout(1);
            UI_RefreshAlchemyMenu();
            return pTile;
        }
    }
    return 0;
}
