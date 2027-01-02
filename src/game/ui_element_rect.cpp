// The plain rectangle of a UI element.
#include <limits.h>
#include <game/empty_node.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/screen_polygon.h>
#include <game/tri_shape.h>
#include <game/ui_element_layout.h>
#include <game/ui_element_mesh.h>
#include <game/ui_element_nodes.h>
#include <game/util.h>
#include <ni/NiClasses.h>

// Builds a rectangle of 100 by 100 units in the element's colour again in place of
// the old one. Then it measures the new node for resizing it later: the corners,
// the box and its middle. Each vertex gets the number of the quarter it is in. An
// element that was as wide or as high as its old node follows the new one.
bool Element::UpdateRectContent() {   // 0x0057d170
    bool bVisible = m_bVisible;
    bool bVisibleAtLastUpdate = m_bVisibleAtLastUpdate;
    NiPointer<TriShape> spShape;

    unsigned short usVertices = 4;
    NiPoint3* pVertices = new NiPoint3[usVertices];
    PackedColor* pColors = new PackedColor[usVertices];
    NiPoint3* pNormals = new NiPoint3[usVertices];
    TexturePoint* pTexture = new TexturePoint[usVertices];
    pVertices[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    pVertices[1] = NiPoint3(0.0f, 0.0f, -100.0f);
    pVertices[2] = NiPoint3(100.0f, 0.0f, 0.0f);
    pVertices[3] = NiPoint3(100.0f, 0.0f, -100.0f);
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
    spShape->UpdateProperties();
    spShape->UpdateEffects();

    NiAVObject* pOldNode = m_pSceneNode;
    if (pOldNode) {
        if (GetResolvedWidth() == GetMaxX(this) - m_iNodeMinX) SetWidth(INT_MAX);
        if (GetResolvedHeight() == GetMaxY(this) - m_iNodeMinY) SetHeight(INT_MAX);
        GetNodeOrAbove(m_pParent)->DetachChild(pOldNode);
        CompactChildren(GetNodeOrAbove(m_pParent));
        *(NiPointer<NiAVObject>*)&m_pSceneNode = 0;
    }

    NiPointer<NiNode> spNode = new EmptyNode;
    spNode->AttachChild(spShape, true);
    *(NiPointer<NiAVObject>*)&m_pSceneNode = spNode;
    NODE_PROPERTIES(spNode)->SetName(((std::string*)m_aName)->c_str());
    spNode->SetAppCulled(false);
    GetNodeOrAbove(m_pParent)->AttachChild(spNode, true);
    ResetLocalPosition(spNode);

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
        for (int j = 0; j < GetVertexCount(pMesh); j++) {
            int iX = Round(pPoints[j].x);
            int iY = Round(pPoints[j].z);
            GetNodeMesh(this).m_vVertices.push_back(NodeVertex(0, iX, iY));
            GetNodeMesh(this).m_vTexturePoints.push_back(NodeTexturePoint(0.0f, 0.0f));
            m_iNodeMinX = m_iNodeMinX < iX ? m_iNodeMinX : iX;
            m_iNodeMaxX = m_iNodeMaxX > iX ? m_iNodeMaxX : iX;
            m_iNodeMinY = m_iNodeMinY < iY ? m_iNodeMinY : iY;
            m_iNodeMaxY = m_iNodeMaxY > iY ? m_iNodeMaxY : iY;
        }
        GetNodeMesh(this).m_vTextureScales.push_back(NodeTexturePoint(0.0f, 0.0f));
    }
    if (GetResolvedWidth() == INT_MAX) SetWidth(m_iNodeMaxX - m_iNodeMinX);
    if (GetResolvedHeight() == INT_MAX) SetHeight(m_iNodeMaxY - m_iNodeMinY);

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
