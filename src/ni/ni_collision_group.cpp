// NetImmerse collision groups.
#include <ni/NiCollisionGroup.h>

extern "C" void __stdcall FUN_006fd480(NiAVObject* pCollider, NiCollisionGroup* pGroup,
                                      int iUnknown1, int iUnknown2);

void NiCollisionGroup::AddCollider(NiAVObject* pCollider, int iUnknown1, int iUnknown2) {
    FUN_006fd480(pCollider, this, iUnknown1, iUnknown2);
}

