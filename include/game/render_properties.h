// The render properties that game code creates itself. include/ni has no
// constructors or fields for them yet; the values are NetImmerse's, the names
// here are working names.
#ifndef GAME_RENDER_PROPERTIES_H
#define GAME_RENDER_PROPERTIES_H

#include <mw/common.h>
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>

// A property with a set of flags.
class FlagProperty : public NiProperty {
public:
    FlagProperty();                                        // 0x00405990
    void SetFlag(bool bSet, unsigned char ucBit);          // 0x00405960
    void SetField(int iValue, int iMask, int iShift);      // 0x00408a10

    char m_pad08[0x14 - 8];
    unsigned short m_usFlags;                              // +0x14
};

class AlphaProperty : public FlagProperty {
public:
    enum BlendMode { BLEND_SRC_ALPHA = 6, BLEND_INV_SRC_ALPHA = 7 };

    AlphaProperty() {
        SetBlending(false);
        SetField(BLEND_SRC_ALPHA, 0xF, 1);       // the source's factor
        SetField(BLEND_INV_SRC_ALPHA, 0xF, 5);   // the destination's
        SetTesting(false);
        SetField(0, 7, 10);                      // the test: always passes
        m_ucTestReference = 0;
    }
    void SetBlending(bool b) { SetFlag(b, 0); }
    void SetTesting(bool b) { SetFlag(b, 9); }

    unsigned char m_ucTestReference;                       // +0x18
};
MW_ASSERT_SIZE(AlphaProperty, 0x1C);

class VertexColorProperty : public FlagProperty {
public:
    enum SourceMode { SOURCE_IGNORE, SOURCE_EMISSIVE, SOURCE_AMBIENT_DIFFUSE };
    enum LightingMode { LIGHTING_EMISSIVE, LIGHTING_ALL };

    VertexColorProperty() {
        m_eSourceMode = SOURCE_IGNORE;
        m_eLightingMode = LIGHTING_ALL;
    }

    void SetSourceMode(SourceMode eMode) { m_eSourceMode = eMode; }

    SourceMode m_eSourceMode;                              // +0x18
    LightingMode m_eLightingMode;                          // +0x1C
};
MW_ASSERT_SIZE(VertexColorProperty, 0x20);

class MaterialProperty : public FlagProperty {
public:
    MaterialProperty();                                    // 0x006db0a0

    void SetAmbient(const NiPoint3& kColor) { m_kAmbient = kColor; SetFlag(true, 0); }
    void SetDiffuse(const NiPoint3& kColor) { m_kDiffuse = kColor; SetFlag(true, 0); }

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
