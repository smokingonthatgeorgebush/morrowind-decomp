// Source file ending at 0x00412888 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x00412840 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiBSAnimationNode)
NI_REGISTER_LOADER(NiBSAnimationManager)
