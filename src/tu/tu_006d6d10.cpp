// Source file ending at 0x006d6d88 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006d6d00 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

NI_REGISTER_LOADER(NiBSPNode)
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NiImplementRTTI(NiCollisionSwitch, NiNode)
