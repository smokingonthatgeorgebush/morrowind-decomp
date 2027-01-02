// The text of a UI element.
#include <limits.h>
#include <math.h>
#include <game/empty_node.h>
#include <game/font.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/screen_polygon.h>
#include <game/tri_shape.h>
#include <game/ui_element_layout.h>
#include <game/ui_element_mesh.h>
#include <game/ui_element_nodes.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiClasses.h>

inline const char* Element::GetText() {
    Element* p = this;
    if (GetProperty(UI_PROPERTY_TEXT_INHERIT, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
        for (; p && p != g_pUIMainRoot && p != g_pUIHelpRoot; p = p->m_pParent) {
            if (p->m_strRawText != g_szEmptyString) return p->m_strRawText.c_str();
        }
        return g_pUIMainRoot->m_strRawText.c_str();
    }
    return m_strRawText.c_str();
}

// A macro because an inline function loads the font in a different order.
#define GetFont(iFont) ((Font*)g_pWorldController->m_apFonts[iFont])

static inline float GetLineHeight(Font* pFont) { return pFont->m_fLineHeight; }
// What drawing leaves in the font. The text is measured with it.
static inline float GetTextHeight(Font* pFont) { return pFont->m_fUnknown30; }
static inline float GetFontSize(Font* pFont) { return pFont->m_pData->m_fFontSize; }
static inline void SetFontSize(Font* pFont, float fSize) { pFont->m_pData->m_fFontSize = fSize; }

static inline int Min(int a, int b) { return a < b ? a : b; }
static inline int Max(int a, int b) { return a > b ? a : b; }

static inline void SetShown(Element* pElement, bool bShown) { pElement->m_bVisible = bShown; }
static inline void SetShownAtLastUpdate(Element* pElement, bool bShown) { pElement->m_bVisibleAtLastUpdate = bShown; }
static inline void SetPosChanged(Element* pElement, bool bChanged) { pElement->m_bFlagPosChanged = bChanged; }
static inline void SetSizeChanged(Element* pElement, bool bChanged) { pElement->m_bFlagSizeChanged = bChanged; }
static inline void SetVisibilityChanged(Element* pElement, bool bChanged) { pElement->m_bFlagVisibilityChanged = bChanged; }
static inline void SetColourChanged(Element* pElement, bool bChanged) { pElement->m_bFlagColourChanged = bChanged; }

// A side's padding, or else the padding for all sides.
static inline int SidePadding(int iSide, int iAllSides) {
    if (iSide <= 0) return iAllSides;
    return iSide;
}

// Each side's border, or else the border for all sides.
static inline int BorderLeft(const Element* pElement) {
    return pElement->m_iBorderLeft > 0 ? pElement->m_iBorderLeft : pElement->m_iBorderAllSides;
}

static inline int BorderRight(const Element* pElement) {
    return pElement->m_iBorderRight > 0 ? pElement->m_iBorderRight : pElement->m_iBorderAllSides;
}

// Draws the element's text again in place of the old node, wrapped to the parent's
// width where that is needed, or takes a text that is already drawn. Then it
// measures the new node for laying out and resizing the element: the corners, the
// texture per unit of length, the box and its middle. Each vertex gets the number
// of the quarter it is in. While drawing, the first font has its full line height
// unless the element uses the paragraph height.
bool Element::UpdateTextContent(NiAVObject* pText) {   // 0x0057c3e0
    bool bVisible = m_bVisible;
    bool bVisibleAtLastUpdate = m_bVisibleAtLastUpdate;
    int iFont = (int)m_pUnknown15C;
    PackedColor kColor(m_fRed, m_fGreen, m_fBlue, m_fAlpha);
    NiNode* pNode = 0;
    float fFontSize = GetFont(0)->m_pData->m_fFontSize;
    Property eHeight = GetProperty(UI_PROPERTY_USE_PARAGRAPH_HEIGHT, 0x10, 0, 0).m_eProperty;
    if (eHeight != UI_PROPERTY_TRUE
        && GetProperty(UI_PROPERTY_USE_PARAGRAPH_HEIGHT, 0x10, 0, 0).m_eProperty != UI_PROPERTY_MIN) {
        SetFontSize(GetFont(0), GetLineHeight(GetFont(0)));
    }

    if (!pText) {
        Element* pParent = m_pParent;
        int iWidth = pParent->GetMaxWidth();
        if (pParent->GetProperty(UI_PROPERTY_WRAP_TEXT, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE
            || GetProperty(UI_PROPERTY_WRAP_TEXT, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
            iWidth = pParent->GetResolvedWidth();
        }
        if (!iWidth) iWidth = INT_MAX;
        iWidth -= SidePadding(pParent->m_iPaddingLeft, pParent->m_iPaddingAllSides)
            + SidePadding(pParent->m_iPaddingRight, pParent->m_iPaddingAllSides);
        iWidth -= BorderLeft(this) + BorderRight(this);
        float fX = 0.0f;
        int iAlign = 1;
        Property eJustify = GetProperty(UI_PROPERTY_JUSTIFY, 0x10, 0, 0).m_eProperty;
        if (eJustify == UI_PROPERTY_CENTER) {
            iAlign = 2;
            fX = iWidth * 0.5f;
        } else if (eJustify == UI_PROPERTY_RIGHT) {
            iAlign = 3;
            fX = (float)iWidth;
        }
        std::string strText(GetText());
        if (strText.size() == 0) strText = " ";
        float fTextWidth;
        float fTextHeight;
        GetFont(iFont)->GetTextExtent(strText.c_str(), &fTextWidth, &fTextHeight, -1, (float)INT_MAX, false);
        float fWidth = (float)iWidth;
        if (fTextWidth < fWidth && GetProperty(UI_PROPERTY_USE_PARAGRAPH_HEIGHT, 0x10, 0, 0).m_eProperty != UI_PROPERTY_TRUE
            && GetProperty(UI_PROPERTY_USE_PARAGRAPH_HEIGHT, 0x10, 0, 0).m_eProperty != UI_PROPERTY_MIN) {
            pText = (NiAVObject*)GetFont(iFont)->DrawText(fX, 0.0f, 0.0f, strText.c_str(), iAlign, (int)&kColor, true);
        } else {
            pText = (NiAVObject*)GetFont(iFont)->DrawWrappedText(fX, 0.0f, 0.0f, fWidth, strText.c_str(), iAlign, (int)&kColor, true);
        }
        if (pText) {
            pNode = new EmptyNode;
            pNode->AttachChild(pText, true);
        }
    } else {
        pNode = ToNode(pText);
        if (!pNode) {
            pNode = new EmptyNode;
            pNode->AttachChild(pText, true);
        }
    }
    if (!pNode) {
        SetFontSize(GetFont(0), fFontSize);
        return false;
    }

    if (m_pSceneNode) {
        GetNodeOrAbove(m_pParent)->DetachChild(m_pSceneNode);
        CompactChildren(GetNodeOrAbove(m_pParent));
        *(NiPointer<NiAVObject>*)&m_pSceneNode = 0;
    }
    *(NiPointer<NiAVObject>*)&m_pSceneNode = pNode;
    NODE_PROPERTIES(pNode)->SetName(GetText());
    pNode->SetAppCulled(false);
    GetNodeOrAbove(m_pParent)->AttachChild(pNode, true);
    SetLocalPosition(pNode, NiPoint3(0.0f, 0.0f, 0.0f));

    GetNodeMesh(this).m_vVertices.clear();
    GetNodeMesh(this).m_vTexturePoints.clear();
    GetNodeMesh(this).m_vTextureScales.clear();
    m_iNodeMinX = INT_MAX;
    m_iNodeMaxX = INT_MIN;
    m_iNodeMinY = INT_MAX;
    m_iNodeMaxY = INT_MIN;
    for (unsigned int i = 0; NODE_CHILDREN(pNode)->GetSize() > i; i++) {
        TriShape* pMesh = ToTriShape(NODE_CHILDREN(pNode)->GetAt(i));
        if (!pMesh) continue;
        NiPoint3* pPoints = pMesh->m_pData->m_pVertices;
        TexturePoint* pTexturePoints = GetTexturePoints(pMesh);
        int iVertices = GetVertexCount(pMesh);
        float fScaleU = 0.0f;
        float fScaleV = 0.0f;
        for (int j = 0; j < iVertices; j++) {
            float fU = 0.0f;
            float fV = 0.0f;
            if (pTexturePoints) {
                fU = pTexturePoints[j].m_fU;
                fV = pTexturePoints[j].m_fV;
            }
            if ((fScaleU == 0.0f || fScaleV == 0.0f) && j + 1 < iVertices && pTexturePoints) {
                if (fScaleU == 0.0f) {
                    float fLength = pPoints[j].x - pPoints[j + 1].x;
                    if (fLength > 0.0001f) fScaleU = (fU - pTexturePoints[j + 1].m_fU) / fLength;
                }
                if (fScaleU == 0.0f) {
                    float fLength = pPoints[j + 1].x - pPoints[j].x;
                    if (fLength > 0.0001f) fScaleU = (pTexturePoints[j + 1].m_fU - fU) / fLength;
                }
                if (fScaleV == 0.0f) {
                    float fLength = pPoints[j].z - pPoints[j + 1].z;
                    if (fLength > 0.0001f) fScaleV = (fV - pTexturePoints[j + 1].m_fV) / fLength;
                }
                if (fScaleV == 0.0f) {
                    float fLength = pPoints[j + 1].z - pPoints[j].z;
                    if (fLength > 0.0001f) fScaleV = (pTexturePoints[j + 1].m_fV - fV) / fLength;
                }
            }
            if (fabs(fScaleU) != fabs(fScaleV)) {
                fScaleU = 0.0f;
                fScaleV = 0.0f;
            }
            int iX = Round(pPoints[j].x);
            int iY = Round(pPoints[j].z);
            GetNodeMesh(this).m_vVertices.push_back(NodeVertex(0, iX, iY));
            GetNodeMesh(this).m_vTexturePoints.push_back(NodeTexturePoint(fU, fV));
            m_iNodeMinX = Min(m_iNodeMinX, iX);
            m_iNodeMaxX = Max(m_iNodeMaxX, iX);
            m_iNodeMinY = Min(m_iNodeMinY, iY);
            m_iNodeMaxY = Max(m_iNodeMaxY, iY);
        }
        GetNodeMesh(this).m_vTextureScales.push_back(NodeTexturePoint(fScaleU, fScaleV));
    }
    SetWidth(GetMaxX(this) - GetMinX(this));
    int iHeight = (int)GetTextHeight(GetFont(iFont));
    if (GetProperty(UI_PROPERTY_USE_PARAGRAPH_HEIGHT, 0x10, 0, 0).m_eProperty != UI_PROPERTY_MIN) {
        iHeight += (int)floor(GetLineHeight(GetFont(iFont)) - GetFontSize(GetFont(iFont)) + 1.5f);
    }
    SetHeight(iHeight);

    SetOffsetX(this, GetMinX(this));
    SetOffsetY(this, GetMaxY(this));
    // The cast is needed: it decides where the rounding starts.
    int iCenterX = Round((float)((GetMaxX(this) - m_iNodeMinX) * 0.5f) + GetMinX(this));
    int iCenterY = Round((GetMaxY(this) - m_iNodeMinY) * 0.5f + m_iNodeMinY);
    SetNodeOffsetX(this, iCenterX);
    SetNodeOffsetY(this, iCenterY);
    for (unsigned int k = 0; k < GetNodeMesh(this).m_vVertices.size(); k++) {
        int iX = GetNodeMesh(this).m_vVertices[k].GetX();
        int iY = GetNodeMesh(this).m_vVertices[k].GetY();
        if (StaysInside(iX, iY, INT_MIN, iCenterX, INT_MIN, iCenterY)) GetNodeMesh(this).m_vVertices[k].SetCorner(1);
        if (StaysInside(iX, iY, INT_MIN, iCenterX, iCenterY - 1, INT_MAX)) GetNodeMesh(this).m_vVertices[k].SetCorner(2);
        if (StaysInside(iX, iY, iCenterX - 1, INT_MAX, INT_MIN, iCenterY)) GetNodeMesh(this).m_vVertices[k].SetCorner(3);
        if (StaysInside(iX, iY, iCenterX - 1, INT_MAX, iCenterY - 1, INT_MAX)) GetNodeMesh(this).m_vVertices[k].SetCorner(4);
    }

    ElementExtraData* pExtraData = new ElementExtraData(this);
    SetElementExtraData(this, pExtraData);
    ((ExtraDataNode*)pNode)->SetExtraData(pExtraData);
    pNode->UpdateProperties();
    pNode->UpdateEffects();
    SetShown(this, bVisible);
    SetShownAtLastUpdate(this, bVisibleAtLastUpdate);
    SetPosChanged(this, true);
    SetSizeChanged(this, true);
    SetVisibilityChanged(this, true);
    SetColourChanged(this, false);
    SetFontSize(GetFont(0), fFontSize);
    return true;
}
