// The picture of a UI element: a rectangle of two triangles with the element's texture on it.
#include <limits.h>
#include <game/empty_node.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/screen_polygon.h>
#include <game/texture_decals.h>
#include <game/tri_shape.h>
#include <game/ui_element_layout.h>
#include <game/ui_element_mesh.h>
#include <game/ui_element_nodes.h>
#include <game/util.h>
#include <ni/NiClasses.h>

static inline Property GetImageScale(Element* pElement) { return GetNodePlace(pElement).m_eScale; }

static inline int Scale(int i, float f) { return (int)floor(i * f + 0.5f); }

inline const char* Element::GetFilename() {
    Element* p = this;
    if (GetProperty(UI_PROPERTY_FILENAME_INHERIT, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
        for (; p && p != g_pUIMainRoot && p != g_pUIHelpRoot; p = p->m_pParent) {
            if (p->m_strFilename != g_szEmptyString) return p->m_strFilename.c_str();
        }
        return g_pUIMainRoot->m_strFilename.c_str();
    }
    return m_strFilename.c_str();
}

static inline void SetBaseClampMode(TexturingProperty* pProperty, int iMode) {
    TextureMap* pMap = pProperty->GetMaps().m_ppMaps[TexturingProperty::MAP_BASE];
    if (!pMap) {
        pMap = new TextureMap;
        pProperty->GetMaps().SetAt(TexturingProperty::MAP_BASE, pMap);
    }
    pMap->m_eClampMode = (TextureMap::ClampMode)iMode;
}

static inline void SetDarkMap(TexturingProperty* pProperty, TextureMap* pMap) {
    TextureMap* pOld = pProperty->GetMaps().m_ppMaps[1];
    if (pMap != pOld) {
        delete pOld;
        pProperty->GetMaps().SetAt(1, pMap);
    }
}

static inline void SetMapTexture(TextureMap* pMap, Texture* pTexture) { pMap->m_spTexture = pTexture; }

// Builds the rectangle for the element's texture again in place of the old one, at
// the texture's size or the element's own, times the image scale. Then it measures
// the new node for resizing it later: the corners, the texture per unit of length,
// the box and its middle. Each vertex gets the number of the quarter it is in. An
// element that was as wide or as high as its old node follows the new one.
bool Element::UpdateImageContent() {   // 0x0057dca0
    bool bVisible = m_bVisible;
    bool bVisibleAtLastUpdate = m_bVisibleAtLastUpdate;
    NiPointer<TriShape> spShape;
    if (GetFilenameString() != g_szEmptyString) LoadTexture();
    NiPointer<Texture> spTexture = *(Texture**)m_pad090;
    if (!spTexture) return false;

    unsigned short usVertices = 4;
    NiPoint3* pVertices = new NiPoint3[usVertices];
    PackedColor* pColors = new PackedColor[usVertices];
    NiPoint3* pNormals = new NiPoint3[usVertices];
    TexturePoint* pTexture = new TexturePoint[usVertices];
    int iWidth = spTexture->GetWidth();
    int iHeight = spTexture->GetHeight();
    if (GetImageScale(this) == UI_PROPERTY_TRUE) {
        iWidth = m_iWidth;
        iHeight = m_iHeight;
    }
    if (m_fImageScaleX != 0.0f) iWidth = Scale(iWidth, m_fImageScaleX);
    if (m_fImageScaleY != 0.0f) iHeight = Scale(iHeight, m_fImageScaleY);
    pVertices[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    pVertices[1] = NiPoint3(0.0f, 0.0f, -(float)iHeight);
    pVertices[2] = NiPoint3((float)iWidth, 0.0f, 0.0f);
    pVertices[3] = NiPoint3((float)iWidth, 0.0f, -(float)iHeight);
    float fRed = m_fRed;
    float fGreen = m_fGreen;
    float fBlue = m_fBlue;
    float fAlpha = m_fAlpha;
    pColors[0] = PackedColor(fRed, fGreen, fBlue, fAlpha);
    pColors[1] = PackedColor(fRed, fGreen, fBlue, fAlpha);
    pColors[2] = PackedColor(fRed, fGreen, fBlue, fAlpha);
    pColors[3] = PackedColor(fRed, fGreen, fBlue, fAlpha);
    unsigned short* pusTriangles = new unsigned short[2 * 3];
    pusTriangles[0] = 0;
    pusTriangles[1] = 1;
    pusTriangles[2] = 2;
    pusTriangles[3] = 2;
    pusTriangles[4] = 1;
    pusTriangles[5] = 3;
    spShape = new TriShape(usVertices, pVertices, pNormals, pColors, pTexture, 2, pusTriangles, 0);

    NiPointer<VertexColorProperty> spVertexColor = new VertexColorProperty;
    spVertexColor->SetSourceMode(VertexColorProperty::SOURCE_AMBIENT_DIFFUSE);
    NODE_PROPERTIES(spShape)->AttachProperty(spVertexColor);
    TexturingProperty* pTexturing = new TexturingProperty;
    pTexturing->SetBaseTexture(spTexture);
    SetBaseClampMode(pTexturing, 0);
    NODE_PROPERTIES(spShape)->AttachProperty(pTexturing);
    spShape->UpdateProperties();
    spShape->UpdateEffects();
    GetTexturePoints(spShape)[0].m_fU = 0.0f;
    GetTexturePoints(spShape)[0].m_fV = 0.0f;
    GetTexturePoints(spShape)[1].m_fU = 0.0f;
    GetTexturePoints(spShape)[1].m_fV = 1.0f;
    GetTexturePoints(spShape)[2].m_fU = 1.0f;
    GetTexturePoints(spShape)[2].m_fV = 0.0f;
    GetTexturePoints(spShape)[3].m_fU = 1.0f;
    GetTexturePoints(spShape)[3].m_fV = 1.0f;

    NiAVObject* pOldNode = m_pSceneNode;
    if (pOldNode) {
        if (GetResolvedWidth() == GetMaxX(this) - m_iNodeMinX) SetWidth(INT_MAX);
        if (GetResolvedHeight() == GetMaxY(this) - m_iNodeMinY) SetHeight(INT_MAX);
        GetNodeOrAbove(m_pParent)->DetachChild(pOldNode);
        CompactChildren(GetNodeOrAbove(m_pParent));
        if (ToNode(pOldNode)) {
            TexturingProperty* pOldTexturing = (TexturingProperty*)(NiProperty*)NODE_CHILDREN(ToNode(pOldNode))->GetAt(0)->GetProperty(PROPERTY_TEXTURING);
            if (pOldTexturing && pOldTexturing->GetMaps().m_ppMaps[1]) {
                SetMapTexture(pOldTexturing->GetMaps().m_ppMaps[1], 0);
                SetDarkMap(pOldTexturing, 0);
            }
        }
        *(NiPointer<NiAVObject>*)&m_pSceneNode = 0;
    }

    NiPointer<NiNode> spNode = new EmptyNode;
    spNode->AttachChild(spShape, true);
    *(NiPointer<NiAVObject>*)&m_pSceneNode = spNode;
    switch (GetProperty(UI_PROPERTY_JUSTIFY, 0x10, 0, 0).m_eProperty) {
    case UI_PROPERTY_RIGHT: m_fAbsolutePositionAlignY = 1.0f; break;
    case UI_PROPERTY_CENTER: m_fAbsolutePositionAlignX = 0.5f; break;
    }
    SetLocalPosition(spNode, NiPoint3::ZERO);
    NODE_PROPERTIES(spNode)->SetName(GetFilename());
    spNode->SetAppCulled(false);
    GetNodeOrAbove(m_pParent)->AttachChild(spNode, true);

    GetNodeMesh(this).m_vVertices.clear();
    GetNodeMesh(this).m_vTexturePoints.clear();
    GetNodeMesh(this).m_vTextureScales.clear();
    m_iNodeMinX = INT_MAX;
    m_iNodeMaxX = INT_MIN;
    m_iNodeMinY = INT_MAX;
    m_iNodeMaxY = INT_MIN;
    for (unsigned int i = 0; NODE_CHILDREN(spNode)->GetSize() > i; i++) {
        TriShape* pMesh = ToTriShape(NODE_CHILDREN(spNode)->GetAt(i));
        if (!pMesh) continue;
        NiPoint3* pPoints = pMesh->m_pData->m_pVertices;
        TexturePoint* pTexturePoints = GetTexturePoints(pMesh);
        float fScaleU = 0.0f;
        float fScaleV = 0.0f;
        for (int j = 0; j < GetVertexCount(pMesh); j++) {
            float fU = 0.0f;
            float fV = 0.0f;
            if (pTexturePoints) {
                fU = pTexturePoints[j].m_fU;
                fV = pTexturePoints[j].m_fV;
            }
            if ((fScaleU == 0.0f || fScaleV == 0.0f) && j + 1 < GetVertexCount(pMesh) && pTexturePoints) {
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
            int iX = Round(pPoints[j].x);
            int iY = Round(pPoints[j].z);
            NodeVertex kVertex(0, iX, iY);
            GetNodeMesh(this).m_vVertices.push_back(kVertex);
            NodeTexturePoint kPoint(fU, fV);
            GetNodeMesh(this).m_vTexturePoints.push_back(kPoint);
            m_iNodeMinX = m_iNodeMinX < iX ? m_iNodeMinX : iX;
            m_iNodeMaxX = m_iNodeMaxX > iX ? m_iNodeMaxX : iX;
            m_iNodeMinY = m_iNodeMinY < iY ? m_iNodeMinY : iY;
            m_iNodeMaxY = m_iNodeMaxY > iY ? m_iNodeMaxY : iY;
        }
        NodeTexturePoint kScale(fScaleU, fScaleV);
        GetNodeMesh(this).m_vTextureScales.push_back(kScale);
    }
    if (GetResolvedWidth() == INT_MAX) SetWidth(iWidth);
    if (GetResolvedHeight() == INT_MAX) SetHeight(iHeight);

    SetOffsetX(this, GetMinX(this));
    SetOffsetY(this, GetMaxY(this));
    int iCenterX = Round((m_iNodeMaxX - m_iNodeMinX) * 0.5f + m_iNodeMinX);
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
    ((ExtraDataNode*)spNode.m_pObject)->SetExtraData(pExtraData);
    spNode->UpdateProperties();
    spNode->UpdateEffects();
    m_bVisible = bVisible;
    m_bVisibleAtLastUpdate = bVisibleAtLastUpdate;
    m_bFlagSizeChanged = true;
    m_bFlagVisibilityChanged = true;
    m_bFlagPosChanged = true;
    return true;
}
