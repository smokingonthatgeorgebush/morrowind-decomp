// CollisionResolver: which side of a door a point is on.
#include <math.h>
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/point3.h>
#include <game/point_argument.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <ni/NiNode.h>

#define PI 3.1415927f
#define HINGE_DISTANCE 10.0f   // how near to the model's origin a hinge is

extern const NiPoint3 g_kUnitX;         // 0x007de690
extern const NiPoint3 g_kHeadingAxis;   // 0x007de6a4: the direction of heading 0. Working name.

static inline float GetLength2D(const NiPoint3& kPoint) {
    return (float)sqrt(kPoint.x * kPoint.x + kPoint.y * kPoint.y);
}

static inline void Unitize(NiPoint3& kPoint) {
    float fLength = kPoint.Length();
    if (fLength > 0.000001f) {
        float fInverse = 1.0f / fLength;
        kPoint.x *= fInverse;
        kPoint.y *= fInverse;
        kPoint.z *= fInverse;
    } else {
        kPoint.x = 0.0f;
        kPoint.y = 0.0f;
        kPoint.z = 0.0f;
    }
}

// The angle of a direction, from 0 to 2 pi. The sign is that of y, found from
// the signs of x * y and of the cosine.
static inline float GetAngle(const NiPoint3& kDirection) {
    float fCosine = g_kUnitX.x * kDirection.x + g_kUnitX.y * kDirection.y + g_kUnitX.z * kDirection.z;
    float fAngle = (float)acos(fCosine);
    if (kDirection.y * kDirection.x >= 0.0f) {
        if (fCosine < 0.0f) fAngle = -fAngle;
    } else {
        if (fCosine >= 0.0f) fAngle = -fAngle;
    }
    if (fAngle < 0.0f) fAngle += 2.0f * PI;
    return fAngle;
}

// The hinge is the corner of the bounding box at the model's origin, and the
// door runs from there to the other one. A door with its origin elsewhere is
// taken to run towards the side the point is on.
// NOT MATCHING YET (0x00551df0): right size, frame and calls. What is left is
// which operand the FPU loads first in three places: y * y in GetLength2D (the
// original loads y once and duplicates it), the dot product in GetAngle (the
// constant first) and the scaling in Unitize (the inverse first).
bool CollisionResolver::IsInFrontOfDoor(Reference* pDoor, Vector3 kPoint, NiPoint3* pNormal) {   // 0x00551df0
    Point3 kMin;
    pDoor->GetBoundingBoxMin(&kMin);
    Point3 kMax;
    pDoor->GetBoundingBoxMax(&kMax);
    Point3 kDirection;
    kDirection = g_kHeadingAxis;
    kMax.z = 0.0f;
    kMin.z = 0.0f;
    NiMatrix3 kRotation;
    if (GetLength2D(kMax) < HINGE_DISTANCE) {
        Point3 kEdge(kMin.x - kMax.x, kMin.y - kMax.y, 0.0f);
        kDirection = kEdge;
    } else if (GetLength2D(kMin) < HINGE_DISTANCE) {
        Point3 kEdge(kMax.x - kMin.x, kMax.y - kMin.y, 0.0f);
        kDirection = kEdge;
    } else {
        const NiPoint3& kPosition = NODE_TRANSFORM(pDoor->m_spSceneNode)->GetLocalPosition();
        Point3 kToPoint(kPoint.x - kPosition.x, kPoint.y - kPosition.y, kPoint.z - kPosition.z);
        kToPoint.z = 0.0f;
        Unitize(kToPoint);
        kRotation.FromEulerAnglesXYZ(0.0f, 0.0f, pDoor->m_kOrientation.z);
        kRotation = kRotation.Inverse();
        kToPoint = kRotation * kToPoint;
        Unitize(kToPoint);
        float fAngle = GetAngle(kToPoint);
        if (fAngle < 1.25f * PI && fAngle > 0.25f * PI) {
            Point3 kEdge(kMin.x - kMax.x, kMin.y - kMax.y, kMin.z - kMax.z);
            kDirection = kEdge;
        } else {
            Point3 kEdge(kMax.x - kMin.x, kMax.y - kMin.y, kMax.z - kMin.z);
            kDirection = kEdge;
        }
    }
    kDirection.z = 0.0f;
    kRotation.FromEulerAnglesXYZ(0.0f, 0.0f, 0.5f * PI);
    kDirection = kRotation * kDirection;
    Unitize(kDirection);
    if (pNormal) {
        *pNormal = kDirection;
        kRotation.FromEulerAnglesXYZ(0.0f, 0.0f, pDoor->m_kOrientation.z);
        *pNormal = kRotation * *pNormal;
    }
    kRotation = NODE_TRANSFORM(pDoor->m_spSceneNode)->GetLocalRotation();
    CopyPoint(&kDirection, &(NiPoint3&)(kRotation * kDirection));
    ((Vector3&)kDirection).Normalize();
    Plane kPlane(kDirection, NODE_TRANSFORM(pDoor->m_spSceneNode)->GetLocalPosition());
    return kPlane.ClassifyPoint(&kPoint) == 1;
}
