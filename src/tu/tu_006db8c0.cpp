// Source file ending at 0x006db8f8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006db8b0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

NI_REGISTER_LOADER(NiMaterialProperty)
NI_REGISTER_LOADER(NiSkinPartition)
NiImplementRTTI(NiPointLight, NiLight)
