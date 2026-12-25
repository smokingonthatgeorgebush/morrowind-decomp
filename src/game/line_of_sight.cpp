// Whether anything solid is between two points.
#include <math.h>
#include <game/ai_position.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/ni_pick.h>
#include <game/vector3.h>
#include <ni/NiNode.h>

extern NiPick g_kFloorPick;        // 0x007cfbf0
extern float g_fSightLength;       // 0x007de9d4: working names; the length of the line being tested
extern float g_fSightLengthInverse;   // 0x007de9d8

// Whether something below the node blocks the line. Working name.
bool IsLineBlocked(NiNode* pNode, const NiPoint3* pFrom, const NiPoint3* pLine, float fLength);   // 0x0053b190

struct Line3 : public Vector3 {
    Line3() {}
    Line3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    double Len() const { return sqrt(x * x + y * y + z * z); }
};

static inline bool IsLineBlockedInCell(Cell* pCell, const Vector3* pFrom, const Vector3* pLine, float fLength) {
    NiNode* pStatics = pCell->GetOrCreateStaticObjectsRoot();
    if (IsLineBlocked(pStatics, (const NiPoint3*)pFrom, (const NiPoint3*)pLine, fLength)) return true;
    NiNode* pObjects = pCell->GetOrCreatePickObjectsRoot();
    if (IsLineBlocked(pObjects, (const NiPoint3*)pFrom, (const NiPoint3*)pLine, fLength)) return true;
    return false;
}

static inline void ResetPick(NiPick& kPick) {
    kPick.m_ePickType = NiPick::FIND_ALL;
    kPick.m_eSortType = NiPick::SORT;
    kPick.m_bObserveAppCullFlag = true;
    kPick.ClearResults();
    kPick.m_spRoot = 0;
}

// NOT MATCHING YET (0x0053b200): all 567 bytes but 3: the outer loop counter
// is spilled at [esp+0x48], the original has it at [esp+0x4c]. Tried: loop
// shapes and counter scopes, the cell test as a function, a macro and in
// place, other ways to build the points and the line, other pick resets.
// The heights are those of the eyes above each point. Nothing further away
// than the view distance is seen.
bool CanSee(const NiPoint3* pFrom, float fFromHeight, const NiPoint3* pTo, float fToHeight) {   // 0x0053b200
    Vector3 kFrom = *pFrom;
    kFrom.z = kFrom.z + fFromHeight + 5.0f;
    NiPoint3 kTo = *pTo;
    kTo.z = kTo.z + fToHeight + 5.0f;
    Vector3 kHit = NiPoint3::ZERO;
    g_kFloorPick.m_ePickType = NiPick::FIND_FIRST;
    g_kFloorPick.m_eSortType = NiPick::NO_SORT;
    g_kFloorPick.m_eIntersectType = NiPick::TRIANGLE_INTERSECT;
    Line3 kLine(kTo.x - kFrom.x, kTo.y - kFrom.y, kTo.z - kFrom.z);
    float fLength;
    double dLength = fLength = (float)kLine.Len();
    g_fSightLength = (float)dLength;
    g_fSightLengthInverse = (float)(dLength / dLength);
    if (dLength > g_pGame->m_fRenderDistance) return false;
    bool bBlocked;
    if (g_pDataHandler->m_pCurrentInteriorCell) {
        bBlocked = IsLineBlockedInCell(g_pDataHandler->m_pCurrentInteriorCell, (Vector3*)&kFrom, &kLine, fLength);
    } else {
        bBlocked = g_pDataHandler->IsLineBlockedByLand((Vector3*)&kFrom, (Vector3*)&kTo, (Vector3*)&kHit, 128.0f);
        if (!bBlocked) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    Cell* pCell = g_pDataHandler->m_apExteriorCellData[i * 3 + j]->m_pCell;
                    if (pCell) {
                        bBlocked = IsLineBlockedInCell(pCell, (Vector3*)&kFrom, &kLine, fLength);
                        if (bBlocked) goto done;
                    }
                }
            }
        }
    }
done:
    ResetPick(g_kFloorPick);
    return !bBlocked;
}
