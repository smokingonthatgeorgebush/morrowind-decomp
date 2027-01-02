// The model of a UI element.
#include <limits.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/mesh_data.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/screen_polygon.h>
#include <game/string_buffer.h>
#include <game/tri_shape.h>
#include <game/ui_element_layout.h>
#include <game/ui_element_mesh.h>
#include <game/ui_element_nodes.h>
#include <game/util.h>
#include <ni/NiClasses.h>

inline const char* Element::GetFilename() {
    Element* p = this;
    if (GetPropertyShort(UI_PROPERTY_FILENAME_INHERIT, 0) == UI_PROPERTY_TRUE) {
        for (; p && p != g_pUIMainRoot && p != g_pUIHelpRoot; p = p->m_pParent) {
            if (p->m_strFilename != g_szEmptyString) return p->m_strFilename.c_str();
        }
        return g_pUIMainRoot->m_strFilename.c_str();
    }
    return m_strFilename.c_str();
}

static inline NiNode* ToNodeOrNull(NiAVObject* pObject) {
    if (pObject) return (NiNode*)(((KindOfObject*)pObject)->IsKindOf(&NiNode::m_RTTI) ? pObject : 0);
    return 0;
}

static inline NonDynamicData* GetGameData() { return g_pDataHandler->m_pNonDynamicData; }

// Loads the element's model again in place of the old one, as a copy of its own. Then
// it measures the new node for resizing it later: the corners, the texture per unit
// of length, the box and its middle. Each vertex gets the number of the quarter it is
// in. An element that was as wide or as high as its old node follows the new one.
bool Element::UpdateModelContent() {   // 0x0057b880
    bool bVisible = m_bVisible;
    bool bVisibleAtLastUpdate = m_bVisibleAtLastUpdate;
    NiAVObject* pOldNode = m_pSceneNode;
    if (pOldNode) {
        if (GetResolvedWidth() == GetMaxX(this) - m_iNodeMinX) SetWidth(INT_MAX);
        if (GetResolvedHeight() == GetMaxY(this) - m_iNodeMinY) SetHeight(INT_MAX);
        GetNodeOrAbove(m_pParent)->DetachChild(pOldNode);
        CompactChildren(GetNodeOrAbove(m_pParent));
        char* pcPath = g_kThreadSafeStringBuffer.GetSecondary();
        strncpy(pcPath, NODE_PROPERTIES(pOldNode)->GetName(), 511);
        GetGameData()->GetMeshData()->ReleasePath(pcPath);
        *(NiPointer<NiAVObject>*)&m_pSceneNode = 0;
    }
    if (GetFilenameString().empty()) return false;

    NiPointer<NiNode> spNode = GetGameData()->GetMeshData()->LoadMesh(GetFilename());
    if (!spNode) return false;
    NODE_PROPERTIES(spNode)->SetName(GetFilename());
    NiPointer<NiAVObject> spCopy = g_pDataHandler->CopyNode(spNode);
    spNode = ToNodeOrNull(spCopy);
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
            GetNodeMesh(this).m_vVertices.push_back(NodeVertex(0, iX, iY));
            GetNodeMesh(this).m_vTexturePoints.push_back(NodeTexturePoint(fU, fV));
            m_iNodeMinX = m_iNodeMinX < iX ? m_iNodeMinX : iX;
            m_iNodeMaxX = m_iNodeMaxX > iX ? m_iNodeMaxX : iX;
            m_iNodeMinY = m_iNodeMinY < iY ? m_iNodeMinY : iY;
            m_iNodeMaxY = m_iNodeMaxY > iY ? m_iNodeMaxY : iY;
        }
        GetNodeMesh(this).m_vTextureScales.push_back(NodeTexturePoint(fScaleU, fScaleV));
    }
    if (GetResolvedWidth() == INT_MAX) SetWidth(GetMaxX(this) - m_iNodeMinX);
    if (GetResolvedHeight() == INT_MAX) SetHeight(GetMaxY(this) - m_iNodeMinY);

    m_iCachedOffsetX = m_iNodeMinX;
    m_iCachedOffsetY = m_iNodeMaxY;
    int iCenterX = Round((GetMaxX(this) - m_iNodeMinX) * 0.5f + GetMinX(this));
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
    m_bFlagPosChanged = true;
    m_bFlagSizeChanged = true;
    m_bFlagVisibilityChanged = true;
    return true;
}
