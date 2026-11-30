// Source file ending at 0x006bc0f8 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006bbef0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiAmbientLight)
NI_REGISTER_LOADER(NiDirectionalLight)
NI_REGISTER_LOADER(NiPointLight)
NI_REGISTER_LOADER(NiSpotLight)
#include <iostream>
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiTextureEffect)
NI_REGISTER_LOADER(NiPalette)
NI_REGISTER_LOADER(NiPixelData)
NI_REGISTER_LOADER(NiSourceTexture)
