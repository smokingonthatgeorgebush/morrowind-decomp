// The bounding volumes that scene nodes collide as (NiAVObject's model volume,
// which include/ni does not declare yet).
#ifndef GAME_BOUNDING_VOLUME_H
#define GAME_BOUNDING_VOLUME_H

#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

struct NiBoundingVolume {
    void* m_pVTable;             // +0x00
};

struct NiBoxBV : public NiBoundingVolume {
    NiBoxBV(const NiPoint3& kExtents, const NiPoint3& kCentre, const NiPoint3& kAxisX, const NiPoint3& kAxisY, const NiPoint3& kAxisZ);   // 0x00694c10
    void SetExtent(int iAxis, float fExtent) { m_afExtents[iAxis] = fExtent; }

    NiPoint3 m_kCentre;           // +0x04
    NiPoint3 m_akAxes[3];         // +0x10
    float m_afExtents[3];        // +0x34: half the size along each axis
};
MW_ASSERT_SIZE(NiBoxBV, 0x40);

// Several volumes together: a NiTArray of them after the vtable.
struct NiUnionBV : public NiBoundingVolume {
    void* m_pArrayVTable;        // +0x04
    NiBoundingVolume** m_ppVolumes;   // +0x08
    unsigned int m_uiMaxSize;    // +0x0C
    unsigned int m_uiSize;       // +0x10

    NiBoundingVolume* GetAt(unsigned int ui) const { return ui < m_uiSize ? m_ppVolumes[ui] : 0; }
};

// The part of a scene node that says how it collides. Names after MWSE's.
struct NodeCollision {
    // Takes the volume, and makes the world space copy of it.
    void SetModelVolume(NiBoundingVolume* pVolume);   // 0x006eb590

    char m_pad00[0x78];
    NiBoundingVolume* m_pModelVolume;   // +0x78
    NiBoundingVolume* m_pWorldVolume;   // +0x7C
    int (*m_pfnCollideCallback)(void* pRecord);   // +0x80
    void* m_pCollideUserData;           // +0x84
};

// The box of a mobile. Actors that lie down have a union whose second volume is it.
static inline NiBoxBV* GetBoxBV(MobileObject* pMobile) {
    if (pMobile->GetActorBit(8)) {   // MOBILE_FLAG_USES_UNION_BV
        NodeCollision* pNode = (NodeCollision*)(NiNode*)pMobile->m_pReference->m_spSceneNode;
        return (NiBoxBV*)((NiUnionBV*)pNode->m_pModelVolume)->GetAt(1);
    }
    NodeCollision* pNode = (NodeCollision*)(NiNode*)pMobile->m_pReference->m_spSceneNode;
    return (NiBoxBV*)pNode->m_pModelVolume;
}

#endif // GAME_BOUNDING_VOLUME_H
