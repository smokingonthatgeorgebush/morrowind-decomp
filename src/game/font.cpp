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

void Font::GetTextExtent(const char* pcText, float* pfWidth, float* pfHeight, int iMaxLines, float fUnusedWidth, bool bUseFontSize) {
    *pfWidth = 0;
    *pfHeight = 0;
    if (bUseFontSize) *pfHeight = m_fLineHeight - m_pData->m_fFontSize;
    float fWidest = 0.0f;
    const char* pcCursor = pcText;
    while (*pcCursor && iMaxLines != 0) {
        if (iMaxLines > 0) iMaxLines--;
        unsigned char c = *pcCursor;
        if (c >= 0x80) c = g_aucFontCharMap[c];
        FontGlyph* pGlyph = &m_pData->m_aGlyphs[c];
        float fLine = pGlyph->m_fKerningLeft + pGlyph->m_fWidth + *pfWidth;
        *pfWidth = fLine;
        if (pcCursor[1] || *pcCursor == ' ') *pfWidth = fLine + pGlyph->m_fKerningRight;
        pcCursor++;
        if (*pcCursor == '\n') {
            if (fWidest < *pfWidth) fWidest = *pfWidth;
            // Separate updates give the height pointer the original EDI allocation.
            if (bUseFontSize) {
                *pfHeight += m_pData->m_fFontSize;
            } else {
                *pfHeight += m_fLineHeight;
            }
            if (iMaxLines == -2) break;
            *pfWidth = 0;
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
