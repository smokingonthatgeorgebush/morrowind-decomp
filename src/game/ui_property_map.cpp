// The property map every UI element carries. The game's tree functions take
// no lock, so _MT is undefined first.
#undef _MT
#include <map>
#include <game/ui.h>

typedef std::map<Property, PropertyEntry> PropertyMap;
template class std::_Tree<Property, std::pair<const Property, PropertyEntry>, PropertyMap::_Kfn,
                          std::less<Property>, std::allocator<PropertyEntry> >;
template class std::map<Property, PropertyEntry>;

// A second small map whose tree functions the game has once for its element
// layout (four-byte key and value); the real key and value types are not
// known, so int stands in.
typedef std::map<int, int> IntMap;
template class std::_Tree<int, std::pair<const int, int>, IntMap::_Kfn, std::less<int>, std::allocator<int> >;
template class std::map<int, int>;
