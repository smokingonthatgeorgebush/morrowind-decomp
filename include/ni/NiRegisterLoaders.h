// NetImmerse 4.0 stream loader registration.
//
// Every NetImmerse class that can be read from a .nif registers a factory
// with NiStream when the program starts. In Morrowind this is done by static
// initialisers that live in headers, so every source file that includes them
// carries its own copy of the whole list (about 220 files). The order below
// is the order the initialisers appear in Morrowind.exe.
#ifndef NI_REGISTER_LOADERS_H
#define NI_REGISTER_LOADERS_H

class NiObject;
typedef NiObject* (*NiCreateFunction)();

class NiStream {
public:
    static int RegisterLoader(const char* pcName, NiCreateFunction pfnCreate);
};

#define NI_DECLARE_CREATE(classname) \
    class classname { public: static NiObject* CreateObject(); };
#define NI_REGISTER_LOADER(classname) \
    static int s_i##classname##Loader = NiStream::RegisterLoader(#classname, classname::CreateObject);

NI_DECLARE_CREATE(NiExtraData)
NI_DECLARE_CREATE(NiSkinPartition)
NI_DECLARE_CREATE(NiNode)
NI_DECLARE_CREATE(NiScreenPolygon)
NI_DECLARE_CREATE(NiCamera)
NI_DECLARE_CREATE(NiClusterAccumulator)
NI_DECLARE_CREATE(NiAlphaAccumulator)
NI_DECLARE_CREATE(NiAlphaProperty)
NI_DECLARE_CREATE(NiAmbientLight)
NI_DECLARE_CREATE(NiSkinData)
NI_DECLARE_CREATE(NiSkinInstance)
NI_DECLARE_CREATE(NiParticlesData)
NI_DECLARE_CREATE(NiParticles)
NI_DECLARE_CREATE(NiAutoNormalParticlesData)
NI_DECLARE_CREATE(NiAutoNormalParticles)
NI_DECLARE_CREATE(NiBillboardNode)
NI_DECLARE_CREATE(NiPalette)
NI_DECLARE_CREATE(NiPixelData)
NI_DECLARE_CREATE(NiBltSource)
NI_DECLARE_CREATE(NiBSPNode)
NI_DECLARE_CREATE(NiCollisionSwitch)
NI_DECLARE_CREATE(NiDirectionalLight)
NI_DECLARE_CREATE(NiDitherProperty)
NI_DECLARE_CREATE(NiSwitchNode)
NI_DECLARE_CREATE(NiFltAnimationNode)
NI_DECLARE_CREATE(NiFogProperty)
NI_DECLARE_CREATE(NiLinesData)
NI_DECLARE_CREATE(NiLines)
NI_DECLARE_CREATE(NiLODNode)
NI_DECLARE_CREATE(NiMaterialProperty)
NI_DECLARE_CREATE(NiPointLight)
NI_DECLARE_CREATE(NiRenderedTexture)
NI_DECLARE_CREATE(NiRendererSpecificProperty)
NI_DECLARE_CREATE(NiRotatingParticlesData)
NI_DECLARE_CREATE(NiRotatingParticles)
NI_DECLARE_CREATE(NiShadeProperty)
NI_DECLARE_CREATE(NiSortAdjustNode)
NI_DECLARE_CREATE(NiSourceTexture)
NI_DECLARE_CREATE(NiSpecularProperty)
NI_DECLARE_CREATE(NiSpotLight)
NI_DECLARE_CREATE(NiStencilProperty)
NI_DECLARE_CREATE(NiStringExtraData)
NI_DECLARE_CREATE(NiTexturingProperty)
NI_DECLARE_CREATE(NiTextureEffect)
NI_DECLARE_CREATE(NiTriShapeData)
NI_DECLARE_CREATE(NiTriShape)
NI_DECLARE_CREATE(NiTriShapeDynamicData)
NI_DECLARE_CREATE(NiTriStripsData)
NI_DECLARE_CREATE(NiTriStrips)
NI_DECLARE_CREATE(NiVertexColorProperty)
NI_DECLARE_CREATE(NiVertWeightsExtraData)
NI_DECLARE_CREATE(NiWireframeProperty)
NI_DECLARE_CREATE(NiZBufferProperty)
NI_DECLARE_CREATE(NiParticleSystemController)
NI_DECLARE_CREATE(NiKeyframeData)
NI_DECLARE_CREATE(NiKeyframeController)
NI_DECLARE_CREATE(NiTextKeyExtraData)
NI_DECLARE_CREATE(NiKeyframeManager)

// Animation key setup run before the animation classes register (names unknown).
int FUN_0070c510();
int FUN_0070c940();
int FUN_0070cf40();

NI_REGISTER_LOADER(NiExtraData)
NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NI_REGISTER_LOADER(NiClusterAccumulator)
NI_REGISTER_LOADER(NiAlphaAccumulator)
NI_REGISTER_LOADER(NiAlphaProperty)
NI_REGISTER_LOADER(NiAmbientLight)
NI_REGISTER_LOADER(NiSkinData)
NI_REGISTER_LOADER(NiSkinInstance)
NI_REGISTER_LOADER(NiParticlesData)
NI_REGISTER_LOADER(NiParticles)
NI_REGISTER_LOADER(NiAutoNormalParticlesData)
NI_REGISTER_LOADER(NiAutoNormalParticles)
NI_REGISTER_LOADER(NiBillboardNode)
NI_REGISTER_LOADER(NiPalette)
NI_REGISTER_LOADER(NiPixelData)
NI_REGISTER_LOADER(NiBltSource)
NI_REGISTER_LOADER(NiBSPNode)
NI_REGISTER_LOADER(NiCollisionSwitch)
NI_REGISTER_LOADER(NiDirectionalLight)
NI_REGISTER_LOADER(NiDitherProperty)
NI_REGISTER_LOADER(NiSwitchNode)
NI_REGISTER_LOADER(NiFltAnimationNode)
NI_REGISTER_LOADER(NiFogProperty)
NI_REGISTER_LOADER(NiLinesData)
NI_REGISTER_LOADER(NiLines)
NI_REGISTER_LOADER(NiLODNode)
NI_REGISTER_LOADER(NiMaterialProperty)
NI_REGISTER_LOADER(NiPointLight)
NI_REGISTER_LOADER(NiRenderedTexture)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiRotatingParticlesData)
NI_REGISTER_LOADER(NiRotatingParticles)
NI_REGISTER_LOADER(NiShadeProperty)
NI_REGISTER_LOADER(NiSortAdjustNode)
NI_REGISTER_LOADER(NiSourceTexture)
NI_REGISTER_LOADER(NiSpecularProperty)
NI_REGISTER_LOADER(NiSpotLight)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiStringExtraData)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiTextureEffect)
NI_REGISTER_LOADER(NiTriShapeData)
NI_REGISTER_LOADER(NiTriShape)
NI_REGISTER_LOADER(NiTriShapeDynamicData)
NI_REGISTER_LOADER(NiTriStripsData)
NI_REGISTER_LOADER(NiTriStrips)
NI_REGISTER_LOADER(NiVertexColorProperty)
NI_REGISTER_LOADER(NiVertWeightsExtraData)
NI_REGISTER_LOADER(NiWireframeProperty)
NI_REGISTER_LOADER(NiZBufferProperty)
NI_REGISTER_LOADER(NiParticleSystemController)
static int s_iFUN_0070c510 = FUN_0070c510();
static int s_iFUN_0070c940 = FUN_0070c940();
static int s_iFUN_0070cf40 = FUN_0070cf40();
NI_REGISTER_LOADER(NiKeyframeData)
NI_REGISTER_LOADER(NiKeyframeController)
NI_REGISTER_LOADER(NiTextKeyExtraData)
NI_REGISTER_LOADER(NiKeyframeManager)

#endif // NI_REGISTER_LOADERS_H
