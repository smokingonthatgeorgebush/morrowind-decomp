// Source file ending at 0x004c9488 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x004c92c0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiParticleSystemController)
static int s_iFUN_0070c510 = FUN_0070c510();
static int s_iFUN_0070c940 = FUN_0070c940();
static int s_iFUN_0070cf40 = FUN_0070cf40();
NI_REGISTER_LOADER(NiKeyframeData)
NI_REGISTER_LOADER(NiKeyframeController)
NI_REGISTER_LOADER(NiTextKeyExtraData)
NI_REGISTER_LOADER(NiKeyframeManager)
#include <iostream>
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiScreenPolygon)
