// Looking a grid point up in a list of them.
#include <game/path_search.h>

bool __stdcall ListContainsPoint(std::list<PathGridPoint>* pList, const PathGridPoint* pPoint) {
    for (std::list<PathGridPoint>::iterator it = pList->begin(); it != pList->end(); ++it) {
        if (*it == *pPoint) return true;
    }
    return false;
}
