// NiPoint3 as the simulation's files saw it.
#ifndef GAME_POINT3_H
#define GAME_POINT3_H

#include <ni/NiPoint3.h>

// In most files NiPoint3's constructors are inline. In those of the mobile
// objects and their collisions they are always calls, and only the assignment is
// inline. Use this type there.
class Point3 : public NiPoint3 {
public:
    Point3() {}
    Point3(float fX, float fY, float fZ);   // 0x004057e0
    Point3(const Point3& kPoint);           // 0x0040a7e0
    Point3(const NiPoint3& kPoint);         // 0x0040a7e0
    void Set(float fX, float fY, float fZ); // 0x004057e0: the constructor, called on a point there is
    Point3& operator=(const Point3& kPoint) {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }
    Point3& operator=(const NiPoint3& kPoint) {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }
};

#endif // GAME_POINT3_H
