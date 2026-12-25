// Element creation: the new element replaces this one or becomes its last
// child, is registered with its top-level menu unless its id is a plain one,
// and gets its id and content.
#include <stdlib.h>
#include <time.h>
#include <game/ui.h>
#include <ni/NiPoint3.h>

// GetTopLevelParent as the creators inline it.
static inline Element* TopLevelParent(Element* p) {
    while (p && p->m_pParent && p->m_pParent != g_pUIMainRoot && p->m_pParent != g_pUIHelpRoot) p = p->m_pParent;
    return p;
}

// Whether pChild is among pParent's children.
static inline bool HasChild(Element* pParent, Element* pChild) {
    for (Element** pp = pParent->m_vChildren.begin(); pp != pParent->m_vChildren.end();) {
        if (*pp++ == pChild) return true;
    }
    return false;
}

typedef void (__cdecl *ElementHandler)(Element* pElement, UI_ID idEvent, int iA, unsigned char ucType);

// CallPostSetHandler as the creators inline it.
static inline void NotifyHandler5D(Element* p, UI_ID id, int iA, unsigned char ucType) {
    if (id > (UI_ID)0x8108) {
        ElementHandler pHandler = (ElementHandler)p->GetProperty(UI_PROPERTY_POST_PROCESS_SET, 0x40, 0, 0).m_pPointer;
        if (pHandler) pHandler(p, id, iA, ucType);
    }
}

// Ids outside 0x80B4-0x8105 are announced to the top-level menu.
static inline void RegisterElement(Element* pThis, UI_ID id, Element* pElement) {
    if (id < (UI_ID)0x80B4 || id > (UI_ID)0x8105) {
        Element* pTop = TopLevelParent(pThis);
        unsigned char ucType = 8;
        if (pTop->CallPreSetHandler(id, (int)pElement, &ucType)) pTop->SetPropertyRaw(id, (int)pElement, ucType);
        pTop->CallPostSetHandler(id, (int)pElement, ucType);
    }
}

// The inherited size limits; UI_PROPERTY_INHERIT means "ask the parent", and a
// negative maximum means none.
static inline int MinWidthOf(Element* p) {
    if (p->m_pParent && p->m_iUnknown0FC == (int)UI_PROPERTY_INHERIT) return p->m_pParent->GetUnknown0FC();
    return p->m_iUnknown0FC;
}
static inline int MinHeightOf(Element* p) {
    if (p->m_pParent && p->m_iUnknown100 == (int)UI_PROPERTY_INHERIT) return p->m_pParent->GetUnknown100();
    return p->m_iUnknown100;
}
static inline int MaxWidthOf(Element* p) {
    return (p->m_pParent && p->m_iUnknown104 == (int)UI_PROPERTY_INHERIT) ? p->m_pParent->GetUnknown104()
        : (p->m_iUnknown104 >= 0 ? p->m_iUnknown104 : 0x3FFFFFFF);
}

// SetWidth and SetHeight as the creators inline them.
static inline void ClampWidth(Element* p, int iWidth) {
    if (p->m_iWidth != iWidth) p->m_bFlagSizeChanged = true;
    if (iWidth < MinWidthOf(p)) iWidth = MinWidthOf(p);
    if (iWidth > MaxWidthOf(p)) iWidth = MaxWidthOf(p);
    p->m_iWidth = iWidth;
}
static inline void ClampHeight(Element* p, int iHeight) {
    if (p->m_iHeight != iHeight) p->m_bFlagSizeChanged = true;
    if (iHeight < MinHeightOf(p)) iHeight = MinHeightOf(p);
    if (iHeight > p->GetUnknown108()) iHeight = p->GetUnknown108();
    p->m_iHeight = iHeight;
}

// The size setters as CreateImage inlines them: the inline budget is spent,
// so only the first test of each minimum is expanded.
static inline void ImageWidth(Element* p, int iWidth) {
    if (p->m_iWidth != iWidth) p->m_bFlagSizeChanged = true;
    if (iWidth < MinWidthOf(p)) iWidth = p->GetUnknown0FC();
    if (iWidth > p->GetUnknown104()) iWidth = p->GetUnknown104();
    p->m_iWidth = iWidth;
}
static inline void ImageHeight(Element* p, int iHeight) {
    if (p->m_iHeight != iHeight) p->m_bFlagSizeChanged = true;
    if (iHeight < MinHeightOf(p)) iHeight = p->GetUnknown100();
    if (iHeight > p->GetUnknown108()) iHeight = p->GetUnknown108();
    p->m_iHeight = iHeight;
}

// One colour component and the colour flag.
static inline void SetColourComponent(Element* pElement, float* pfComponent, float fValue) {
    *pfComponent = fValue;
    pElement->m_bFlagColourChanged = true;
}

// SetPaletteColour as CreateLabel inlines it.
static inline void SetPaletteColourOf(Element* pElement, UI_ID idProperty) {
    NiPoint3 kColour(0.0f, 0.0f, 0.0f);
    UI_GetPaletteColour(kColour, idProperty);
    SetColourComponent(pElement, &pElement->m_fRed, kColour.x);
    SetColourComponent(pElement, &pElement->m_fGreen, kColour.y);
    SetColourComponent(pElement, &pElement->m_fBlue, kColour.z);
}

Element* Element::CreateNif(UI_ID id, const char* pcPath, bool bReplace) {
    if (m_cTag != 'X') return 0;
    Element* pElement;
    if (bReplace) {
        pElement = this;
        bool bStamped = m_iUpdateReqTimestamp != 0;
        Element* pParent = m_pParent;
        ReleaseContents(1);
        Reinitialize();
        m_pParent = pParent;
        if (!HasChild(pParent, this)) pParent->AttachChild(this, 0);
        if (bStamped) m_iUpdateReqTimestamp = clock();
    } else {
        pElement = Element::AllocateChild();
        AttachChild(pElement, 0);
        pElement->m_iUpdateReqTimestamp = clock();
    }
    RegisterElement(this, id, pElement);
    pElement->SetMenuID(id);
    if (pElement->m_iContentType != (int)UI_PROPERTY_MODEL) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = (int)UI_PROPERTY_MODEL;
    pElement->SetIcon(pcPath);
    SetColourComponent(pElement, &pElement->m_fRed, 1.0f);
    SetColourComponent(pElement, &pElement->m_fGreen, 1.0f);
    SetColourComponent(pElement, &pElement->m_fBlue, 1.0f);
    return pElement;
}

Element* Element::CreateBlock(UI_ID id, bool bReplace) {
    if (m_cTag != 'X') return 0;
    Element* pElement;
    if (bReplace) {
        pElement = this;
        bool bStamped = m_iUpdateReqTimestamp != 0;
        Element* pParent = m_pParent;
        ReleaseContents(1);
        Reinitialize();
        m_pParent = pParent;
        if (!HasChild(pParent, this)) pParent->AttachChild(this, 0);
        if (bStamped) m_iUpdateReqTimestamp = clock();
    } else {
        pElement = Element::AllocateChild();
        AttachChild(pElement, 0);
        pElement->m_iUpdateReqTimestamp = clock();
    }
    if (id < (UI_ID)0x80B4 || id > (UI_ID)0x8105) {
        Element* pTop = TopLevelParent(this);
        unsigned char ucType = 8;
        if (pTop->CallPreSetHandler(id, (int)pElement, &ucType)) pTop->SetPropertyRaw(id, (int)pElement, ucType);
        NotifyHandler5D(pTop, id, (int)pElement, ucType);
    }
    pElement->SetMenuID(id);
    if (pElement->m_iContentType != (int)UI_PROPERTY_LAYOUT) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = (int)UI_PROPERTY_LAYOUT;
    ClampWidth(pElement, 0);
    ClampHeight(pElement, 0);
    return pElement;
}

Element* Element::CreateImage(UI_ID id, const char* pcPath, bool bReplace) {
    if (m_cTag != 'X') return 0;
    Element* pElement;
    if (bReplace) {
        pElement = this;
        bool bStamped = m_iUpdateReqTimestamp != 0;
        Element* pParent = m_pParent;
        ReleaseContents(1);
        Reinitialize();
        m_pParent = pParent;
        if (!HasChild(pParent, this)) pParent->AttachChild(this, 0);
        if (bStamped) m_iUpdateReqTimestamp = clock();
    } else {
        pElement = Element::AllocateChild();
        AttachChild(pElement, 0);
        pElement->m_iUpdateReqTimestamp = clock();
    }
    RegisterElement(this, id, pElement);
    pElement->SetMenuID(id);
    ImageWidth(pElement, 0x7FFFFFFF);
    ImageHeight(pElement, 0x7FFFFFFF);
    if (pElement->m_iContentType != (int)UI_PROPERTY_IMAGE) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = (int)UI_PROPERTY_IMAGE;
    pElement->SetIcon(pcPath);
    SetColourComponent(pElement, &pElement->m_fRed, 1.0f);
    SetColourComponent(pElement, &pElement->m_fGreen, 1.0f);
    SetColourComponent(pElement, &pElement->m_fBlue, 1.0f);
    pElement->m_bFlagExtendImageToBounds = false;
    return pElement;
}

// bBlack picks UI_PROPERTY_BLACK_COLOR for the text over UI_PROPERTY_NORMAL_COLOR.
Element* Element::CreateLabel(UI_ID id, const char* pcText, bool bBlack, bool bReplace) {
    if (m_cTag != 'X') return 0;
    Element* pElement;
    if (bReplace) {
        pElement = this;
        bool bStamped = m_iUpdateReqTimestamp != 0;
        Element* pParent = m_pParent;
        ReleaseContents(1);
        Reinitialize();
        m_pParent = pParent;
        if (!HasChild(pParent, this)) pParent->AttachChild(this, 0);
        if (bStamped) m_iUpdateReqTimestamp = clock();
    } else {
        pElement = Element::AllocateChild();
        AttachChild(pElement, 0);
        pElement->m_iUpdateReqTimestamp = clock();
    }
    RegisterElement(this, id, pElement);
    pElement->SetMenuID(id);
    pElement->SetText(pcText);
    if (pElement->m_iContentType != (int)UI_PROPERTY_TEXT) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = (int)UI_PROPERTY_TEXT;
    pElement->m_bFlagExtendImageToBounds = false;
    pElement->m_pUnknown15C = 0;
    pElement->m_bFlagContentChanged = true;
    if (bBlack) SetPaletteColourOf(pElement, (UI_ID)UI_PROPERTY_BLACK_COLOR);
    else SetPaletteColourOf(pElement, (UI_ID)UI_PROPERTY_NORMAL_COLOR);
    return pElement;
}

// bRandomColour gives the rectangle a random colour: every component is
// scaled from a third upwards, and one of them, picked at random, is zero.
Element* Element::CreateRect(UI_ID id, bool bReplace, bool bRandomColour) {
    if (m_cTag != 'X') return 0;
    Element* pElement;
    if (bReplace) {
        pElement = this;
        bool bStamped = m_iUpdateReqTimestamp != 0;
        Element* pParent = m_pParent;
        ReleaseContents(1);
        Reinitialize();
        m_pParent = pParent;
        if (!HasChild(pParent, this)) pParent->AttachChild(this, 0);
        if (bStamped) m_iUpdateReqTimestamp = clock();
    } else {
        pElement = Element::AllocateChild();
        AttachChild(pElement, 0);
        pElement->m_iUpdateReqTimestamp = clock();
    }
    RegisterElement(this, id, pElement);
    pElement->SetMenuID(id);
    ImageWidth(pElement, 100);
    ImageHeight(pElement, 100);
    if (pElement->m_iContentType != (int)UI_PROPERTY_RECT) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = (int)UI_PROPERTY_RECT;
    if (bRandomColour) {
        float fPick = rand() * (1.0f / 32767.0f);
        float fRed = rand() * (1.0f / 32767.0f) + 0.33333f;
        float fGreen = rand() * (1.0f / 32767.0f) + 0.33333f;
        float fBlue = rand() * (1.0f / 32767.0f) + 0.33333f;
        if (fPick > 0.6666f) fRed = 0.0f;
        else if (fPick > 0.3333f) fGreen = 0.0f;
        else fBlue = 0.0f;
        SetColourComponent(pElement, &pElement->m_fRed, fRed * (rand() * (1.0f / 32767.0f)));
        SetColourComponent(pElement, &pElement->m_fGreen, fGreen * (rand() * (1.0f / 32767.0f)));
        SetColourComponent(pElement, &pElement->m_fBlue, fBlue * (rand() * (1.0f / 32767.0f)));
        SetColourComponent(pElement, &pElement->m_fAlpha, 0.4f);
    }
    return pElement;
}
