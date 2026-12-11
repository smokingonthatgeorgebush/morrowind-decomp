// MobileActor: moving somewhere else outright.
#include <game/mobile.h>
#include <game/reference.h>

void MobileActor::Teleport(NiPoint3 kPosition, float fDegrees, Cell* pCell, bool bUnknown) {
    MobileObject::SetPosition((float*)&kPosition);
    SetCell(pCell);
    SetFacing(fDegrees * 0.017453292f);
    if (m_pReference->m_spSceneNode) HandleMovementCollision(bUnknown);
}
