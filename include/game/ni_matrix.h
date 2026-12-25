#ifndef GAME_NI_MATRIX_H
#define GAME_NI_MATRIX_H

#include <ni/NiPoint3.h>

// NetImmerse's NiMatrix3 (only what the game files need).
class NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& kMat);
    // The linker folded it with the copy constructor.
    NiMatrix3& operator=(const NiMatrix3& kMat);
    void MakeXRotation(float fAngle);           // 0x006e7d20
    void MakeYRotation(float fAngle);           // 0x006e7d60: working name
    void MakeZRotation(float fAngle);           // 0x006e7da0: working name
    void MakeRotation(float fAngle, float fX, float fY, float fZ);   // 0x006e7de0: about an axis; working name
    void FromEulerAnglesXYZ(float fX, float fY, float fZ);   // 0x006e8d60
    NiMatrix3 Inverse() const;                  // 0x006e83e0: all zero when there is none
    void Assign(const NiMatrix3& kMat);         // 0x006e93d0: working name
    NiMatrix3 operator*(const NiMatrix3& kMat) const;
    NiPoint3 operator*(const NiPoint3& kPoint) const;   // 0x006e8230
    // operator* with the result passed explicitly, for callers that hand it
    // straight back.
    NiMatrix3* Multiply(NiMatrix3* pResult, const NiMatrix3& kMat) const;   // 0x006e80a0
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiRow][uiCol]; }
    float m_pEntry[3][3];
};

extern const NiMatrix3 g_kIdentityMatrix;   // 0x007de664: working name
extern NiMatrix3 g_kDefaultOrientation;     // 0x007de63c: working name

#endif // GAME_NI_MATRIX_H
