// Out-of-line members of NiTMapBase for the game's map types. Taking the
// address of each member makes the compiler emit its own copy, and the tool
// that matches them lists the ones that are in the executable.
#include <new>
#include <ni/NiTMap.h>
struct MagicEffectInstance { int m_aiData[14]; };
class BaseObject;
#define PROBE(K,V,N) \
 template class NiTMapBase<K,V>; \
 bool (NiTMapBase<K,V>::*g_rm##N)(K) = &NiTMapBase<K,V>::RemoveAt; \
 bool (NiTMapBase<K,V>::*g_gt##N)(K,V&) = &NiTMapBase<K,V>::GetAt; \
 void (NiTMapBase<K,V>::*g_st##N)(K,V) = &NiTMapBase<K,V>::SetAt; \
 void (NiTMapBase<K,V>::*g_ra##N)() = &NiTMapBase<K,V>::RemoveAll;
PROBE(unsigned int, MagicEffectInstance, 1)
PROBE(void*, double, 2)
PROBE(const char*, BaseObject*, 3)
