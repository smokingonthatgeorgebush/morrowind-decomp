// NetImmerse's textures and pixel data, which include/ni does not declare yet.
// Field names as far as known; the class names here are working names.
#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiRenderer;

// NiPixelFormat.
class PixelFormat {
public:
    PixelFormat(int iKind) { Init(iKind); }
    ~PixelFormat() {}
    void Init(int iKind);                     // 0x006eda40: 1 for 32 bits with alpha

    int m_aiUnknown00[8];
};

// NiPixelData.
class PixelData : public NiRefObject {
public:
    PixelData(unsigned int uiWidth, unsigned int uiHeight, const PixelFormat& kFormat, unsigned int uiMipmaps);   // 0x006d4fc0
    void MarkChanged() { m_uiRevision++; }

    char m_pad08[0x2C - 8];
    unsigned char* m_pucPixels;               // +0x2C
    unsigned int* m_puiWidths;                // +0x30: of each mipmap level
    unsigned int* m_puiHeights;               // +0x34
    unsigned int* m_puiOffsets;               // +0x38
    int m_iUnknown3C;                         // +0x3C
    unsigned int m_uiPixelStride;             // +0x40
    unsigned int m_uiRevision;                // +0x44: counted up so the renderer reloads it
};
MW_ASSERT_OFFSET(PixelData, m_uiRevision, 0x44);

// NiTexture::FormatPrefs.
struct TextureFormatPreferences {
    int m_iPixelLayout;
    int m_iMipmaps;
    int m_iAlpha;
};

// NiTexture.
class Texture : public NiRefObject {};

// NiRenderedTexture: one that can be drawn to.
class RenderedTexture : public Texture {};
RenderedTexture* CreateRenderedTexture(unsigned int uiWidth, unsigned int uiHeight, NiRenderer* pRenderer,
                                       TextureFormatPreferences* pPreferences);   // 0x006dc090

// NiSourceTexture: one made from pixel data or a file.
class SourceTexture : public Texture {
public:
    char m_pad08[0x34 - 8];
    PixelData* m_pPixelData;                  // +0x34
};
// Loads a texture file; null if there is none.
SourceTexture* CreateSourceTexture(const char* pcPath, TextureFormatPreferences* pPreferences);   // 0x006de7f0
SourceTexture* CreateSourceTexture(PixelData* pPixelData, TextureFormatPreferences* pPreferences);   // 0x006de940

#endif // GAME_TEXTURE_H
