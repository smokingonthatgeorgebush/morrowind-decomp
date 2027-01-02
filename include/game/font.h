#pragma once
// A UI font. The data block mirrors the .fnt file: the font size, then a
// 56-byte glyph per character from +0x128. Field names are working names;
// the glyph's width and kerning follow how the .fnt format is commonly read.

#include <game/ui_id.h>
#include <ni/NiAVObject.h>

class Actor;
class MobileActor;

struct FontGlyph {
    float m_afCorners[8];              // +0x00: texture corners
    float m_fUnknown20;                // +0x20
    float m_fWidth;                    // +0x24
    float m_fUnknown28;                // +0x28
    float m_fKerningLeft;              // +0x2C
    float m_fKerningRight;             // +0x30
    float m_fAscent;                   // +0x34
};

struct FontData {
    float m_fFontSize;                 // +0x000
    int m_iTextureCount;               // +0x004
    char m_pad008[0x128 - 0x8];
    FontGlyph m_aGlyphs[256];          // +0x128
};

class Font {
public:
    // Copies the name and, when bLoad, loads the font. MWSE has no name.
    Font(const char* pcName, bool bLoad);   // 0x0040afc0
    ~Font();                                // 0x0040b090
    // Reads Data Files\Fonts\<name>.fnt and its textures. Working name.
    void Load();                            // 0x0040c7b0
    // Measures pcText, up to iMaxLines lines (negative for all). Width is the
    // widest line; height adds a line for each newline (and one to start,
    // when bUseFontSize). MWSE name.
    void GetTextExtent(const char* pcText, float* pfWidth, float* pfHeight, int iMaxLines, float fUnusedWidth, bool bUseFontSize);   // 0x0040b190

    // Turns newlines, and the last space before each line grows past
    // uiMaxWidth, into cBreak, skipping '@' and '#' when bSkipMarkup.
    // Returns the line count. MWSE name.
    int WrapTextInPlace(char* pcText, unsigned int uiMaxWidth, bool bSkipMarkup, char cBreak);   // 0x0040bbc0

    // Draws pcText at a position; iFlags & 0xF is the alignment (2 centre,
    // 3 right). Working name.
    int DrawText(float fX, float fY, float fZ, const char* pcText, int iFlags, int iUnknown, bool bUseFontSize);   // 0x0040b290
    // Wraps a copy of pcText to fWrapWidth in g_pcSubstitutedText, draws it
    // and frees the copy. Working name.
    int DrawWrappedText(float fX, float fY, float fZ, float fWrapWidth, const char* pcText, int iFlags, int iUnknown, bool bUseFontSize);   // 0x0040bce0

    // Replaces %PCName-style macros in the text, writing the result to
    // g_pcSubstitutedText. MWSE name.
    void SubstituteTextMacros(Actor* pActor, char* pcText);   // 0x0040be50
    // DrawText for text with '@' hyperlink markup. Working name.
    int DrawMarkupText(void* pUnknown, MobileActor* pMobile, float fX, float fY, float fZ, char* pcText, int iFlags, int iUnknown, void* pUnknown2, bool bUseFontSize);   // 0x0040b500
    // Substitutes pMobile's macros in pcText, wraps the result to fWrapWidth
    // and draws it with its markup. Working name.
    int DrawWrappedMarkupText(void* pUnknown, MobileActor* pMobile, float fX, float fY, float fZ, float fWrapWidth, char* pcText, int iFlags, int iUnknown, void* pUnknown2, bool bUseFontSize);   // 0x0040bdc0

    short m_sUnknown0;                 // +0x00
    char* m_pcName;                    // +0x04
    // One per font texture (the loader's "font textureData[ n ]"),
    // probably texturing properties.
    NiPointer<NiProperty> m_aspTextures[8];      // +0x08
    NiPointer<NiProperty> m_spVertexColorProperty;   // +0x28
    float m_fLineHeight;               // +0x2C
    float m_fUnknown30;                // +0x30: set to the font size while drawing
    FontData* m_pData;                 // +0x34
};

// The glyph that stands in for each character from 0x80 up. Working name.
extern unsigned char g_aucFontCharMap[256];   // 0x00775a3c
// The shared scratch text buffer and its size, with the terminator.
// Working names.
extern char* g_pcSubstitutedText;              // 0x007c6568
extern unsigned int g_uiSubstitutedTextSize;   // 0x007c656c
