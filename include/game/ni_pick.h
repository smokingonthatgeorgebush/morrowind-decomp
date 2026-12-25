// NetImmerse's NiPick: casts a ray into a scene and collects what it hits.
// Names from MWSE's NI::Pick.
#ifndef GAME_NI_PICK_H
#define GAME_NI_PICK_H

#include <mw/common.h>
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>

struct NiPickRecord {
    void* m_pObject;                // +0x00
    void* m_pProxyParent;           // +0x04
    NiPoint3 m_kIntersection;       // +0x08
    float m_fDistance;              // +0x14
    unsigned short m_usTriangle;    // +0x18
    unsigned short m_ausVertices[3];   // +0x1A
    float m_afTexture[2];           // +0x20
    NiPoint3 m_kNormal;             // +0x28
    unsigned int m_uiColor;         // +0x34
};
MW_ASSERT_OFFSET(NiPickRecord, m_kNormal, 0x28);

// A NiTArray of what a pick found.
struct NiPickResults {
    void* m_pVTable;                // +0x00
    NiPickRecord** m_ppBase;        // +0x04
    unsigned int m_uiMaxSize;       // +0x08
    unsigned int m_uiSize;          // +0x0C
    unsigned int m_uiESize;         // +0x10
    unsigned int m_uiGrowBy;        // +0x14
};

struct NiPick {
    enum PickType { FIND_ALL, FIND_FIRST };
    enum SortType { SORT, NO_SORT };
    enum IntersectType { BOUND_INTERSECT, TRIANGLE_INTERSECT };
    enum CoordinateType { MODEL_COORDINATES, WORLD_COORDINATES };

    NiPick();                                                 // 0x006f2df0
    ~NiPick();                                                // 0x006f2ea0
    void ClearResults();                                      // 0x006f2f80: working name
    // Hits further away than fMaxDistance are left out; 0 means no limit.
    bool PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDirection, bool bAppend, float fMaxDistance);   // 0x006f3050

    PickType m_ePickType;               // +0x00
    SortType m_eSortType;               // +0x04
    IntersectType m_eIntersectType;     // +0x08
    CoordinateType m_eCoordinateType;   // +0x0C
    bool m_bFrontOnly;                  // +0x10
    bool m_bObserveAppCullFlag;         // +0x11
    bool m_bUnknown12;                  // +0x12
    NiPointer<NiAVObject> m_spRoot;     // +0x14
    NiPickResults m_kResults;           // +0x18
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
