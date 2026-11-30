// Source file ending at 0x005d3108 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x005d25b0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <game/ui_id.h>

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
static int s_iFUN_0070c510 = FUN_0070c510();
static int s_iFUN_0070c940 = FUN_0070c940();
static int s_iFUN_0070cf40 = FUN_0070cf40();
NI_REGISTER_LOADER(NiKeyframeData)
NI_REGISTER_LOADER(NiKeyframeController)
NI_REGISTER_LOADER(NiTextKeyExtraData)
NI_REGISTER_LOADER(NiKeyframeManager)
NI_REGISTER_LOADER(NiFloatData)
NI_REGISTER_LOADER(NiAlphaController)
static int s_iFUN_007135c0 = FUN_007135c0();
static int s_iFUN_00713900 = FUN_00713900();
static int s_iFUN_00714190 = FUN_00714190();
static int s_iFUN_007145b0 = FUN_007145b0();
NI_REGISTER_LOADER(NiColorData)
static int s_iFUN_00715060 = FUN_00715060();
NI_REGISTER_LOADER(NiFlipController)
NI_REGISTER_LOADER(NiMorphData)
NI_REGISTER_LOADER(NiGeomMorpherController)
NI_REGISTER_LOADER(NiGravity)
NI_REGISTER_LOADER(NiPosData)
NI_REGISTER_LOADER(NiLightColorController)
static int s_iFUN_00719600 = FUN_00719600();
static int s_iFUN_00719b50 = FUN_00719b50();
static int s_iFUN_00719dd0 = FUN_00719dd0();
static int s_iFUN_0071a110 = FUN_0071a110();
NI_REGISTER_LOADER(NiLookAtController)
NI_REGISTER_LOADER(NiMaterialColorController)
NI_REGISTER_LOADER(NiParticleBomb)
NI_REGISTER_LOADER(NiParticleColorModifier)
NI_REGISTER_LOADER(NiParticleGrowFade)
NI_REGISTER_LOADER(NiParticleRotation)
NI_REGISTER_LOADER(NiPathController)
NI_REGISTER_LOADER(NiPlanarCollider)
NI_REGISTER_LOADER(NiParticleSystemController)
NI_REGISTER_LOADER(NiRollController)
NI_REGISTER_LOADER(NiSequenceStreamHelper)
NI_REGISTER_LOADER(NiSphericalCollider)
static int s_iFUN_0071f7d0 = FUN_0071f7d0();
static int s_iFUN_00720490 = FUN_00720490();
static int s_iFUN_00720bb0 = FUN_00720bb0();
NI_REGISTER_LOADER(NiUVData)
NI_REGISTER_LOADER(NiUVController)
NI_REGISTER_LOADER(NiVisData)
NI_REGISTER_LOADER(NiVisController)
UI_DECLARE_ID(MenuInventorySelect)
UI_DECLARE_ID(MenuInventorySelect_prompt)
UI_DECLARE_ID(MenuInventorySelect_scrollpane)
UI_DECLARE_ID(MenuInventorySelect_button_cancel)
UI_DECLARE_ID(MenuInventorySelect_end_marker)
UI_DECLARE_ID(MenuInventorySelect_item_brick)
UI_DECLARE_ID(MenuInventorySelect_shadow_brick)
UI_DECLARE_ID(MenuInventorySelect_icon_brick)
UI_DECLARE_ID(MenuInventorySelect_count_brick)
UI_DECLARE_ID(MenuInventorySelect_func)
UI_DECLARE_ID(MenuInventorySelect_container)
UI_DECLARE_ID(MenuInventorySelect_container_object)
UI_DECLARE_ID(MenuInventorySelect_object_refr)
UI_DECLARE_ID(MenuInventorySelect_actor)
UI_DECLARE_ID(MenuInventorySelect_object)
UI_DECLARE_ID(MenuInventorySelect_extra)
UI_DECLARE_ID(MenuInventorySelect_count)
UI_DECLARE_ID(MenuInventorySelect_equiped)
UI_DECLARE_ID(MenuInventorySelect_filter_object)
UI_DECLARE_ID(MenuInventorySelect_filter_extra)
