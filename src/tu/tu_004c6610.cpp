// Source file ending at 0x004c6688 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x004c54c0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiBSPNode)
NI_REGISTER_LOADER(NiCollisionSwitch)
NI_REGISTER_LOADER(NiDirectionalLight)
NI_REGISTER_LOADER(NiDitherProperty)
