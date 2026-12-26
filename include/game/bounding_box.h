// The box around an object's model.
#ifndef GAME_BOUNDING_BOX_H
#define GAME_BOUNDING_BOX_H

#include <ni/NiPoint3.h>

struct BoundingBox {
    BoundingBox() {
        m_kMinimum = NiPoint3::ZERO;
        m_kMaximum = NiPoint3::ZERO;
    }

    NiPoint3 m_kMinimum;   // +0x00
    NiPoint3 m_kMaximum;   // +0x0C
};

#endif // GAME_BOUNDING_BOX_H
