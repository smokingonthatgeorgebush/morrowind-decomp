// NiPoint3 arithmetic. The original NetImmerse TU computes into a
// caller-supplied result object; VC6 reproduces the direct writes with the
// explicit constructor-call form below.
#include <math.h>

#include <ni/NiPoint3.h>

NiPoint3& NiPoint3::Add(NiPoint3& kResult, const NiPoint3& kPt) const {
    kResult.NiPoint3::NiPoint3(x + kPt.x, y + kPt.y, z + kPt.z);
    return kResult;
}

NiPoint3& NiPoint3::Subtract(NiPoint3& kResult, const NiPoint3& kPt) const {
    kResult.NiPoint3::NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z);
    return kResult;
}

NiPoint3& NiPoint3::Multiply(NiPoint3& kResult, float f) const {
    kResult.NiPoint3::NiPoint3(x * f, y * f, z * f);
    return kResult;
}

NiPoint3& NiPoint3::Cross(NiPoint3& kResult, const NiPoint3& kPt) const {
    kResult.NiPoint3::NiPoint3(y * kPt.z - z * kPt.y,
                               z * kPt.x - x * kPt.z,
                               x * kPt.y - y * kPt.x);
    return kResult;
}

float NiPoint3::operator*(const NiPoint3& kPt) const {
    return x * kPt.x + y * kPt.y + z * kPt.z;
}

float NiPoint3::Length() const {
    return (float)sqrt((double)(x * x + y * y + z * z));
}
