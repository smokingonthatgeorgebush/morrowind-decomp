// The heading that a direction points in.
#include <math.h>
#include <game/path_search.h>

extern const WorldPoint g_kHeadingAxis;   // 0x007de6a4: the direction of heading 0. Working name.

struct Direction : public NiPoint3 {
    void Unitize() {
        float fSum = x * x + y * y + z * z;
        float fLength = (float)sqrt(fSum);
        if (fLength > 0.000001f) {
            float fInverse = 1.0f / fLength;
            x *= fInverse;
            y *= fInverse;
            z *= fInverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

// From 0 to two pi, seen from above. Working name.
float GetHeading(NiPoint3 kDirection) {   // 0x00548c50
    kDirection.z = 0.0f;
    ((Direction&)kDirection).Unitize();
    WorldPoint kAxis = g_kHeadingAxis;
    float fDot = kDirection.x * kAxis.x + kDirection.y * kAxis.y + kDirection.z * kAxis.z;
    float fHeading = (float)acos(fDot);
    if (kDirection.x * kDirection.y >= 0.0f) {
        if (fDot < 0.0f) fHeading = -fHeading;
    } else if (fDot >= 0.0f) {
        fHeading = -fHeading;
    }
    if (fHeading < 0.0f) fHeading += 6.2831855f;
    return fHeading;
}
