// TES3::ItemData: per-stack data of an item (owner, condition, script state).
#ifndef GAME_ITEM_DATA_H
#define GAME_ITEM_DATA_H

#include <mw/common.h>

class ScriptVariables {
public:
    ~ScriptVariables();   // 0x004fd380
};

class ItemData {
public:
    ItemData();
    ~ItemData();

    int m_iCount;                    // +0x00
    void* m_pOwner;                  // +0x04
    void* m_pRequirement;            // +0x08
    int m_iUnknown0C;                // +0x0C
    float m_fCondition;              // +0x10
    void* m_pScript;                 // +0x14
    ScriptVariables* m_pVariables;   // +0x18
};
MW_ASSERT_OFFSET(ItemData, m_fCondition, 0x10);
MW_ASSERT_SIZE(ItemData, 0x1C);

#endif // GAME_ITEM_DATA_H
