// TES3::PhysicalObject: the owners an item was stolen from.
#include <string.h>
#include <ni/NiPoint3.h>
#include <game/iterated_list.h>
#include <game/object.h>
#include <game/util.h>

NiPoint3* PhysicalObject::GetBoundingBoxMin(NiPoint3* pResult) {
    NiPoint3* pBox = (NiPoint3*)m_pBoundingBox;
    if (!pBox) *pResult = NiPoint3::ZERO;
    else *pResult = *pBox;
    return pResult;
}

NiPoint3* PhysicalObject::GetBoundingBoxMax(NiPoint3* pResult) {
    NiPoint3* pBox = (NiPoint3*)m_pBoundingBox;
    if (!pBox) *pResult = NiPoint3::ZERO;
    else *pResult = pBox[1];
    return pResult;
}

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

// Keeps the old string when the id is unchanged.
void PhysicalObject::SetID(const char* pcID) {
    if (m_pcObjectID && pcID && !_stricmp(m_pcObjectID, pcID)) return;
    TES3_SetStringSlot(&m_pcObjectID, pcID);
}
