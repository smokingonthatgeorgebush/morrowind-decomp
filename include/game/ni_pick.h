// NetImmerse's NiPick: casts a ray into a scene and collects what it hits.
// Names from MWSE's NI::Pick.
#ifndef GAME_NI_PICK_H
#define GAME_NI_PICK_H

#include <mw/common.h>

struct NiPick {
    enum PickType { FIND_ALL, FIND_FIRST };
    enum SortType { SORT, NO_SORT };
    enum IntersectType { BOUND_INTERSECT, TRIANGLE_INTERSECT };
    enum CoordinateType { MODEL_COORDINATES, WORLD_COORDINATES };

    PickType m_ePickType;               // +0x00
    SortType m_eSortType;               // +0x04
    IntersectType m_eIntersectType;     // +0x08
    CoordinateType m_eCoordinateType;   // +0x0C
    bool m_bFrontOnly;                  // +0x10
    bool m_bObserveAppCullFlag;         // +0x11
    bool m_bUnknown12;                  // +0x12
    void* m_pRoot;                      // +0x14
    char m_acResults[0x18];             // +0x18: an array of pick records
    void* m_pLastAddedRecord;           // +0x30
    bool m_bReturnTexture;              // +0x34
    bool m_bReturnNormal;               // +0x35
    bool m_bReturnSmoothNormal;         // +0x36
    bool m_bReturnColor;                // +0x37
};
MW_ASSERT_OFFSET(NiPick, m_pLastAddedRecord, 0x30);
MW_ASSERT_SIZE(NiPick, 0x38);

// The one the simulation casts with. Working name.
extern NiPick g_kMobPick;   // 0x007d12e8

#endif // GAME_NI_PICK_H
