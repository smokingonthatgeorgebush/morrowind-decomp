// The recursive node delete (_Erase) of six of the game's maps. These have no
// unwind frame, so this file is built without /GX. The tree takes no lock, so
// _MT is undefined first. The last map's types are not known; long and int
// stand in.
#undef _MT
#include <map>
#include <game/magic_instance.h>
#include <game/ui.h>

typedef std::map<unsigned int, MagicSourceInstance* > Map0;                       // 0x00457320
template class std::_Tree<unsigned int, std::pair<unsigned int const, MagicSourceInstance* >, Map0::_Kfn,
                          std::less<unsigned int >, std::allocator<MagicSourceInstance* > >;

typedef std::map<ItemData*, unsigned int > Map1;                       // 0x004577c0
template class std::_Tree<ItemData*, std::pair<ItemData* const, unsigned int >, Map1::_Kfn,
                          std::less<ItemData* >, std::allocator<unsigned int > >;

typedef std::map<Reference*, unsigned int > Map2;                       // 0x00457bb0
template class std::_Tree<Reference*, std::pair<Reference* const, unsigned int >, Map2::_Kfn,
                          std::less<Reference* >, std::allocator<unsigned int > >;

typedef std::map<Property, PropertyEntry > Map3;                       // 0x0058b100
template class std::_Tree<Property, std::pair<Property const, PropertyEntry >, Map3::_Kfn,
                          std::less<Property >, std::allocator<PropertyEntry > >;

typedef std::map<short, int > Map4;                       // 0x0058bca0
template class std::_Tree<short, std::pair<short const, int >, Map4::_Kfn,
                          std::less<short >, std::allocator<int > >;

typedef std::map<long, int > Map5;                       // 0x0058d810
template class std::_Tree<long, std::pair<long const, int >, Map5::_Kfn,
                          std::less<long >, std::allocator<int > >;
