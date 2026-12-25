// A rotation as a quaternion (NetImmerse's NiQuaternion; only what the game
// files need). Working names.
#ifndef GAME_QUATERNION_H
#define GAME_QUATERNION_H

#include <game/ni_matrix.h>
#include <ni/NiPoint3.h>

struct Quaternion {
    Quaternion* FromAngleAxis(float fAngle, const NiPoint3& kAxis);    // 0x006fb5d0
    void ToRotation(NiMatrix3& kMatrix);                               // 0x006fbef0

    float m_fW, m_fX, m_fY, m_fZ;
};

extern const NiPoint3 g_kVfxUpAxis;     // 0x007de6c0: (0, 0, 1)

#endif // GAME_QUATERNION_H
