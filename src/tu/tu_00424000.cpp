// Source file ending at 0x00424078 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x00423fe0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiSpotLight)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiStringExtraData)
NI_REGISTER_LOADER(NiTexturingProperty)
