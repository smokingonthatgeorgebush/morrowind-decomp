// Source file ending at 0x004fe908 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. Script::ResolveReferences (0x004fdb00,
// src/game/script_resolve_references.cpp) most likely belongs to this
// file too.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiNode)
