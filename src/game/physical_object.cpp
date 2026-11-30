// TES3::PhysicalObject: the owners an item was stolen from.
#include <game/iterated_list.h>
#include <game/object.h>

void PhysicalObject::AddStolenFlag(BaseObject* pOwner) {
    IteratedList* pList = GetStolenList();
    if (pList && !FUN_0049a7d0(this)) pList->FUN_0047e460(pOwner);
}
