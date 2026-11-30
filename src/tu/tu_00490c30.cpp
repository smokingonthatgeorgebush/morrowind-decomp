// Source file ending at 0x00490ca8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x00490bf0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiUVData)
NI_REGISTER_LOADER(NiUVController)
NI_REGISTER_LOADER(NiVisData)
NI_REGISTER_LOADER(NiVisController)
