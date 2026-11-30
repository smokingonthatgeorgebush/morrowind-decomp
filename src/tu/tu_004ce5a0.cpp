// Source file ending at 0x004ce678 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x004ce0e0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiPointLight)
NI_REGISTER_LOADER(NiRenderedTexture)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiRotatingParticlesData)
NI_REGISTER_LOADER(NiRotatingParticles)
NI_REGISTER_LOADER(NiShadeProperty)
NI_REGISTER_LOADER(NiSortAdjustNode)
