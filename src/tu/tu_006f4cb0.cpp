// Source file ending at 0x006f4d08 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006f4ca0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

static int s_iFUN_0070cf40 = FUN_0070cf40();
NI_REGISTER_LOADER(NiMorphData)
NI_REGISTER_LOADER(NiUVData)
NI_REGISTER_LOADER(NiUVController)
NiImplementRTTI(NiRenderer, NiObject)
