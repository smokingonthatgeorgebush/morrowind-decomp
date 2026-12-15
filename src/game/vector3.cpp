#include <game/vector3.h>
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
