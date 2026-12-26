// MobileObject: running into the surface of the water.
#include <math.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/point3.h>
#include <game/point_argument.h>
#include <game/pointer_assign.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/vector3.h>
#include <game/water_controller.h>
#include <ni/NiNode.h>

#define CELL_FLAG_HAS_WATER 2
#define COLLISION_TYPE_WATER 3

extern const float g_fWaterStep;   // 0x007b1e14: 8. Working name.

static inline const NiPoint3& GetNodeVelocity(NiNode* pNode) {
    return pNode->m_pkVelocities ? *(const NiPoint3*)pNode->m_pkVelocities : NiPoint3::ZERO;
}

// As Vector3::GetLength, with the sum in another order. Working name.
static inline float GetPointLength(const NiPoint3& kPoint) {
    return (float)sqrt(kPoint.z * kPoint.z + kPoint.y * kPoint.y + kPoint.x * kPoint.x);
}

static inline float GetDistance(const NiPoint3& kOffset) { return (float)((const Vector3&)kOffset).GetLength(); }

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

static inline void Scale(NiPoint3& kPoint, float fScale) {
    kPoint.x *= fScale;
    kPoint.y *= fScale;
    kPoint.z *= fScale;
}

// Walks along the way of the next step, and collides wherever that is under water.
void MobileObject::CollideWithWater(float fDeltaTime) {   // 0x00560be0
    if (!(g_pDataHandler->GetCurrentCell()->m_uiCellFlags & CELL_FLAG_HAS_WATER)) return;
    float fWaterLevel = GetCurrentWaterLevel();
    NiNode* pNode = m_pReference->m_spSceneNode;
    Point3 kStart;
    kStart = m_pReference->m_kPosition;
    Point3 kEnd;
    {
        const NiPoint3& kVelocity = GetNodeVelocity(pNode);
        Point3 kWay(kVelocity.x * fDeltaTime, kVelocity.y * fDeltaTime, kVelocity.z * fDeltaTime);
        kEnd.Set(kStart.x + kWay.x, kWay.y + kStart.y, kWay.z + kStart.z);
    }
    Point3 kStep(kEnd.x - kStart.x, kEnd.y - kStart.y, kEnd.z - kStart.z);
    Point3 kPosition;
    kPosition = kStart;
    float fLength = GetPointLength(kStep);
    int iSteps = FloatToInt(fLength / g_fWaterStep) + 2;
    Unitize(kStep);
    Scale(kStep, g_fWaterStep);
    for (int i = 0; i < iSteps; i++) {
        if (fWaterLevel >= kPosition.z) {
            Collision kCollision;
            kCollision.m_bValid = true;
            kCollision.m_ucCollisionType = COLLISION_TYPE_WATER;
            kCollision.m_pColliderRef = 0;
            Point3 kLeft(kEnd.x - kPosition.x, kEnd.y - kPosition.y, kEnd.z - kPosition.z);
            kCollision.m_fTime = GetDistance(kLeft) / fLength * fDeltaTime;
            if (kCollision.m_fTime < 0.0f) kCollision.m_fTime = 0.0f;
            kCollision.m_kPoint = kPosition;
            kCollision.m_kObjectPosition = kPosition;
            kCollision.m_kVelocity = GetNodeVelocity(pNode);
            Vector3 kNormal;   // facing the object
            kCollision.SetNormal(*(NiPoint3*)((Vector3&)kStep).Negate(&kNormal));
            AssignPointer(kCollision.m_spColliderRoot, 0);
            HandleCollision(&kCollision);
        }
        (Vector3&)kPosition += (Vector3&)kStep;
        if (i == iSteps - 2) CopyPoint(&kPosition, &kEnd);
    }
}
