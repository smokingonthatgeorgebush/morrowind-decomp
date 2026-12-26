// MobileObject and MobileProjectile: making the box they collide as.
#include <game/bounding_volume.h>
#include <game/collision_group.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/reference.h>
#include <ni/NiPoint3.h>

// Working names.
void ShowBoundingBox(NiNode* pNode, bool bShow);        // 0x0048ded0
void SetFlagRecursive(NiNode* pNode, int iValue);       // 0x00405600
int CollideMobileObject(void* pRecord);                 // 0x0055f300

// The unit axes and (1, 1, 1).
extern const NiPoint3 g_kUnitX;         // 0x007de690
extern const NiPoint3 g_kHeadingAxis;   // 0x007de6a4: y
extern const NiPoint3 g_kVfxUpAxis;     // 0x007de6c0: z
extern const NiPoint3 g_kUnitAll;       // 0x007de6e0

#define MIN_BOUND_RADIUS 0.01f   // below it the node's bound is out of date

struct NiBound {
    NiPoint3 m_kCentre;   // +0x00
    float m_fRadius;      // +0x0C
};

static inline PhysicalObject* GetPhysicalObject(Reference* pReference) { return (PhysicalObject*)pReference->m_pBaseObject; }

static inline void ShowBox(NiNode* pNode, bool bShow) { ShowBoundingBox(pNode, bShow); }

static inline float GetBoundRadius(NiNode* pNode) { return ((NiBound*)pNode->GetWorldBound())->m_fRadius; }

// Gives a box along the axes its place and half its size.
static inline void SetBox(NiBoxBV* pBox, const NiPoint3& kCentre, float fSizeX, float fSizeY, float fSizeZ) {
    pBox->m_kCentre = kCentre;
    pBox->m_akAxes[0] = g_kUnitX;
    pBox->m_akAxes[1] = g_kHeadingAxis;
    pBox->m_akAxes[2] = g_kVfxUpAxis;
    pBox->SetExtent(0, fSizeX);
    pBox->SetExtent(1, fSizeY);
    pBox->SetExtent(2, fSizeZ);
}

// Has the node tell the object what it runs into.
static inline void WatchCollisions(MobileObject* pMobile, NiNode* pNode) {
    ShowBox(AsNode(pNode), g_pDataHandler->m_bShowActorDrawBounds);
    ((NodeCollision*)pNode)->m_pfnCollideCallback = CollideMobileObject;
    ((NodeCollision*)pNode)->m_pCollideUserData = pMobile;
}

// The box takes the base object's size, or the size of the model for a side that
// has none, and stands on the object's origin. A model with a volume keeps it.
void MobileObject::SetupCollision() {   // 0x0055fa20
    if (!m_pReference) return;
    NiNode* pNode = m_pReference->m_spSceneNode;
    if (!pNode) return;
    m_uiActorFlags &= ~MOBILE_FLAG_USES_UNION_BV;
    NiPoint3 kMin;
    PhysicalObject* pObject = (PhysicalObject*)m_pReference->m_pBaseObject;
    pObject->GetBoundingBoxMin(&kMin);
    NiPoint3 kMax;
    GetPhysicalObject(m_pReference)->GetBoundingBoxMax(&kMax);
    float fSizeX = kMax.x - kMin.x;
    float fSizeY = kMax.y - kMin.y;
    float fSizeZ = kMax.z - kMin.z;
    float fRadius = GetBoundRadius(pNode);
    if (fRadius < MIN_BOUND_RADIUS) {
        pNode->Update(0.0f, false, true);
        fRadius = GetBoundRadius(pNode);
    }
    if (fSizeX <= 0.0f) fSizeX = fRadius;
    if (fSizeY <= 0.0f) fSizeY = fRadius;
    if (fSizeZ <= 0.0f) fSizeZ = fRadius;
    m_afBoundSize[0] = fSizeX;
    m_afBoundSize[1] = fSizeY;
    m_fHeight = fSizeZ;
    NodeCollision* pCollision = (NodeCollision*)pNode;
    NiBoundingVolume* pVolume = pCollision->m_pModelVolume;
    if (!pVolume) {
        m_uiActorFlags &= ~MOBILE_FLAG_USES_UNION_BV;
        NiPoint3 kCentre;
        kCentre = NiPoint3::ZERO;
        fSizeX *= 0.5f;
        fSizeY *= 0.5f;
        fSizeZ *= 0.5f;
        kCentre.z += fSizeZ;
        kCentre.z += kMin.z;
        NiBoxBV* pBox = new NiBoxBV(g_kUnitAll, NiPoint3::ZERO, g_kUnitX, g_kHeadingAxis, g_kVfxUpAxis);
        SetBox(pBox, kCentre, fSizeX, fSizeY, fSizeZ);
        SetFlagRecursive(pNode, 0);
        pCollision->SetModelVolume(pBox);
    }
    WatchCollisions(this, pNode);
    if (!m_pCollisionGroup) {
        m_pCollisionGroup = new CollisionGroup;
        m_pCollisionGroup->AddCollider(pNode, -1, 1);
    } else {
        ResetCollisionGroup();
    }
}

// The same but for one thing: a projectile's box is not lifted by where the
// object's own begins.
void MobileProjectile::SetupCollision() {   // 0x00572670
    if (!m_pReference) return;
    NiNode* pNode = m_pReference->m_spSceneNode;
    m_uiActorFlags &= ~MOBILE_FLAG_USES_UNION_BV;
    NiPoint3 kMin;
    PhysicalObject* pObject = (PhysicalObject*)m_pReference->m_pBaseObject;
    pObject->GetBoundingBoxMin(&kMin);
    NiPoint3 kMax;
    GetPhysicalObject(m_pReference)->GetBoundingBoxMax(&kMax);
    float fSizeX = kMax.x - kMin.x;
    float fSizeY = kMax.y - kMin.y;
    float fSizeZ = kMax.z - kMin.z;
    if (GetBoundRadius(pNode) < MIN_BOUND_RADIUS) pNode->Update(0.0f, false, true);
    float fRadius = GetBoundRadius(pNode);
    if (fSizeX <= 0.0f) fSizeX = fRadius;
    if (fSizeY <= 0.0f) fSizeY = fRadius;
    if (fSizeZ <= 0.0f) fSizeZ = fRadius;
    m_afBoundSize[0] = fSizeX;
    m_afBoundSize[1] = fSizeY;
    m_fHeight = fSizeZ;
    NodeCollision* pCollision = (NodeCollision*)pNode;
    NiBoundingVolume* pVolume = pCollision->m_pModelVolume;
    if (!pVolume) {
        NiPoint3 kCentre;
        kCentre = NiPoint3::ZERO;
        fSizeX *= 0.5f;
        fSizeY *= 0.5f;
        fSizeZ *= 0.5f;
        kCentre.z += fSizeZ;
        NiBoxBV* pBox = new NiBoxBV(g_kUnitAll, NiPoint3::ZERO, g_kUnitX, g_kHeadingAxis, g_kVfxUpAxis);
        SetBox(pBox, kCentre, fSizeX, fSizeY, fSizeZ);
        SetFlagRecursive(pNode, 0);
        pCollision->SetModelVolume(pBox);
    }
    WatchCollisions(this, pNode);
    if (!m_pCollisionGroup) {
        m_pCollisionGroup = new CollisionGroup;
        m_pCollisionGroup->AddCollider(pNode, -1, 1);
    } else {
        ResetCollisionGroup();
    }
}
