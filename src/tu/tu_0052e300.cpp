// Source file ending at 0x0052e338 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x0052e2f0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

static int s_iFUN_006a15e0 = FUN_006a15e0();
static int s_iFUN_00694be0 = FUN_00694be0();
NI_REGISTER_LOADER(RootCollisionNode)
NI_REGISTER_LOADER(AvoidNode)
