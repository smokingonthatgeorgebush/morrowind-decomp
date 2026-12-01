// Inventory tiles, game settings, spell lists and equipment.
#include <stdlib.h>
#include <mw/common.h>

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

