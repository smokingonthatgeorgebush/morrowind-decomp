// NiPoint3: a point or vector of three floats.
//
// Note: declaring the static ZERO member shifts VC6's numbering of a file's
// compiler-generated initialisers (_$E...), so headers that only pass
// NiPoint3 by reference forward-declare it instead of including this.
#ifndef NI_POINT3_H
#define NI_POINT3_H

class NiPoint3 {
public:
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) {   // 0x004057e0 (out of line)
        x = fX;
        y = fY;
        z = fZ;
    }

    NiPoint3& operator=(const NiPoint3& kPt) {   // 0x0040a7e0 (out of line)
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    // Out-of-line helpers; the originals compute into a caller-supplied
    // result object (VC6's explicit constructor-call form).
    NiPoint3& Add(NiPoint3& kResult, const NiPoint3& kPt) const;        // 0x00438820
    NiPoint3 operator+(const NiPoint3& kPt) const;                      // 0x00438820 (the same function)
    NiPoint3& Subtract(NiPoint3& kResult, const NiPoint3& kPt) const;   // 0x00438850
    NiPoint3& Multiply(NiPoint3& kResult, float f) const;               // 0x004521a0
    NiPoint3& Cross(NiPoint3& kResult, const NiPoint3& kPt) const;      // 0x00438db0
    float operator*(const NiPoint3& kPt) const;                         // 0x00438880 dot
    float Length() const;                                               // 0x00438d80

    static const NiPoint3 ZERO;   // 0x007de6cc
};

#endif // NI_POINT3_H
