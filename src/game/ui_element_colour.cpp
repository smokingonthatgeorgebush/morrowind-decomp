// UI element colour and content flags (0x0057f3f0-0x0057f610).
#include <game/ui.h>
#include <ni/NiPoint3.h>
#include <ni/NiAVObject.h>

void Element::SetSceneNodeCulled(bool bShown) {
    NiAVObject* pNode = m_pSceneNode;
    Element* pParent = m_pParent;
    if (pNode && pParent && pParent->m_iMinWidth < pParent->m_iMaxWidth &&
        pParent->m_iMinHeight < pParent->m_iMaxHeight) {
        pNode->SetAppCulled(!bShown);
        return;
    }
    for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); ) (*pp++)->SetSceneNodeCulled(bShown);
}

void Element::SetContentChangedForType(bool bChanged, Property idProperty) {
    if (idProperty == (Property)0x80B4 || m_iContentType == idProperty) m_bFlagContentChanged = bChanged;
    Element** pp = m_vChildren.begin();
    Element** ppEnd = m_vChildren.end();
    while (pp != ppEnd) (*pp++)->SetContentChangedForType(bChanged, idProperty);
}

void Element::SetColourFloat(float fRed, float fGreen, float fBlue, float fAlpha) {
    m_fRed = fRed;
    m_fGreen = fGreen;
    m_fBlue = fBlue;
    m_bFlagColourChanged = true;
    if (fAlpha >= 0.0f) {
        m_fAlpha = fAlpha;
        m_bFlagColourChanged = true;
    }
}

void Element::SetColour(int iRed, int iGreen, int iBlue, float fAlpha) {
    m_bFlagColourChanged = true;
    m_fRed = iRed * (1.0f / 255.0f);
    m_fGreen = iGreen * (1.0f / 255.0f);
    m_fBlue = iBlue * (1.0f / 255.0f);
    if (fAlpha >= 0.0f) {
        m_fAlpha = fAlpha;
        m_bFlagColourChanged = true;
    }
}

// The original goes through the x87 stack for these copies.
static inline void CopyFloat(float& fTo, float fFrom) { fTo = fFrom; }

void Element::SetPaletteColour(UI_ID idProperty) {
    NiPoint3 kColour(0.0f, 0.0f, 0.0f);
    UI_GetPaletteColour(kColour, idProperty);
    CopyFloat(m_fRed, kColour.x);
    CopyFloat(m_fGreen, kColour.y);
    m_bFlagColourChanged = true;
    CopyFloat(m_fBlue, kColour.z);
}

void Element::UpdateSceneNodeIfShown(bool bUpdate) {
    if (m_pParent == g_pUIMainRoot || m_pParent == g_pUIHelpRoot || bUpdate) {
        NiAVObject* pNode = m_pSceneNode;
        if (pNode && m_bVisible && !pNode->GetAppCulled()) pNode->Update(0.0f, false, true);
    }
}

void Element::UpdateAbsolutePosition() {
    if (m_bVisible && m_pParent) {
        Element* pParent = m_pParent;
        int iOldX = m_iAbsoluteX;
        int iOldY = m_iAbsoluteY;
        m_iAbsoluteX = pParent->m_iAbsoluteX + m_iPositionX;
        m_iAbsoluteY = pParent->m_iAbsoluteY + m_iPositionY;
        if (iOldX != m_iAbsoluteX || iOldY != m_iAbsoluteY || pParent->m_bFlagPosChanged) m_bFlagPosChanged = true;
        for (Element** pp = m_vChildren.begin(); pp != m_vChildren.end(); ) (*pp++)->UpdateAbsolutePosition();
    }
}
