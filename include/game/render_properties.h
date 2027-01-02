// The render properties that game code creates itself. include/ni has no
// constructors or fields for them yet; the values are NetImmerse's, the names
// here are working names.
#ifndef GAME_RENDER_PROPERTIES_H
#define GAME_RENDER_PROPERTIES_H

#include <mw/common.h>
#include <game/texture.h>
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>

// NiProperty with its constructor.
class PropertyBase : public NiProperty {
public:
    PropertyBase();                                        // 0x006e9ed0
    void SetName(const char* pcName);                      // 0x006ea1a0

    char m_pad08[0x14 - 8];
};

// A property's virtual functions. Cast an NiProperty to this.
class TypedProperty : public NiProperty {
public:
    virtual void VirtualSlot04();
    virtual void VirtualSlot08();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot10();
    virtual void VirtualSlot14();
    virtual void VirtualSlot18();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot20();
    virtual void VirtualSlot24();
    virtual void VirtualSlot28();
    virtual int Type() const;                              // 0x2C: an NiProperty::PropertyType
};

// A property with a set of flags. All of it is inline; where the compiler ran
// out of inlining budget it calls the copies noted here.
class FlagProperty : public PropertyBase {
public:
    FlagProperty() { m_usFlags = 0; }                      // 0x00405990 out of line
    void SetFlag(bool bSet, unsigned char ucBit) {         // 0x00405960 out of line
        if (bSet) m_usFlags |= 1 << ucBit;
        else m_usFlags &= ~(1 << ucBit);
    }
    // The masking of usShift is redundant, but shows in the inlining budget.
    void SetField(int iValue, int iMask, unsigned short usShift) {   // 0x00408a10 out of line
        m_usFlags = (m_usFlags & ~(iMask << (usShift & 0xFFFF))) | (iValue << (usShift & 0xFFFF));
    }

    unsigned short m_usFlags;                              // +0x14
};

class AlphaProperty : public FlagProperty {
public:
    enum BlendMode { BLEND_ONE = 0, BLEND_ZERO = 1, BLEND_SRC_ALPHA = 6, BLEND_INV_SRC_ALPHA = 7 };
    enum TestMode { TEST_ALWAYS = 0, TEST_GREATER = 4 };

    AlphaProperty() {
        SetBlending(false);
        SetSourceBlend(BLEND_SRC_ALPHA);
        SetDestinationBlend(BLEND_INV_SRC_ALPHA);
        SetTesting(false);
        SetTestMode(TEST_ALWAYS);
        m_ucTestReference = 0;
    }
    void SetBlending(bool b) { SetFlag(b, 0); }
    void SetSourceBlend(BlendMode eMode) { SetField(eMode, 0xF, 1); }
    void SetDestinationBlend(BlendMode eMode) { SetField(eMode, 0xF, 5); }
    void SetTesting(bool b) { SetFlag(b, 9); }
    void SetTestMode(TestMode eMode) { SetField(eMode, 7, 10); }
    void SetNoSorter(bool b) { SetFlag(b, 13); }

    unsigned char m_ucTestReference;                       // +0x18
};
MW_ASSERT_SIZE(AlphaProperty, 0x1C);

class ZBufferProperty : public FlagProperty {
public:
    enum TestFunction { TEST_LESS_EQUAL = 3 };

    ZBufferProperty() {
        SetTesting(false);
        SetWriting(false);
        SetTestFunction(TEST_LESS_EQUAL);
    }
    void SetTesting(bool b) { SetFlag(b, 0); }
    void SetWriting(bool b) { SetFlag(b, 1); }
    void SetTestFunction(TestFunction eFunction) { m_eTestFunction = eFunction; }

    TestFunction m_eTestFunction;                          // +0x18
};
MW_ASSERT_SIZE(ZBufferProperty, 0x1C);

class DitherProperty : public FlagProperty {
public:
    DitherProperty() { SetDithering(true); }
    void SetDithering(bool b) { SetFlag(b, 0); }
};
MW_ASSERT_SIZE(DitherProperty, 0x18);

// How a surface uses the stencil buffer, and which of its sides are drawn.
class StencilProperty : public FlagProperty {
public:
    enum TestFunction { TEST_GREATER = 4 };
    enum Action { ACTION_KEEP = 0, ACTION_INCREMENT = 3 };
    enum DrawMode { DRAW_COUNTER_CLOCKWISE_OR_BOTH, DRAW_COUNTER_CLOCKWISE, DRAW_CLOCKWISE, DRAW_BOTH };

    StencilProperty() {                                    // 0x004768e0 out of line
        SetEnabled(false);
        m_eTestFunction = TEST_GREATER;
        m_uiReference = 0;
        m_uiMask = 0xFFFFFFFF;
        m_eFailAction = ACTION_KEEP;
        m_eZFailAction = ACTION_KEEP;
        m_ePassAction = ACTION_INCREMENT;
        SetDrawMode(DRAW_COUNTER_CLOCKWISE_OR_BOTH);
    }
    void SetEnabled(bool b) { m_bEnabled = b; }
    void SetDrawMode(DrawMode eMode) { m_eDrawMode = eMode; }

    bool m_bEnabled;                                       // +0x18
    TestFunction m_eTestFunction;                          // +0x1C
    unsigned int m_uiReference;                            // +0x20
    unsigned int m_uiMask;                                 // +0x24
    Action m_eFailAction;                                  // +0x28
    Action m_eZFailAction;                                 // +0x2C
    Action m_ePassAction;                                  // +0x30
    DrawMode m_eDrawMode;                                  // +0x34
};
MW_ASSERT_SIZE(StencilProperty, 0x38);

class VertexColorProperty : public FlagProperty {
public:
    enum SourceMode { SOURCE_IGNORE, SOURCE_EMISSIVE, SOURCE_AMBIENT_DIFFUSE };
    enum LightingMode { LIGHTING_EMISSIVE, LIGHTING_ALL };

    VertexColorProperty() {
        m_eSourceMode = SOURCE_IGNORE;
        m_eLightingMode = LIGHTING_ALL;
    }

    void SetSourceMode(SourceMode eMode) { m_eSourceMode = eMode; }
    void SetLightingMode(LightingMode eMode) { m_eLightingMode = eMode; }

    SourceMode m_eSourceMode;                              // +0x18
    LightingMode m_eLightingMode;                          // +0x1C
};
MW_ASSERT_SIZE(VertexColorProperty, 0x20);

// A texture as a TexturingProperty uses it (NiTexturingProperty::Map).
class TextureMap {
public:
    enum ClampMode { CLAMP_WRAP_S_WRAP_T = 3 };
    enum FilterMode { FILTER_BILINEAR = 1, FILTER_BILINEAR_MIP_NEAREST = 5 };

    TextureMap() {                                         // 0x0042dcd0 out of line
        m_spTexture = 0;
        m_eClampMode = CLAMP_WRAP_S_WRAP_T;
        m_eFilterMode = FILTER_BILINEAR;
        m_uiTextureCoords = 0;
        ms_sPS2L = 0;
        ms_sPS2K = -75;
        ms_ucUnknown46A = 0;
        ms_ucUnknown46B = 0;
        ms_iCount++;
    }
    TextureMap(Texture* pTexture, unsigned int uiTextureCoords, ClampMode eClampMode, FilterMode eFilterMode) {   // 0x004ceec0 out of line
        m_spTexture = pTexture;
        m_eClampMode = eClampMode;
        m_eFilterMode = eFilterMode;
        m_uiTextureCoords = uiTextureCoords;
        ms_sPS2L = 0;
        ms_sPS2K = -75;
        ms_ucUnknown46A = 0;
        ms_ucUnknown46B = 0;
        ms_iCount++;
    }
    virtual ~TextureMap();

    NiPointer<Texture> m_spTexture;                        // +0x04
    ClampMode m_eClampMode;                                // +0x08
    FilterMode m_eFilterMode;                              // +0x0C
    unsigned int m_uiTextureCoords;                        // +0x10: which set of the shape's

    // The PlayStation 2 mipmap settings, which are saved with a map.
    static short ms_sPS2L;                                 // 0x007de468
    static unsigned char ms_ucUnknown46A;                  // 0x007de46a
    static unsigned char ms_ucUnknown46B;                  // 0x007de46b
    static int ms_iCount;                                  // 0x007de46c
    static short ms_sPS2K;                                 // 0x007c4e3c
};
MW_ASSERT_SIZE(TextureMap, 0x14);

struct TextureMapArray {
    void SetAt(unsigned int uiIndex, TextureMap* const& rpMap);   // 0x004975d0 (folded)

    void* m_pVTable;                                       // +0x00
    TextureMap** m_ppMaps;                                 // +0x04
    unsigned int m_uiMaxSize;                              // +0x08
    unsigned int m_uiSize;                                 // +0x0C
    unsigned int m_uiCount;                                // +0x10
};

class TexturingProperty : public FlagProperty {
public:
    enum MapType { MAP_BASE = 0 };
    enum ApplyMode { APPLY_MODULATE = 2 };

    TexturingProperty();                                   // 0x006e16c0

    TextureMapArray& GetMaps() { return m_kMaps; }
    void SetBaseTexture(Texture* pTexture) {
        TextureMap* pMap = GetMaps().m_ppMaps[MAP_BASE];
        if (!pMap) {
            pMap = new TextureMap;
            GetMaps().SetAt(MAP_BASE, pMap);
        }
        pMap->m_spTexture = pTexture;
    }
    void SetBaseFilterMode(TextureMap::FilterMode eMode) {
        TextureMap* pMap = GetMaps().m_ppMaps[MAP_BASE];
        if (!pMap) {
            pMap = new TextureMap;
            GetMaps().SetAt(MAP_BASE, pMap);
        }
        pMap->m_eFilterMode = eMode;
    }

    ApplyMode m_eApplyMode;                                // +0x18
    TextureMapArray m_kMaps;                               // +0x1C: by MapType
    char m_pad30[0x38 - 0x30];
};
MW_ASSERT_SIZE(TexturingProperty, 0x38);

class MaterialProperty : public FlagProperty {
public:
    MaterialProperty();                                    // 0x006db0a0

    void SetAmbient(const NiPoint3& kColor) { m_kAmbient = kColor; SetFlag(true, 0); }
    void SetDiffuse(const NiPoint3& kColor) { m_kDiffuse = kColor; SetFlag(true, 0); }
    void SetSpecular(const NiPoint3& kColor) { m_kSpecular = kColor; SetFlag(true, 0); }
    void SetEmittance(const NiPoint3& kColor) { m_kEmittance = kColor; SetFlag(true, 0); }
    void SetShine(float fShine) { m_fShine = fShine; SetFlag(true, 0); }
    void SetAlpha(float fAlpha) { m_fAlpha = fAlpha; SetFlag(true, 0); }

    int m_iIndex;                                          // +0x18
    NiPoint3 m_kAmbient;                                   // +0x1C: the colours are red, green, blue
    NiPoint3 m_kDiffuse;                                   // +0x28
    NiPoint3 m_kSpecular;                                  // +0x34
    NiPoint3 m_kEmittance;                                 // +0x40
    float m_fShine;                                        // +0x4C
    float m_fAlpha;                                        // +0x50
    int m_iRevision;                                       // +0x54
};
MW_ASSERT_SIZE(MaterialProperty, 0x58);

#endif // GAME_RENDER_PROPERTIES_H
