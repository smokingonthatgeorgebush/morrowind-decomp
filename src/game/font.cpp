// Text measuring for the UI fonts.
#include <stdlib.h>
#include <string.h>
#include <game/font.h>

Font::Font(const char* pcName, bool bLoad) {
    m_pcName = 0;
    m_sUnknown0 = 0;
    m_pData = 0;
    if (pcName) {
        size_t uiLength = strlen(pcName);
        if (uiLength) {
            m_pcName = new char[uiLength + 1];
            strcpy(m_pcName, pcName);
        }
        if (bLoad) Load();
    }
}

Font::~Font() {
    free(g_pcSubstitutedText);
    g_uiSubstitutedTextSize = 0;
    g_pcSubstitutedText = 0;
    for (int i = 0; i < m_pData->m_iTextureCount; i++) m_aspTextures[i] = 0;
    m_spVertexColorProperty = 0;
    delete m_pData;
    m_pData = 0;
    delete m_pcName;
}

// NOT MATCHING YET (0x0040b190): 258 bytes against 256, same instructions in
// the same order. The original keeps pfWidth/pfHeight in esi/edi and the text
// and line count in edx/ebp, pushing ebx/ebp only after the height setup; ours
// loads pfWidth into edx first and the rest shifts. Tried: the rotated loop
// (this form), a local text pointer, a reference for each output, the stores
// and the widest-line local in other orders, += for the right kerning, and the
// late character read that fixed WrapTextInPlace.
void Font::GetTextExtent(const char* pcText, float* pfWidth, float* pfHeight, int iMaxLines, int iUnused, bool bUseFontSize) {
    *pfWidth = 0;
    *pfHeight = 0;
    if (bUseFontSize) *pfHeight = m_fLineHeight - m_pData->m_fFontSize;
    float fWidest = 0.0f;
    {
        while (*pcText && iMaxLines != 0) {
            if (iMaxLines > 0) iMaxLines--;
            unsigned char c = *pcText;
            if (c >= 0x80) c = g_aucFontCharMap[c];
            FontGlyph* pGlyph = &m_pData->m_aGlyphs[c];
            float fLine = pGlyph->m_fKerningLeft + pGlyph->m_fWidth + *pfWidth;
            *pfWidth = fLine;
            if (pcText[1] || *pcText == ' ') *pfWidth = fLine + pGlyph->m_fKerningRight;
            pcText++;
            if (*pcText == '\n') {
                if (fWidest < *pfWidth) fWidest = *pfWidth;
                *pfHeight += bUseFontSize ? m_pData->m_fFontSize : m_fLineHeight;
                if (iMaxLines == -2) break;
                *pfWidth = 0;
            }
        }
    }
    if (fWidest > *pfWidth) *pfWidth = fWidest;
}

int Font::WrapTextInPlace(char* pcText, unsigned int uiMaxWidth, bool bSkipMarkup, char cBreak) {
    unsigned int uiWidthAtSpace = 0;
    int iLastSpace = 0;
    unsigned int uiWidth = 0;
    int iLines = 0;
    int iLength = strlen(pcText);
    for (int i = 0; i < iLength; i++) {
        if (pcText[i] != '\n') {
            if (pcText[i] == ' ') iLastSpace = i;
            if (bSkipMarkup && (pcText[i] == '@' || pcText[i] == '#')) continue;
            unsigned char c = pcText[i];
            if (c >= 0x80) c = g_aucFontCharMap[c];
            FontGlyph* pGlyph = &m_pData->m_aGlyphs[c];
            uiWidth += (int)(pGlyph->m_fKerningRight + pGlyph->m_fWidth);
            if (iLastSpace == i) uiWidthAtSpace = uiWidth;
            if (uiWidth > uiMaxWidth && iLastSpace) {
                pcText[iLastSpace] = cBreak;
                iLastSpace = 0;
                iLines++;
                uiWidth -= uiWidthAtSpace;
            }
        } else {
            pcText[i] = cBreak;
            uiWidth = 0;
            iLastSpace = 0;
            iLines++;
        }
    }
    return iLines + 1;
}
