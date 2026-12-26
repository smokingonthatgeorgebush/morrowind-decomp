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
    // A new stack for the same item and data (MWSE canonicalCopy).
    static EquipmentStack* CanonicalCopy(EquipmentStack* pStack);   // 0x00465420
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

// The instance data of a stack's items (an NiTArray of ItemData*).
struct ItemDataArray {
    ItemDataArray(unsigned int uiMaxSize = 1, unsigned int uiGrowBy = 1) {
        m_uiMaxSize = uiMaxSize;
        m_uiGrowBy = uiGrowBy;
        m_uiSize = 0;
        m_uiFilled = 0;
        m_pData = (ItemData**)operator new(uiMaxSize * sizeof(ItemData*));
    }
    virtual ~ItemDataArray();     // +0x00: 0x004974a0 deletes
    ItemData** m_pData;           // +0x04
    unsigned int m_uiMaxSize;     // +0x08
    unsigned int m_uiSize;        // +0x0C
    unsigned int m_uiFilled;      // +0x10
    unsigned int m_uiGrowBy;      // +0x14

    void SetSize(unsigned int uiSize) {   // 0x0047c5a0
        if (uiSize == m_uiMaxSize) return;
        if (uiSize < m_uiSize) {
            for (unsigned int i = uiSize; i < m_uiSize; i++) {
                if (m_pData[i]) {
                    m_pData[i] = 0;
                    m_uiFilled--;
                }
            }
            m_uiSize = uiSize;
        }
        ItemData** ppOld = m_pData;
        m_uiMaxSize = uiSize;
        m_pData = (ItemData**)operator new(m_uiMaxSize * sizeof(ItemData*));
        for (unsigned int j = 0; j < m_uiSize; j++) m_pData[j] = ppOld[j];
        operator delete(ppOld);
    }

    unsigned int SetAtGrow(unsigned int uiIndex, ItemData* const& rpItemData) {   // 0x004cf0b0
        if (uiIndex >= m_uiMaxSize) SetSize(uiIndex + m_uiGrowBy);
        SetAt(uiIndex, rpItemData);
        return uiIndex;
    }

    // NiTArray::AddFirstEmpty, for an element that may be null.
    void AddFirstEmpty(ItemData* const& rpItemData) {
        if (rpItemData) {
            for (unsigned int i = 0; i < m_uiSize; i++) {
                if (!m_pData[i]) {
                    m_pData[i] = rpItemData;
                    m_uiFilled++;
                    return;
                }
            }
            SetAtGrow(m_uiSize, rpItemData);
        }
    }

    // NiTArray::RemoveAtAndFill's shape: hands the element back and drops a
    // trailing slot. Working name.
    ItemData* Take(unsigned int uiIndex) {
        ItemData* pItemData = 0;
        if (uiIndex < m_uiSize) {
            pItemData = m_pData[uiIndex];
            m_pData[uiIndex] = 0;
            if (pItemData) m_uiFilled--;
            if (uiIndex == m_uiSize - 1) m_uiSize--;
        }
        return pItemData;
    }

    // NiTArray::RemoveAtAndFill: the last element fills the hole. Working name.
    void RemoveAndFill(unsigned int uiIndex) {
        if (uiIndex < m_uiSize) {
            m_uiSize--;
            ItemData* pItemData = m_pData[uiIndex];
            m_pData[uiIndex] = m_pData[m_uiSize];
            m_pData[m_uiSize] = 0;
            if (pItemData) m_uiFilled--;
        }
    }

    // The same, handing the removed element back.
    ItemData* TakeAndFill(unsigned int uiIndex) {
        if (uiIndex >= m_uiSize) return 0;
        m_uiSize--;
        ItemData* pItemData = m_pData[uiIndex];
        m_pData[uiIndex] = m_pData[m_uiSize];
        m_pData[m_uiSize] = 0;
        if (pItemData) m_uiFilled--;
        return pItemData;
    }

    void SetAt(unsigned int uiIndex, ItemData* const& rpItemData) {   // 0x004975d0
        if (uiIndex < m_uiMaxSize) {
            if (uiIndex >= m_uiSize) {
                m_uiSize = uiIndex + 1;
                if (rpItemData) m_uiFilled++;
            } else {
                if (rpItemData) {
                    if (!m_pData[uiIndex]) m_uiFilled++;
                } else {
                    if (m_pData[uiIndex]) m_uiFilled--;
                }
            }
            m_pData[uiIndex] = rpItemData;
        }
    }

    // NiTArray::RemoveAt, without shrinking.
    void RemoveAt(unsigned int uiIndex) {
        if (uiIndex < m_uiMaxSize) {
            if (uiIndex >= m_uiSize) {
                m_uiSize = uiIndex + 1;
            } else if (m_pData[uiIndex]) {
                m_uiFilled--;
            }
            m_pData[uiIndex] = 0;
        }
    }
};

// A count of one object in an inventory, and the instances' data.
struct ItemStack {
    int m_iCount;                 // +0x00: negative for restocking merchant items
    BaseObject* m_pObject;        // +0x04
    ItemDataArray* m_pVariables;  // +0x08
};

class MobileActor;
class Reference;

class TES3File;

class Apparatus;
class Weapon;

class Inventory {
public:
    Inventory();                                     // 0x00497a20
    ~Inventory();                                    // 0x00497a50
    // Working names.
    void RemoveAllStacks() {
        while (m_kItemStacks.m_uiCount) {
            RemoveStack((m_ucFlags & 1) ? (ItemStack*)m_kItemStacks.GetFirst()->m_pData
                                        : (ItemStack*)m_kItemStacks.GetFirst()->m_pData,
                        true);
        }
    }
    void Clear();                                    // 0x00497ad0
    void RemoveStack(ItemStack* pStack, bool bDelete);   // 0x00499040
    void AddStack(ItemStack* pStack);                // 0x00498900
    void AddItem(MobileActor* pMobile, BaseObject* pObject, int iCount, bool bUnknown, ItemData** ppItemData);   // 0x00498530
    // The item gets fresh item data holding the condition. Working name.
    void AddItemWithCondition(MobileActor* pMobile, int iCondition, BaseObject* pObject);   // 0x0049aae0
    void RemoveAll();                                // 0x00497b90: working name
    void Sort();                                     // 0x0049a0f0
    signed char CompareStacks(ItemStack* pFirst, ItemStack* pSecond);   // 0x0049a880: working name
    void DestroyAllItemData();                       // 0x0049b870: working name
    int GetIndexOf(BaseObject* pObject);             // 0x00497b10: -1 if absent
    ItemData* GetItemData(BaseObject* pObject, int iIndex);   // 0x004997a0
    bool Contains(BaseObject* pObject);              // 0x0049a680
    int CountItemDataByCondition(int iCondition);    // 0x0049a9b0
    int CountSoulGems();                             // 0x0049aa10
    // Puts the dying victim's soul in an empty gem big enough for it. Working name.
    bool TrapSoul(MobileActor* pVictim);             // 0x0049ac30
    ItemStack* FindStackByCondition(int iCondition);     // 0x0049aa80
    void RemoveItemByCondition(MobileActor* pMobile, int iCondition);   // 0x0049ab60
    void RemoveItemData(MobileActor* pMobile, BaseObject* pObject, ItemData* pItemData);   // 0x00499170
    // Takes one away and hands back its item data, if any. Working name.
    ItemData* RemoveItem(MobileActor* pMobile, BaseObject* pObject, unsigned int uiIndex);   // 0x00499370
    // Takes iCount away, or the one holding pItemData; returns the count taken. Working name.
    int RemoveItemCount(MobileActor* pMobile, BaseObject* pObject, ItemData* pItemData, int iCount,
                        bool bDeleteItemData);       // 0x00499550
    // Adds what a placed reference stands for. Working name.
    ItemData* AddItemByReference(MobileActor* pMobile, Reference* pReference, int* piCount);   // 0x00497bc0
    // Lights the best carried light, if the actor has no light effect. Working name.
    void UpdateInternalLight(MobileActor* pMobile);  // 0x0049b670
    ItemStack* FindBestAmmo(Weapon* pWeapon);        // 0x0049b570
    void UpdateContentFlags();                       // 0x0049b600
    Apparatus* FindBestApparatus(int iType);         // 0x0049b770
    float CalculateContainedWeight();                // 0x0049a080
    void CopyFrom(const Inventory* pFrom);           // 0x0049a000: working name
    bool Save(TES3File* pFile, int iUnused);         // 0x004998e0: working name
    ItemStack* FindItemStack(BaseObject* pObject);   // 0x0049a6c0
    // Replaces every leveled item stack with items picked from the list.
    void ResolveLeveledLists(MobileActor* pMobile);   // 0x0049a190
    // Adds without item data. Working name.
    int AddItemCount(MobileActor* pMobile, BaseObject* pObject, int iCount, int iUnknown);   // 0x00497cd0
    // Deletes one instance's data from its stack.
    void DeleteItemData(BaseObject* pObject, ItemData* pItemData);   // 0x004997f0
    void FUN_0049a2b0();                             // 0x0049a2b0: working name
    void FUN_0049a4c0(Reference* pReference);        // 0x0049a4c0

    bool GetFlagBit(int iBit) { return ((unsigned int)(signed char)m_ucFlags >> iBit) & 1; }

    // Bit 0: the stacks point at their objects; while it is clear (just
    // loaded) m_pObject holds the object's id instead.

    unsigned char m_ucFlags;      // +0x00 (MWSE: unsigned int)
    char m_pad01[3];
    IteratedList m_kItemStacks;   // +0x04
    void* m_pInternalLight;       // +0x18
};
MW_ASSERT_SIZE(Inventory, 0x1C);

class MobileActor;

class Actor : public SceneObject {
public:
    Actor();                                                             // 0x00494b50
    virtual ~Actor();                                                    // 0x00494be0
    void CopyFromBaseActor(Actor* pBase, int i);                             // takes on the base record's data
    // Actor flag bit 3. Working name.
    bool GetCloneShared() { return (m_uiActorFlags >> 3) & 1; }
    virtual Actor* GetBaseActor();                                       // 0x14C: working name
    virtual void AddItem(BaseObject* pItem, int iCount, int iUnknown);   // 0x150: working name
    virtual int GetBaseBarterGold();                                     // 0x154: working name
    virtual void VirtualSlot158();
    virtual void InitializeReference(Reference* pReference);             // 0x15C: working name
    virtual void OnCloseInventory(Reference* pReference, int iUnknown);   // 0x160 (MWSE onCloseInventory)
    virtual bool IsGuard();                                              // 0x164: NPCs only
    // Creature's answers come from its record flags; NPCs swim and walk.
    virtual bool CanSwim();                                              // 0x168: working name
    virtual bool CanWalk();                                              // 0x16C: working name
    virtual bool CanFly();                                               // 0x170: working name
    virtual bool IsOrganic();                                            // 0x174 (MWSE isOrganic)
    virtual void* GetAIPackageConfig();                                  // 0x178: working name
    // MWSE setAIPackage. The config pointer is passed as an int: with a pointer
    // parameter Script::executeScriptOpCode no longer matches.
    virtual void SetAIPackage(int iConfig, Reference* pReference);   // 0x17C
    // Working name.
    void EquipItem(BaseObject* pObject, ItemData* pItemData, EquipmentStack** ppStack, MobileActor* pMobile);   // 0x004958b0
    // Without a mobile the stacks are simply dropped.
    void UnequipAllItems(MobileActor* pMobile);                          // 0x00496680
    // Gives a placed base actor its own instance; null if it shares the base.
    Actor* CreateInstance(Reference* pReference);                        // 0x00496ff0: working name
    // Adds to the inventory, with the actor's mobile if it has one; returns the count.
    int AddToInventory(BaseObject* pObject, int iCount, int iUnknown);   // 0x004957f0: working name
    // While loading, an equipment entry holds its item's position in the
    // inventory; drops that position and shifts the later ones. Working name.
    void RemoveEquipmentIndex(int iIndex);                               // 0x00495630
    EquipmentStack* UnequipItem(BaseObject* pObject, bool bDeleteStack, MobileActor* pMobile,
                                bool bUpdateGUI, ItemData* pItemData);   // 0x00496710
    EquipmentStack* GetEquippedItemExact(BaseObject* pObject, ItemData* pItemData);   // 0x00496d90
    bool IsItemDataEquipped(ItemData* pItemData);   // 0x00496d50
    EquipmentStack* GetEquippedItem(BaseObject* pObject);                // 0x00496dd0
    EquipmentStack* GetEquippedClothingBySlot(int iSlot);                // 0x00496e00
    EquipmentStack* GetEquippedArmorBySlot(int iSlot);                   // 0x00496e60
    Inventory* GetInventory() { return &m_kInventory; }                  // 0x0050f620 out of line
    EquipmentStack* GetEquippedWeapon();                                 // 0x00496eb0: also probes and lockpicks
    EquipmentStack* GetEquippedAmmo();                                   // 0x00496f00
    EquipmentStack* GetEquippedLight();                                  // 0x00496f40
    // Unequips it first, then takes one from the inventory. Working name.
    void RemoveOneItem(BaseObject* pObject);                             // 0x004965d0

    unsigned int m_uiActorFlags;    // +0x34
    int m_iCloneCount;              // +0x38
    Inventory m_kInventory;         // +0x3C
    IteratedList m_kEquipment;      // +0x58: EquipmentStack*
};
MW_ASSERT_OFFSET(Actor, m_kInventory, 0x3C);
MW_ASSERT_OFFSET(Actor, m_kEquipment, 0x58);

// Working names.
int FindItemDataIndex(ItemDataArray* pArray, ItemData* pItemData);   // 0x00497b60
void RemoveItemDataFromStack(ItemStack* pStack, ItemData* pItemData, bool bDelete);   // 0x0049b7f0
bool IsSoulGem(BaseObject* pObject);                                 // 0x0049abe0

#endif // GAME_ACTOR_H
