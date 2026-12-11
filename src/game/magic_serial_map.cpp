// The map of serial numbers to spell instances the magic instance controller
// keeps. The game's tree functions take no lock (see std_tree_instances.cpp),
// so _MT is undefined first; the game has its own copy of every tree function.
#undef _MT
#include <map>
#include <game/magic_instance.h>

typedef std::map<unsigned int, MagicSourceInstance*> SerialMap;
template class std::_Tree<unsigned int, std::pair<const unsigned int, MagicSourceInstance*>, SerialMap::_Kfn,
                          std::less<unsigned int>, std::allocator<MagicSourceInstance*> >;
template class std::map<unsigned int, MagicSourceInstance*>;
