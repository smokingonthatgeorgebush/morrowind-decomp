// Source file ending at 0x006d73a8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006d7150 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

#include <iostream>
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiCollisionSwitch)
NiImplementRTTI(NiDirectionalLight, NiLight)
