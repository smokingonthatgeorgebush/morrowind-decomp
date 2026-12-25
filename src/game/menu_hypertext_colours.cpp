// Taking a palette colour as a hypertext element's colour for one state.
// Function names are working names.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartHyperText_disabled;   // 0x007d7cf4
extern UI_ID g_idPartHyperText_last_link;   // 0x007d7ce8
extern UI_ID g_idPartHyperText_plain_text;   // 0x007d7ce0
extern UI_ID g_idPartHyperText_over_green;   // 0x007d7c88
extern UI_ID g_idPartHyperText_idle_color;   // 0x007d7c8a
extern UI_ID g_idPartHyperText_over_red;   // 0x007d7cb0
extern UI_ID g_idPartHyperText_idle_alpha;   // 0x007d7cb8
extern UI_ID g_idPartHyperText_pressed_color;   // 0x007d7cba
extern UI_ID g_idPartHyperText_pressed_blue;   // 0x007d7cc8
extern UI_ID g_idPartHyperText_idle_green;   // 0x007d7cea
extern UI_ID g_idPartHyperText_idle_red;   // 0x007d7d14
extern UI_ID g_idPartHyperText_over_blue;   // 0x007d7d2c
extern UI_ID g_idPartHyperText_pressed_green;   // 0x007d7d4c
extern UI_ID g_idPartHyperText_pressed_alpha;   // 0x007d7d54
extern UI_ID g_idPartHyperText_pressed_red;   // 0x007d7d64
extern UI_ID g_idPartHyperText_over_color;   // 0x007d7d9c
extern UI_ID g_idPartHyperText_over_alpha;   // 0x007d7d9e
extern UI_ID g_idPartHyperText_idle_blue;   // 0x007d7da0

static inline void UI_SetStateValue(Element* pElement, Property eProperty, float fValue) {
    float fCopy = fValue;
    pElement->SetProperty(eProperty, *(PropertyValue*)&fCopy, 2);
}

bool __cdecl UI_HyperTextSetColour(Element* pElement, UI_ID idProperty, UI_ID idPalette, unsigned char ucType) {   // 0x00640c50
    Element* pText = pElement->FindPartRootOrComponent((UI_ID)UI_PROPERTY_NULL);
    if ((ucType & 0x7F) == 0x10) {
        if (idProperty == g_idPartHyperText_idle_color || idProperty == g_idPartHyperText_over_color || idProperty == g_idPartHyperText_pressed_color) {
            float fRed = pText->m_fRed;
            float fGreen = pText->m_fGreen;
            float fBlue = pText->m_fBlue;
            if (idProperty == g_idPartHyperText_idle_color) {
                pText->SetPaletteColour(idPalette);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_idle_red, pText->m_fRed);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_idle_green, pText->m_fGreen);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_idle_blue, pText->m_fBlue);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_idle_alpha, pText->m_fAlpha);
            } else if (idProperty == g_idPartHyperText_over_color) {
                pText->SetPaletteColour(idPalette);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_over_red, pText->m_fRed);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_over_green, pText->m_fGreen);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_over_blue, pText->m_fBlue);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_over_alpha, pText->m_fAlpha);
            } else if (idProperty == g_idPartHyperText_pressed_color) {
                pText->SetPaletteColour(idPalette);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_pressed_red, pText->m_fRed);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_pressed_green, pText->m_fGreen);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_pressed_blue, pText->m_fBlue);
                UI_SetStateValue(pText, (Property)(unsigned short)g_idPartHyperText_pressed_alpha, pText->m_fAlpha);
            }
            pText->SetColourFloat(fRed, fGreen, fBlue, -1.0f);
        }
    }
    return true;
}

// The element the menu input controller watches for the pointer. The third
// member is never set here, as in the original.
struct UI_HoverWatch {
    Element* m_pElement;
    void* m_pfnHandler;
    int m_iUnknown08;
};

class UI_HoverInput {
public:
    void WatchPointer(UI_HoverWatch kWatch);        // 0x0058e7d0: working name
};

bool __cdecl UI_HyperTextMouseMove(Element* pElement, int iEvent, int iX, int iY, Element* pSource);   // 0x00640fb0

static inline PropertyValue UI_NullValue() {
    PropertyValue kValue;
    kValue.m_pPointer = 0;
    return kValue;
}

static inline float UI_GetStateValue(Element* pElement, const PropertyKey& kKey) {
    return pElement->GetProperty(kKey, 2, 0, 0).m_fFloat;
}

static inline void UI_ApplyIdleColour(Element* pLink, Element* pText) {
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_idle_red;
        pLink->m_fRed = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey;
        kKey.m_id = g_idPartHyperText_idle_green;
        pLink->m_fGreen = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_idle_blue;
        pLink->m_fBlue = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_idle_alpha;
        pLink->m_fAlpha = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
}

static inline void UI_RestoreIdleColour(Element* pLink, Element* pText) {
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_idle_red;
        pLink->m_fRed = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey;
        kKey.m_id = g_idPartHyperText_idle_green;
        pLink->m_fGreen = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_idle_blue;
        pLink->m_fBlue = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    pLink->m_fAlpha = pText->GetPropertyFloat((unsigned short)g_idPartHyperText_idle_alpha, 0);
    pLink->m_bFlagColourChanged = true;
}

static inline void UI_ApplyOverColour(Element* pLink, Element* pText) {
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_over_red;
        pLink->m_fRed = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_over_green;
        pLink->m_fGreen = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_over_blue;
        pLink->m_fBlue = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
    {
        PropertyKey kKey;
        kKey.m_id = g_idPartHyperText_over_alpha;
        pLink->m_fAlpha = UI_GetStateValue(pText, kKey);
        pLink->m_bFlagColourChanged = true;
    }
}

// Sets an element property; used with a link element or 0.
class UI_LinkHolder {
public:
    void SetLink(UI_ID idProperty, Element* pLink);    // 0x00642400: working name
    void ClearLink(UI_ID idProperty, int iValue);      // 0x0050fc30: working name
};

// NOT MATCHING YET (0x00640fb0): 670 bytes against 662; the original has the result flag in
// ebx before the link comparison. Tried flag placements, null value forms and early returns.
bool __cdecl UI_HyperTextMouseMove(Element* pElement, int iEvent, int iX, int iY, Element* pSource) {   // 0x00640fb0
    PropertyKey kDisabled = *(PropertyKey*)&g_idPartHyperText_disabled;
    if (pSource->GetProperty(kDisabled, 0x10, 0, 0).m_eProperty == (Property)0x80BD) return true;
    Element* pText = pElement->FindPartRootOrComponent((UI_ID)UI_PROPERTY_NULL);
    Element* pPlain = pText->Get58(g_idPartHyperText_plain_text);
    PropertyKey kLast = *(PropertyKey*)&g_idPartHyperText_last_link;
    Element* pLast = (Element*)pText->GetProperty(kLast, 8, 0, 0).m_pPointer;
    Element* pLink = pPlain->FindLinkAt(iX, iY);
    bool bResult = true;
    if (pLink != pLast) {
        if (pLast && pLast->GetProperty(UI_PROPERTY_IDLE, 0x10, 0, 0).m_eProperty != (Property)0x80B4) {
            pText->GetTopLevelParent();
            UI_RestoreIdleColour(pLast, pText);
            ((UI_LinkHolder*)pText)->ClearLink(g_idPartHyperText_last_link, 0);
            pLast->UpdateSceneColour();
            pLast->UpdateSceneNodeIfShown(false);
        }
        if (pLink && pLink->GetProperty(*(PropertyKey*)&g_idPartHyperText_disabled, 0x10, 0, 0).m_eProperty != (Property)0x80BD
            && pLink->GetProperty(UI_PROPERTY_OVER, 0x10, 0, 0).m_eProperty != (Property)0x80B4) {
            pText->GetTopLevelParent();
            UI_ApplyOverColour(pLink, pText);
            ((UI_LinkHolder*)pText)->SetLink(g_idPartHyperText_last_link, pLink);
            pLink->UpdateSceneColour();
            pLink->UpdateSceneNodeIfShown(false);
        }
    } else {
        pText->SetProperty((Property)(unsigned short)g_idPartHyperText_last_link, UI_NullValue(), bResult);
    }
    return bResult;
}

bool __cdecl UI_HyperTextMouseEnter(Element* pElement, int iEvent, int iX, int iY) {   // 0x00641250
    Element* pText = pElement->FindPartRootOrComponent((UI_ID)UI_PROPERTY_NULL);
    Element* pPlain = pText->Get58(g_idPartHyperText_plain_text);
    UI_HoverWatch kWatch;
    kWatch.m_pElement = pText;
    kWatch.m_pfnHandler = (void*)UI_HyperTextMouseMove;
    ((UI_HoverInput*)g_pWorldController->m_pMenuController->m_pMenuInputController)->WatchPointer(kWatch);
    Element* pLink = pPlain->FindLinkAt(iX, iY);
    bool bResult = true;
    if (!pLink) {
        PropertyKey kLast = *(PropertyKey*)&g_idPartHyperText_last_link;
        pLink = (Element*)pText->GetProperty(kLast, 8, 0, 0).m_pPointer;
        if (pLink) {
            pText->GetTopLevelParent();
            UI_ApplyIdleColour(pLink, pText);
            pText->SetProperty((Property)(unsigned short)g_idPartHyperText_last_link, UI_NullValue(), 1);
            pLink->UpdateSceneColour();
            pLink->UpdateSceneNodeIfShown(false);
        }
    } else {
        PropertyKey kDisabled = *(PropertyKey*)&g_idPartHyperText_disabled;
        if (pLink->GetProperty(kDisabled, 0x10, 0, 0).m_eProperty == (Property)0x80BD) return true;
        pText->GetTopLevelParent();
        UI_ApplyIdleColour(pLink, pText);
        pText->SetProperty((Property)(unsigned short)g_idPartHyperText_last_link, UI_NullValue(), 1);
        pLink->UpdateSceneColour();
        pLink->UpdateSceneNodeIfShown(false);
    }
    return bResult;
}
