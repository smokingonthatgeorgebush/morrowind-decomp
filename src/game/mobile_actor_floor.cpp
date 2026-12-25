// TES3::MobileActor: judging what is under it.
#include <float.h>
#include <game/actor.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/water_controller.h>
#include <game/world_controller.h>

// Whether a surface with this normal is flat enough to walk on. Working name.
bool IsWalkableSlope(const NiPoint3* pNormal);   // 0x005539b0
// What HasFloorAt found below the actor. Working name.
extern NiPick g_kFloorPick;                      // 0x007cfbf0

// MobileActor::GetCell, which the original inlines here.
static inline Cell* FindCell(MobileActor* pActor) {
    ReferenceList* pList = pActor->m_pReference->GetOwningCollection();
    Cell* pCell = 0;
    if (pList) pCell = pList->m_pCell;
    if (!pCell && pActor == g_pWorldController->GetMobilePlayer()) pCell = g_pDataHandler->GetCurrentCell();
    return pCell;
}

static inline bool IsInWater(MobileActor* pActor) {
    return FindCell(pActor) && (pActor->GetCell()->m_uiCellFlags & 2)
        && pActor->m_pReference->m_kPosition.z < GetCurrentWaterLevel();
}

// Looks for a walkable surface among the hits. One under water is no use to an
// actor that cannot swim, nor one deeper than a quarter of its height to an
// actor that walks, unless it is after someone who is in the water.
bool MobileActor::FoundUsableFloor() {   // 0x0052d420
    float fHighest = -FLT_MAX;
    for (unsigned int ui = 0; ui < g_kFloorPick.m_kResults.m_uiSize; ui++) {
        NiPickRecord* pHit = g_kFloorPick.m_kResults.m_ppBase[ui];
        bool bUsable = true;
        if (pHit && IsWalkableSlope(&pHit->m_kNormal)) {
            if (IsUnderWaterLevel(&pHit->m_kIntersection)) {
                if (!((Actor*)m_pReference->m_pBaseObject)->CanSwim()) bUsable = false;
                if (((Actor*)m_pReference->m_pBaseObject)->CanWalk() && !IsAboveWaterSurface(this)) {
                    MobileActor* pTarget = m_kActionData.m_pTarget;
                    if (pTarget && !IsInWater(pTarget)) {
                        float fDepth = GetCurrentWaterLevel() - pHit->m_kIntersection.z;
                        if (fDepth > m_fHeight * 0.25f) bUsable = false;
                    }
                }
            }
            if (pHit->m_kIntersection.z > fHighest && bUsable) fHighest = pHit->m_kIntersection.z;
        }
    }
    return fHighest > -FLT_MAX;
}
