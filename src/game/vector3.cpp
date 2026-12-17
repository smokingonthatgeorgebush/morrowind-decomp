#include <game/vector3.h>
#include <string.h>
#include <math.h>

Vector3* Vector3::Negate(Vector3* pResult) const {
    pResult->Set(-x, -y, -z);
    return pResult;
}

Vector3& Vector3::operator+=(const Vector3& kOther) {
    x += kOther.x;
    y += kOther.y;
    z += kOther.z;
    return *this;
}

int Vector3::operator==(const Vector3& kOther) const {
    return x == kOther.x && y == kOther.y && z == kOther.z;
}

float Vector3::Normalize() {
    float fLength = (float)sqrt(x * x + y * y + z * z);
    if (fLength > 0.000001f) {
        float fInverse = 1.0f / fLength;
        x *= fInverse;
        y *= fInverse;
        z *= fInverse;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }
    return fLength;
}

Vector3* Vector3::Divide(Vector3* pResult, float fDivisor) const {
    float fInverse = 1.0f / fDivisor;
    pResult->Set(x * fInverse, y * fInverse, z * fInverse);
    return pResult;
}

int Plane::ClassifyPoint(const Vector3* pPoint) const {
    float fSide = pPoint->x * m_kNormal.x + pPoint->y * m_kNormal.y + pPoint->z * m_kNormal.z - m_fDistance;
    if (fSide < 0.0f) return 2;
    if (fSide > 0.0f) return 1;
    return 0;
}

void TriangleList::FlipWinding() {
    for (int i = 0; i < m_usCount; i += 3) {
        unsigned short usFirst = m_pusIndices[i];
        int iSecond = m_pusIndices[i + 1];
        m_pusIndices[i + 1] = usFirst;
        m_pusIndices[i] = iSecond;
    }
}

void UnpackByteVector(Vector3* pResult, SignedByte3 kPacked) {
    pResult->x = kPacked.x * 0.007874016f;
    pResult->y = kPacked.y * 0.007874016f;
    pResult->z = kPacked.z * 0.007874016f;
}

// NOT MATCHING YET (0x00532170): unpacks three shorts scaled by 1/16384. The
// original sends z through a stack temporary (a 4-byte spill that is moved
// into the result with an integer mov) while x and y are stored straight from
// the FPU stack. Copying through a Vector3 local gets within 5 bytes (the
// order of the last two fstp); locals per component, Set() and a returned
// struct are further off.

// True for an optional minus sign followed by digits only.
int IsIntegerString(const char* pcString) {
    int iLength = strlen(pcString);
    if (iLength != 0) {
        char cFirst = pcString[0];
        if ((cFirst >= '0' && cFirst <= '9') || cFirst == '-') {
            if (iLength != 1 || cFirst != '-') {
                for (int i = 1; i < iLength; i++) {
                    char c = pcString[i];
                    if (c < '0' || c > '9') return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

// True for a number written with optional leading minus, digits and at most one point.
int IsFloatString(const char* pcString) {
    int iLength = strlen(pcString);
    bool bPoint = false;
    if (iLength != 0) {
        char cFirst = pcString[0];
        if ((cFirst >= '0' && cFirst <= '9') || cFirst == '-' || cFirst == '.') {
            if (iLength == 1) {
                if (cFirst == '-' || cFirst == '.') return 0;
            } else if (cFirst == '.') {
                bPoint = true;
            }
            for (int i = 1; i < iLength; i++) {
                char c = pcString[i];
                if ((c >= '0' && c <= '9') || (c == '.' && !bPoint)) {
                    if (c == '.') bPoint = true;
                } else {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

// True when two floats differ by less than 0.001.
static inline int IsWithinTolerance(float a, float b) {
    if (a > b) {
        if (a - b < 0.001f) return 1;
        return 0;
    }
    if (b - a < 0.001f) return 1;
    return 0;
}

int NearlyEqual(float a, float b) {             // 0x005547e0
    return IsWithinTolerance(a, b);
}
