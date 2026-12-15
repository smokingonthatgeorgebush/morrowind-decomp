// A plain three-float vector as the game's own math code uses it (MWSE
// TES3::Vector3). Working type: only the operators seen so far.
#ifndef GAME_VECTOR3_H
#define GAME_VECTOR3_H

struct Vector3 {
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08

    void Set(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    Vector3* Negate(Vector3* pResult) const;    // 0x005625c0: working name
    int operator==(const Vector3& kOther) const;   // 0x00442270: returns a full int
    float Normalize();                              // 0x00553b00: returns the old length; zero vector when it is tiny
    Vector3* Divide(Vector3* pResult, float fDivisor) const;   // 0x00659de0: working name
    Vector3& operator+=(const Vector3& kOther);   // 0x005625e0
};

// A plane: unit normal and distance (working name and members).
struct Plane {
    Vector3 m_kNormal;   // +0x00
    float m_fDistance;   // +0x0C

    // 2 behind the plane, 1 in front of it, 0 on it. Working name.
    int ClassifyPoint(const Vector3* pPoint) const;   // 0x00553ba0
};

// A triangle index list (working name and members).
struct TriangleList {
    char m_pad00[0x10];
    unsigned short* m_pusIndices;   // +0x10
    unsigned short m_usCount;       // +0x14: number of indices, three per triangle

    void FlipWinding();             // 0x00659e10: swaps the first two indices of each triangle
};

// Packed vectors (working names).
struct SignedByte3 {
    signed char x;
    signed char y;
    signed char z;
};
struct Short3 {
    short x;
    short y;
    short z;
};

// Unpacks components scaled by 1/127 (working name).
void UnpackByteVector(Vector3* pResult, SignedByte3 kPacked);    // 0x004ce680

#endif // GAME_VECTOR3_H
