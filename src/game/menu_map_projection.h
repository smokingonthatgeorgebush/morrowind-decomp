#ifndef GAME_MENU_MAP_PROJECTION_H
#define GAME_MENU_MAP_PROJECTION_H

#include <math.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/ni_matrix.h>

extern UI_ID g_idMenuMap_origin_left, g_idMenuMap_origin_top;
NiPoint3 operator*(const NiPoint3&, const NiMatrix3&); // 0x006e8290

struct MapOrientation {
    char m_pad00[0x1c];
    float m_fNorthDegrees;
};

static inline NiPoint3 AddOffset(const NiPoint3& origin, const NiPoint3& rotated)
{
    return NiPoint3(origin.x + rotated.x, origin.y + rotated.y, origin.z + rotated.z);
}

#endif
