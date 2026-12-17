// Alchemy menu: putting the selected object into an apparatus slot.
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/inventory_data.h>

void UI_SelectInventoryTile(InventoryTile* pTile, int iA, Element* pElement);   // 0x005cbae0
void UI_AlchemyPlaceItem(int iA, int iB, int iC, Element* pSlot);            // 0x0059ac20

extern UI_ID g_idMenuAlchemy;                   // 0x007d225c
extern UI_ID g_idMenuAlchemy_calcinator_slot;   // 0x007d2298
extern UI_ID g_idMenuAlchemy_mortar_slot;       // 0x007d221c
extern UI_ID g_idMenuAlchemy_retort_slot;       // 0x007d2314
extern UI_ID g_idMenuAlchemy_alembic_slot;      // 0x007d2270
extern UI_ID g_idMenuAlchemy_ingredient_one;   // 0x007d22f0
extern UI_ID g_idMenuAlchemy_ingredient_two;   // 0x007d22f2
extern UI_ID g_idMenuAlchemy_ingredient_three;   // 0x007d22c0
extern UI_ID g_idMenuAlchemy_ingredient_four;   // 0x007d2292

bool UI_AlchemyCalcinatorSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_calcinator_slot);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, 1, pSlot);
    }
    return true;
}

bool UI_AlchemyMortarSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_mortar_slot);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, 1, pSlot);
    }
    return true;
}

bool UI_AlchemyRetortSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_retort_slot);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, 1, pSlot);
    }
    return true;
}

bool UI_AlchemyAlembicSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_alembic_slot);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile) {
        UI_SelectInventoryTile(pTile, 1, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, 1, pSlot);
    }
    return true;
}


bool UI_AlchemyIngredientOneSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    int iCount = UI_GetInventorySelectCount();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_ingredient_one);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile && pSlot) {
        UI_SelectInventoryTile(pTile, iCount, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, iCount, pSlot);
        return true;
    }
    return false;
}

bool UI_AlchemyIngredientTwoSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    int iCount = UI_GetInventorySelectCount();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_ingredient_two);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile && pSlot) {
        UI_SelectInventoryTile(pTile, iCount, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, iCount, pSlot);
        return true;
    }
    return false;
}

bool UI_AlchemyIngredientThreeSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    int iCount = UI_GetInventorySelectCount();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_ingredient_three);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile && pSlot) {
        UI_SelectInventoryTile(pTile, iCount, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, iCount, pSlot);
        return true;
    }
    return false;
}

bool UI_AlchemyIngredientFourSlot() {
    BaseObject* pObject = (BaseObject*)UI_GetInventorySelectObject();
    int iCount = UI_GetInventorySelectCount();
    Element* pSlot = UI_FindMenu(g_idMenuAlchemy)->FindChild(g_idMenuAlchemy_ingredient_four);
    InventoryTile* pTile = g_pWorldController->m_pInventoryData->FindTileForItem(pObject, 0, 2);
    if (pTile && pSlot) {
        UI_SelectInventoryTile(pTile, iCount, pTile->m_pElement);
        UI_AlchemyPlaceItem(1, 0, iCount, pSlot);
        return true;
    }
    return false;
}
