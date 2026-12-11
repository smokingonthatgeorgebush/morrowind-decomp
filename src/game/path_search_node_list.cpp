// std::list<PathSearchNode>.
// NOT MATCHING YET (0x00546eb0): erase(iterator) differs only in the original
// keeping zero in ebx across the inlined child-list destructor.
// NOT MATCHING YET (0x00546f90): erase(first, last), the same way.
#include <game/path_search.h>

template class std::list<PathSearchNode>;
