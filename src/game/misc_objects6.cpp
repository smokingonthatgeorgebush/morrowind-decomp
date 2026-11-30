// Magic-select menu, inventory tiles, game settings, spell lists,
// NonDynamicData::DeleteObject, equipment, projectiles and menu mode.
#include <stdlib.h>
#include <mw/common.h>
#include <game/ui_id.h>

class Element {
public:
    ~Element();
};
extern UI_ID g_idMenuMagicSelect;
Element* FUN_00595370(UI_ID id);   // find a menu

bool MenuMagicSelect_OnCancel(Element* pWidget, int iEvent, int iData0, int iData1, Element* pSource) {
    Element* pMenu = FUN_00595370(g_idMenuMagicSelect);
    if (pMenu && pSource) delete pMenu;
    return true;
}

class InventoryTile {
public:
    void* m_pItem;            // +0x00
    char m_pad04[0x18 - 4];
    unsigned int m_uiFlags;   // +0x18
    char m_pad1C[0x3C - 0x1C];
    int m_iType;              // +0x3C
};

class InventoryData {
public:
    InventoryTile* FindTile(void* pItem);
    char m_pad00[4];
    InventoryTile** m_ppTilesBegin;   // +0x04
    InventoryTile** m_ppTilesEnd;     // +0x08
};

InventoryTile* InventoryData::FindTile(void* pItem) {
    for (InventoryTile** pp = m_ppTilesBegin; pp != m_ppTilesEnd; pp++) {
        if ((*pp)->m_pItem == pItem && ((*pp)->m_uiFlags & 8) && (*pp)->m_iType == 2) return *pp;
    }
    return 0;
}

struct GameSettingInfo {
    const char* m_pcName;
    char m_pad04[0x10];
};
extern GameSettingInfo DAT_00794800[];

class BaseObject {
public:
    virtual ~BaseObject();
    char m_pad04[0x10 - 4];
};

class GameSetting : public BaseObject {
public:
    virtual ~GameSetting();
    char* m_pcValue;   // +0x10
    int m_iIndex;      // +0x14
};

GameSetting::~GameSetting() {
    if (DAT_00794800[m_iIndex].m_pcName[0] == 's' && m_pcValue) free(m_pcValue);
}

class ListNode {
public:
    char m_pad00[8];
    void* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
    void FUN_0047e610(ListNode* pNode);   // remove
};

class SpellList {
public:
    bool ContainsObject(void* pSpell);
    void RemoveByObject(void* pSpell);
    bool m_bHasSpells;   // +0x00
    char m_pad01[3];
    StlList m_kList;     // +0x04
};

bool SpellList::ContainsObject(void* pSpell) {
    if (m_bHasSpells) {
        for (ListNode* p = m_kList.FUN_0047e710(); p; p = m_kList.FUN_0047e720()) {
            if (p->m_pData == pSpell) return true;
        }
    }
    return false;
}

void SpellList::RemoveByObject(void* pSpell) {
    for (ListNode* p = m_kList.FUN_0047e710(); p; p = m_kList.FUN_0047e720()) {
        if (p->m_pData == pSpell) {
            m_kList.FUN_0047e610(p);
            return;
        }
    }
}

#define MW_VSLOT(n) virtual void V##n();
class Object {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4) MW_VSLOT(5) MW_VSLOT(6) MW_VSLOT(7)
    virtual const char* GetObjectID();   // vtable +0x20
    void FUN_004f0fc0(int iUnknown);
};
class StringMap {
public:
    void FUN_00481e10(const char* pcKey);   // remove
};
class ObjectList {
public:
    void FUN_004f19a0(Object* pObject);   // remove
};

class NonDynamicData {
public:
    void DeleteObject(Object* pObject);
    char m_pad0000[0xC];
    ObjectList* m_pObjects;          // +0x000C
    char m_pad0010[0xB268 - 0x10];
    StringMap* m_pObjectsById;       // +0xB268
};

void NonDynamicData::DeleteObject(Object* pObject) {
    if (pObject) {
        m_pObjectsById->FUN_00481e10(pObject->GetObjectID());
        m_pObjects->FUN_004f19a0(pObject);
        pObject->FUN_004f0fc0(0);
    }
}

class EquipmentStack {
public:
    void* m_pObject;     // +0x00
    void* m_pItemData;   // +0x04
};
class Actor {
public:
    EquipmentStack* GetEquippedItemExact(void* pObject, void* pItemData);
    char m_pad00[0x58];
    StlList m_kEquipment;   // +0x58
};

EquipmentStack* Actor::GetEquippedItemExact(void* pObject, void* pItemData) {
    for (ListNode* p = m_kEquipment.FUN_0047e710(); p; p = m_kEquipment.FUN_0047e720()) {
        EquipmentStack* pStack = (EquipmentStack*)p->m_pData;
        if (pStack->m_pObject == pObject && pStack->m_pItemData == pItemData) return pStack;
    }
    return 0;
}

struct CollisionData {
    char m_ac[0x40];
};
class MobileProjectile {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27)
    virtual void V28(int iUnknown);   // vtable +0x70
    bool OnObjectCollision(int iCollision, bool bUnknown);
    void FUN_00573670(CollisionData* pCollision);
    char m_pad04[0x18 - 4];
    CollisionData* m_pCollisions;   // +0x18
    char m_pad1C[0x88 - 0x1C];
    bool m_bExpire;                 // +0x88
};

bool MobileProjectile::OnObjectCollision(int iCollision, bool bUnknown) {
    if (bUnknown) return false;
    FUN_00573670(&m_pCollisions[iCollision]);
    V28(0);
    m_bExpire = true;
    return true;
}

class MenuController {
public:
    char m_pad00[0x3C];
    UI_ID m_idTopMenu;   // +0x3C
};
class WorldController {
public:
    char m_pad000[0xD4];
    bool m_bMenuModeOnRequested;   // +0x0D4
    char m_pad0D5;
    bool m_bMenuMode;              // +0x0D6
    char m_pad0D7[0x2E4 - 0xD7];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;

bool UI_RequestMenuModeOn(UI_ID id) {
    if (!id) id = (UI_ID)0x80B4;
    g_pWorldController->m_pMenuController->m_idTopMenu = id;
    WorldController* pWC = g_pWorldController;
    if (!pWC->m_bMenuMode) {
        pWC->m_bMenuModeOnRequested = true;
        return true;
    }
    return false;
}
