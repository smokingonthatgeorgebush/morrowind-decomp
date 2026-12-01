// TES3::PhysicalObject: the owners an item was stolen from.
#include <game/iterated_list.h>
#include <game/object.h>

bool PhysicalObject::GetStolenFlag(BaseObject* pOwner) {
    IteratedList* pList = GetStolenList();
    if (pList && pList->FUN_0047e780(pOwner)) return true;
    return false;
}

void PhysicalObject::AddStolenFlag(BaseObject* pOwner) {
    IteratedList* pList = GetStolenList();
    if (pList && !FUN_0049a7d0(this)) pList->FUN_0047e460(pOwner);
}

void PhysicalObject::RemoveStolenFlag(BaseObject* pOwner) {
    IteratedList* pList = GetStolenList();
    if (pList) pList->RemoveData(pOwner);
}
