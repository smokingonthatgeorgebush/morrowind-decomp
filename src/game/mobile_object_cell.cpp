// MobileObject: the exterior cell it is in.
#include <game/mobile.h>

void MobileObject::GetCellCoordinates(int* piX, int* piY) {
    *piX = m_sCellX;
    *piY = m_sCellY;
}
