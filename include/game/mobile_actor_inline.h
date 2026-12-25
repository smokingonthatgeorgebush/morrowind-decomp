// MobileActor functions as some callers inline them. The functions themselves
// are in the .cpp files, where the other callers find them.
#ifndef GAME_MOBILE_ACTOR_INLINE_H
#define GAME_MOBILE_ACTOR_INLINE_H

#include <game/ai_position.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/water_controller.h>
#include <game/world_controller.h>

// MobileActor::GetCell.
static inline Cell* FindCell(MobileActor* pActor) {
    ReferenceList* pList = pActor->m_pReference->GetOwningCollection();
    Cell* pCell = 0;
    if (pList) pCell = pList->m_pCell;
    if (!pCell && pActor == g_pWorldController->GetMobilePlayer()) pCell = g_pDataHandler->GetCurrentCell();
    return pCell;
}

// MobileActor::CanSwimAt.
static inline bool CanSwimAtPoint(MobileActor* pActor, const NiPoint3* pPoint) {
    bool bResult = true;
    float fLevel = GetCurrentWaterLevel();
    float fLandHeight = 0.0f;
    float fTop = pActor->GetHeight() * 0.75f + pPoint->z;
    if (!g_pDataHandler->m_pCurrentInteriorCell && IsSwimmingDepthAt(pActor, pPoint)) {
        g_pDataHandler->GetLandHeightAtPosition(pPoint, &fLandHeight);
        if (fLandHeight > fLevel) bResult = false;
    }
    if (bResult && fTop > fLevel) bResult = false;
    return bResult;
}

#endif // GAME_MOBILE_ACTOR_INLINE_H
