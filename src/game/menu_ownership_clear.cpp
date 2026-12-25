// Dropping an actor's ownership of items in the current cell's containers when
// a trade closes. Function names are working names.
#include <game/actor.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/object_type.h>

// A container's view as used here: only the slot it calls.
class OwnedContainer {
public:
#define UNUSED8(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3(); \
    virtual void a##4(); virtual void a##5(); virtual void a##6(); virtual void a##7();
    UNUSED8(A) UNUSED8(B) UNUSED8(C) UNUSED8(D) UNUSED8(E) UNUSED8(F) UNUSED8(G) UNUSED8(H) UNUSED8(I) UNUSED8(J) UNUSED8(K)
    virtual void SetInstanceOwnership(Reference* pReference, int iUnknown);   // slot 0x160: working name
};

class CollectionNext {
public:
    Reference* GetNext();                           // 0x006b6890
};

static inline ReferenceList* UI_CellList(int i) {
    switch (i) {
    case 1:
        return g_pDataHandler->GetCurrentCell()->GetTemporaryRefs();
    case 0:
        return &g_pDataHandler->GetCurrentCell()->m_kPersistentRefs;
    }
    return 0;
}

void InventoryData::ClearCellOwnership(void* pActor) {   // 0x00633c50
    Reference* pReference = 0;
    for (int i = 0; i < 2; i++) {
        ReferenceList* pList = UI_CellList(i);
        if (pList) pReference = pList->GetHead();
        while (pReference) {
            if (pReference->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE && !pReference->GetDeleted()) {
                ItemData* pItemData = pReference->GetAttachedItemData();
                PhysicalObject* pObject = pReference->m_pBaseObject;
                if (pObject && pObject->m_kObjectType.Get() == OBJECT_TYPE_CONTAINER && pItemData && pItemData->m_pOwner
                    && pItemData->m_pOwner == ((NPCInstance*)pActor)->m_pNPC) {
                    ((OwnedContainer*)pObject)->SetInstanceOwnership(pReference, 1);
                }
            }
            pReference = ((CollectionNext*)pReference)->GetNext();
        }
    }
}
