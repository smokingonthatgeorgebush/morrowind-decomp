// Removing mobiles from the mob manager and unequipping everything.
#include <mw/common.h>

#define MW_VSLOT(n) virtual void V##n();
class MobileObject {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27)
    virtual void V28(int iUnknown);   // vtable +0x70
    MW_VSLOT(29)
    virtual void V30(int iUnknown);   // vtable +0x78
};
class TypeTag {
public:
    int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
class ObjectBase {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};
class NiNode;
class Reference {
public:
    MobileObject* FUN_004e5750();   // the attached mobile object
    char m_pad00[0x10];
    NiNode* m_pSceneNode;          // +0x10
    char m_pad14[0x28 - 0x14];
    ObjectBase* m_pBaseObject;     // +0x28
};
class ProcessManager {
public:
    void FUN_0056f040(Reference* pReference);   // stop processing an actor
};
class CollisionGroup {
public:
    void FUN_006fd5a0(NiNode* pNode);   // remove a collider
};
class CriticalSection {
public:
    void FUN_00693f00(const char* pcOwner);   // enter
    void FUN_00693f10();                       // leave
};

class MobManager {
public:
    void RemoveMob(Reference* pReference);
    CollisionGroup* m_pCollisionGroup;   // +0x00
    char m_pad04[0x24 - 4];
    ProcessManager* m_pProcessManager;   // +0x24
    char m_pad28[0x68 - 0x28];
    CriticalSection m_kCriticalSection;  // +0x68
};

// NOT MATCHING YET (0x005637f0): the reference and the mobile object are in
// swapped registers (edi/esi).
void MobManager::RemoveMob(Reference* pReference) {
    if (pReference) {
        MobileObject* pMobile = pReference->FUN_004e5750();
        if (pMobile) {
            pMobile->V28(0);
            switch (pReference->m_pBaseObject->m_kType.FUN_004ee8b0()) {
            case 0x41455243:   // CREA
            case 0x5F43504E:   // NPC_
                m_pProcessManager->FUN_0056f040(pReference);
                break;
            }
            m_kCriticalSection.FUN_00693f00("MobManager::RemoveMob");
            if (m_pCollisionGroup && pReference->m_pSceneNode) m_pCollisionGroup->FUN_006fd5a0(pReference->m_pSceneNode);
            m_kCriticalSection.FUN_00693f10();
            pMobile->V30(1);
        }
    }
}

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
