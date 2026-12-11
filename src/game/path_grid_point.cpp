// A path search grid point, out of line.
#include <game/path_search.h>

void PathGridPoint::Set(const PathGridPoint& kOther) {
    x = kOther.x;
    y = kOther.y;
    z = kOther.z;
}

int PathGridPoint::IsSame(const PathGridPoint& kOther) const {
    return x == kOther.x && y == kOther.y && z == kOther.z;
}
