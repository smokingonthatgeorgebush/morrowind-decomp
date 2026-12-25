// MobileObject: the box it collides as.
#include <float.h>
#include <game/bounding_volume.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/point3.h>
#include <ni/NiNode.h>

static inline void GetSide(Point3& kSide, const NiPoint3& kCentre, const NiPoint3& kAxis, float fExtent) {
    Point3 kOffset(kAxis.x * fExtent, kAxis.y * fExtent, kAxis.z * fExtent);
    Point3 kPosition(kCentre.x + kOffset.x, kCentre.y + kOffset.y, kCentre.z + kOffset.z);
    kSide = kPosition;
}

static inline void GetOppositeSide(Point3& kSide, const NiPoint3& kCentre, const NiPoint3& kAxis, float fExtent) {
    Point3 kOffset(kAxis.x * fExtent, kAxis.y * fExtent, kAxis.z * fExtent);
    Point3 kPosition(kCentre.x - kOffset.x, kCentre.y - kOffset.y, kCentre.z - kOffset.z);
    kSide = kPosition;
}

// The middle of the side of the object's box that is nearest to a point, both
// seen from above. kCentre is where the box is taken to be. Working name.
Point3 MobileObject::GetNearestBoxSide(const NiPoint3& kCentre, const NiPoint3& kPoint) {   // 0x00561a40
    NiBoxBV* pBox = GetBoxBV(this);
    Point3 akSides[4];
    GetSide(akSides[0], kCentre, pBox->m_akAxes[0], pBox->m_afExtents[0]);
    GetOppositeSide(akSides[1], kCentre, pBox->m_akAxes[0], pBox->m_afExtents[0]);
    GetSide(akSides[2], kCentre, pBox->m_akAxes[1], pBox->m_afExtents[1]);
    GetOppositeSide(akSides[3], kCentre, pBox->m_akAxes[1], pBox->m_afExtents[1]);
    akSides[0].z = akSides[1].z = akSides[2].z = akSides[3].z = 0.0f;
    Point3 kFrom;
    kFrom = kPoint;
    kFrom.z = 0.0f;
    float fNearest = FLT_MAX;
    int iNearest = 0;
    for (int i = 0; i < 4; i++) {
        Point3 kApart(kFrom.x - akSides[i].x, kFrom.y - akSides[i].y, kFrom.z - akSides[i].z);
        float fDistance = kApart.Length();
        if (fDistance < fNearest) {
            fNearest = fDistance;
            iNearest = i;
        }
    }
    return akSides[iNearest];
}
