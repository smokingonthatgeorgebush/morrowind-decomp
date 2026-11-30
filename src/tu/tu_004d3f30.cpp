// Source file ending at 0x004d3f98 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x004d3f20 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiParticleSystemController)
static int s_iFUN_006a01b0 = FUN_006a01b0();
NI_REGISTER_LOADER(RootCollisionNode)
NI_REGISTER_LOADER(AvoidNode)
