// Unequipping everything.
#include <mw/common.h>

struct EquipmentStack {
    ~EquipmentStack() {
        m_pObject = 0;
        m_pItemData = 0;
    }
    void* m_pObject;     // +0x00
    void* m_pItemData;   // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    EquipmentStack* m_pData;   // +0x08
};
class EquipmentList {
public:
    ListNode* FUN_0047e710();   // first
    void FUN_0047e6a0(EquipmentStack* pData);   // remove by data
    char m_pad00[4];
    unsigned int m_uiCount;     // +0x04
};

class Actor {
public:
    void UnequipAllItems(int bUpdate);
    void FUN_00496710(void* pObject, int iUnknown1, int bUpdate, int iUnknown2, void* pItemData);   // unequip one item
    char m_pad00[0x58];
    EquipmentList m_kEquipment;   // +0x58
};

void Actor::UnequipAllItems(int bUpdate) {
    if (bUpdate) {
        while (m_kEquipment.m_uiCount) {
            EquipmentStack* pStack = m_kEquipment.FUN_0047e710()->m_pData;
            FUN_00496710(pStack->m_pObject, 1, bUpdate, 1, pStack->m_pItemData);
        }
    } else {
        while (m_kEquipment.m_uiCount) {
            EquipmentStack* pStack = m_kEquipment.FUN_0047e710()->m_pData;
            m_kEquipment.FUN_0047e6a0(pStack);
            delete pStack;
        }
    }
}
