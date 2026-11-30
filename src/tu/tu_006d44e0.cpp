// Source file ending at 0x006d45f8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006d4360 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

#include <iostream>
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiBillboardNode)
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NiImplementRTTI(NiPalette, NiObject)
