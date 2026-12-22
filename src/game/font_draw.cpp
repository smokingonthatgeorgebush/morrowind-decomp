// Drawing text wrapped to a width.
#include <stdlib.h>
#include <string.h>
#include <game/font.h>
#include <game/mobile.h>
#include <game/reference.h>

int Font::DrawWrappedText(float fX, float fY, float fZ, float fWrapWidth, const char* pcText, int iFlags, int iUnknown, bool bUseFontSize) {
    if (!pcText || !*pcText) return 0;
    free(g_pcSubstitutedText);
    g_uiSubstitutedTextSize = strlen(pcText) + 1;
    g_pcSubstitutedText = (char*)malloc(g_uiSubstitutedTextSize);
    strcpy(g_pcSubstitutedText, pcText);
    WrapTextInPlace(g_pcSubstitutedText, (int)fWrapWidth, false, '\n');
    int iResult = DrawText(fX, fY, fZ, g_pcSubstitutedText, iFlags, iUnknown, bUseFontSize);
    free(g_pcSubstitutedText);
    g_uiSubstitutedTextSize = 0;
    g_pcSubstitutedText = 0;
    return iResult;
}

int Font::DrawWrappedMarkupText(void* pUnknown, MobileActor* pMobile, float fX, float fY, float fZ, float fWrapWidth, char* pcText, int iFlags, int iUnknown, void* pUnknown2, bool bUseFontSize) {
    if (!pcText || !*pcText) return 0;
    SubstituteTextMacros((Actor*)pMobile->m_pReference->m_pBaseObject, pcText);
    WrapTextInPlace(g_pcSubstitutedText, (int)fWrapWidth, true, '\n');
    return DrawMarkupText(pUnknown, pMobile, fX, fY, fZ, g_pcSubstitutedText, iFlags, iUnknown, pUnknown2, bUseFontSize);
}
