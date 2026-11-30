// Source file ending at 0x004535c8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x004534c0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiFlipController)
NI_REGISTER_LOADER(NiParticleSystemController)
NI_REGISTER_LOADER(NiBSAnimationNode)
NI_REGISTER_LOADER(NiBSParticleNode)
NI_REGISTER_LOADER(RootCollisionNode)
NI_REGISTER_LOADER(AvoidNode)
