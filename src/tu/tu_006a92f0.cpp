// Source file ending at 0x006a9678 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x006a92e0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <ni/NiRTTI.h>

#include <iostream>
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiTextureEffect)
NI_REGISTER_LOADER(NiAlphaProperty)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiZBufferProperty)
NI_REGISTER_LOADER(NiVertexColorProperty)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiPalette)
NI_REGISTER_LOADER(NiPixelData)
NI_REGISTER_LOADER(NiSourceTexture)
NI_REGISTER_LOADER(NiBltSource)
NI_REGISTER_LOADER(NiRenderedTexture)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NI_REGISTER_LOADER(NiSkinData)
NI_REGISTER_LOADER(NiSkinInstance)
NI_REGISTER_LOADER(NiTriShapeData)
NI_REGISTER_LOADER(NiTriShape)
NI_REGISTER_LOADER(NiTriStripsData)
NI_REGISTER_LOADER(NiTriStrips)
NI_REGISTER_LOADER(NiParticlesData)
NI_REGISTER_LOADER(NiLinesData)
NiImplementRTTI(NiDX8Renderer, NiRenderer)
