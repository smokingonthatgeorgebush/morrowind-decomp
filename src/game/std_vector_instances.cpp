// std::vector instantiations for the three small plain-data element sizes the
// game shares bodies for. The element types are stand-ins for their size
// (PathGridPoint is the twelve-byte one).
#include <vector>
#include <game/path_search.h>

struct Words8 {
    int a, b;
    bool operator==(const Words8&) const { return false; }
    bool operator!=(const Words8&) const { return false; }
    bool operator<(const Words8&) const { return false; }
    bool operator>(const Words8&) const { return false; }
};
struct Words16 {
    int a, b, c, d;
    bool operator==(const Words16&) const { return false; }
    bool operator!=(const Words16&) const { return false; }
    bool operator<(const Words16&) const { return false; }
    bool operator>(const Words16&) const { return false; }
};

template class std::vector<Words8>;
template class std::vector<PathGridPoint>;
template class std::vector<Words16>;
