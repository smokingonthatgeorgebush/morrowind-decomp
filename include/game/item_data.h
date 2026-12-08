// TES3::ItemData: per-stack data of an item (owner, condition, script state).
#ifndef GAME_ITEM_DATA_H
#define GAME_ITEM_DATA_H

#include <game/script.h>

class ItemData {
public:
    ItemData();
    ~ItemData();

    int m_iCount;                    // +0x00
    void* m_pOwner;                  // +0x04
    void* m_pRequirement;            // +0x08
    // MWSE's names for the two unions.
    union {
        int m_iCondition;            // durability or uses left
        float m_fTimeLeft;           // lights
    };                               // +0x0C
    union {
        float m_fCharge;             // enchanted items: -1 when unset
        int m_iSoul;                 // soul gems: the trapped creature
    };                               // +0x10
    void* m_pScript;                 // +0x14
    ScriptVariables* m_pVariables;   // +0x18
};
MW_ASSERT_OFFSET(ItemData, m_fCharge, 0x10);
MW_ASSERT_SIZE(ItemData, 0x1C);

class BaseObject;

// Data for a fresh item: full durability, uses, time and charge. Null without
// an object. Working name.
ItemData* CreateItemData(BaseObject* pObject);   // 0x004e7750

// Whether the data holds nothing that sets the item apart from a fresh one,
// optionally ignoring the owner. MWSE's name.
bool IsItemDataStackable(ItemData* pItemData, BaseObject* pObject, bool bIgnoreOwner);   // 0x004e7970

#endif // GAME_ITEM_DATA_H
