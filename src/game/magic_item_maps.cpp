// The maps from item data and references to serial numbers that the magic
// instance controller keeps. Like the serial map, the game's tree functions
// take no lock, so _MT is undefined first.
#undef _MT
#include <map>
#include <game/magic_instance.h>

typedef std::map<ItemData*, unsigned int> ItemSerialMap;
template class std::_Tree<ItemData*, std::pair<ItemData* const, unsigned int>, ItemSerialMap::_Kfn,
                          std::less<ItemData*>, std::allocator<unsigned int> >;
template class std::map<ItemData*, unsigned int>;

typedef std::map<Reference*, unsigned int> ReferenceSerialMap;
template class std::_Tree<Reference*, std::pair<Reference* const, unsigned int>, ReferenceSerialMap::_Kfn,
                          std::less<Reference*>, std::allocator<unsigned int> >;
template class std::map<Reference*, unsigned int>;
