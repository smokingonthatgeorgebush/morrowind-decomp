// Clamps a point to a rectangle; true if it was already inside, otherwise the clamped
// point is kept only when bKeep is set.
#include <game/ui.h>

bool __stdcall UI_ClampPoint(int* piX, int* piY, int iMinX, int iMaxX, int iMinY, int iMaxY, bool bKeep) {
    int iOldX = *piX;
    int iOldY = *piY;
    if (*piX < iMinX) *piX = iMinX;
    if (*piX > iMaxX) *piX = iMaxX;
    if (*piY < iMinY) *piY = iMinY;
    if (*piY > iMaxY) *piY = iMaxY;
    if (iOldX == *piX && iOldY == *piY) return true;
    if (!bKeep) {
        *piX = iOldX;
        *piY = iOldY;
    }
    return false;
}
