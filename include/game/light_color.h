// NiColor with the arithmetic that the files changing lights have inlined.
#ifndef GAME_LIGHT_COLOR_H
#define GAME_LIGHT_COLOR_H

#include <ni/NiColor.h>

// Working name. Its copies go through a constructor, unlike NiColor's.
class LightColor : public NiColor {
public:
    LightColor() {}
    LightColor(float fRed, float fGreen, float fBlue) {
        r = fRed;
        g = fGreen;
        b = fBlue;
    }
    LightColor(const LightColor& kOther) {
        r = kOther.r;
        g = kOther.g;
        b = kOther.b;
    }
    LightColor& operator=(const LightColor& kOther) {
        r = kOther.r;
        g = kOther.g;
        b = kOther.b;
        return *this;
    }

    LightColor operator-() const { return LightColor(-r, -g, -b); }
    LightColor operator+(const LightColor& kOther) const {
        LightColor kSum;
        kSum.r = r + kOther.r;
        kSum.g = g + kOther.g;
        kSum.b = b + kOther.b;
        return kSum;
    }
    // Whether it is anything but black.
    bool IsLit() const { return r != 0.0f || g != 0.0f || b != 0.0f; }
};

#endif // GAME_LIGHT_COLOR_H
