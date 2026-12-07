// Actor: the base object shared by NPCs, creatures and containers (MWSE
// layout). It derives from SceneObject (object.h), whose destructor
// (0x004f0140) the Actor destructor chains to.
#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include <game/object.h>
#include <game/iterated_list.h>

class ItemData;

// An item and its instance data, as equipped or held in an inventory.
struct EquipmentStack {
    EquipmentStack() {
        m_pObject = 0;
        m_pItemData = 0;
    }
    ~EquipmentStack() {
        m_pObject = 0;
        m_pItemData = 0;
    }
    BaseObject* m_pObject;    // +0x00
    ItemData* m_pItemData;    // +0x04
};

enum ClothingSlot {
    CLOTHING_SLOT_PANTS = 0,
    CLOTHING_SLOT_SHOES = 1,
    CLOTHING_SLOT_SHIRT = 2,
    CLOTHING_SLOT_BELT = 3,
    CLOTHING_SLOT_ROBE = 4,
    CLOTHING_SLOT_RIGHT_GLOVE = 5,
    CLOTHING_SLOT_LEFT_GLOVE = 6,
    CLOTHING_SLOT_SKIRT = 7,
    CLOTHING_SLOT_RING = 8,
    CLOTHING_SLOT_AMULET = 9
};

// A count of one object in an inventory, and the instances' data.
struct ItemStack {
    int m_iCount;                 // +0x00: negative for restocking merchant items
    BaseObject* m_pObject;        // +0x04
    void* m_pVariables;           // +0x08: an array of ItemData*
};

class MobileActor;
class Reference;

class TES3File;

class Inventory {
public:
    float CalculateContainedWeight();                // 0x0049a080
    void CopyFrom(const Inventory* pFrom);           // 0x0049a000: working name
    bool Save(TES3File* pFile, int iUnused);         // 0x004998e0: working name
    ItemStack* FindItemStack(BaseObject* pObject);   // 0x0049a6c0
    void FUN_0049a190(MobileActor* pMobile);         // 0x0049a190
    void FUN_0049a2b0();                             // 0x0049a2b0: working name
    void FUN_0049a4c0(Reference* pReference);        // 0x0049a4c0

    // Bit 0: the stacks point at their objects; while it is clear (just
    // loaded) m_pObject holds the object's id instead.

    unsigned int m_uiFlags;       // +0x00
    IteratedList m_kItemStacks;   // +0x04
    void* m_pInternalLight;       // +0x18
};
MW_ASSERT_SIZE(Inventory, 0x1C);

class MobileActor;

class Actor : public SceneObject {
public:
    Actor();                                                             // 0x00494b50
    virtual ~Actor();                                                    // 0x00494be0
    void FUN_00494c70(Actor* pBase, int i);                             // takes on the base record's data
    // Actor flag bit 3. Working name.
    bool GetCloneShared() { return (m_uiActorFlags >> 3) & 1; }
    virtual void VirtualSlot148();
    virtual Actor* GetBaseActor();                                       // 0x14C: working name
    // Without a mobile the stacks are simply dropped.
    void UnequipAllItems(MobileActor* pMobile);                          // 0x00496680
    EquipmentStack* UnequipItem(BaseObject* pObject, bool bDeleteStack, MobileActor* pMobile,
                                bool bUpdateGUI, ItemData* pItemData);   // 0x00496710
    EquipmentStack* GetEquippedItemExact(BaseObject* pObject, ItemData* pItemData);   // 0x00496d90
    bool IsItemDataEquipped(ItemData* pItemData);   // 0x00496d50
    EquipmentStack* GetEquippedItem(BaseObject* pObject);                // 0x00496dd0
    EquipmentStack* GetEquippedClothingBySlot(int iSlot);                // 0x00496e00
    EquipmentStack* GetEquippedArmorBySlot(int iSlot);                   // 0x00496e60
    EquipmentStack* GetEquippedWeapon();                                 // 0x00496eb0: also probes and lockpicks

    unsigned int m_uiActorFlags;    // +0x34
    int m_iCloneCount;              // +0x38
    Inventory m_kInventory;         // +0x3C
    IteratedList m_kEquipment;      // +0x58: EquipmentStack*
};
MW_ASSERT_OFFSET(Actor, m_kInventory, 0x3C);
MW_ASSERT_OFFSET(Actor, m_kEquipment, 0x58);

#endif // GAME_ACTOR_H
