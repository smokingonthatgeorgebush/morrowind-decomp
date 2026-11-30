// Source file ending at 0x006fe718 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006fe510 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>

#include <iostream>
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiAlphaProperty)
NI_REGISTER_LOADER(NiDitherProperty)
NI_REGISTER_LOADER(NiFogProperty)
NI_REGISTER_LOADER(NiMaterialProperty)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiShadeProperty)
NI_REGISTER_LOADER(NiSpecularProperty)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiVertexColorProperty)
NI_REGISTER_LOADER(NiWireframeProperty)
NI_REGISTER_LOADER(NiZBufferProperty)
