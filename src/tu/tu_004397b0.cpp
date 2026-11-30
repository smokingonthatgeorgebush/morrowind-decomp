// Source file ending at 0x00439828 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x00439790 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiParticleSystemController)
NI_REGISTER_LOADER(NiBSAnimationNode)
NI_REGISTER_LOADER(NiBSAnimationManager)
NI_REGISTER_LOADER(NiBSParticleNode)
