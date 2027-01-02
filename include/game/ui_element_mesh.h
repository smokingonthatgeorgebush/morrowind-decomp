// The scene node an element shows, and what the element keeps of its meshes. Included by
// the functions that build the node for a text, a picture, a model or a rectangle.
#ifndef GAME_UI_ELEMENT_MESH_H
#define GAME_UI_ELEMENT_MESH_H

#include <math.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/point_argument.h>
#include <game/tri_shape.h>
#include <game/ui_element_layout.h>
#include <ni/NiClasses.h>

// A corner of an element's scene node, in whole units of the element.
struct NodeVertex {
    bool operator==(const NodeVertex&) const;
    bool operator<(const NodeVertex&) const;

    NodeVertex(unsigned char ucCorner, int iX, int iY) { m_ucCorner = ucCorner; m_iX = iX; m_iY = iY; }
    int GetX() const { return m_iX; }
    int GetY() const { return m_iY; }
    void SetCorner(unsigned char ucCorner) { m_ucCorner = ucCorner; }

    unsigned char m_ucCorner;   // +0x00: 1 to 4 for the corner it belongs to, 0 for none
    int m_iX;                   // +0x04
    int m_iY;                   // +0x08
};

struct NodeTexturePoint {
    bool operator==(const NodeTexturePoint&) const;
    bool operator<(const NodeTexturePoint&) const;

    NodeTexturePoint(float fU, float fV) { m_fU = fU; m_fV = fV; }

    float m_fU;
    float m_fV;
};

// What is kept of the scene node's meshes. ui.h still has it as m_pad040.
struct ElementNodeMesh {
    std::vector<NodeVertex> m_vVertices;              // +0x40
    std::vector<NodeTexturePoint> m_vTexturePoints;   // +0x50
    std::vector<NodeTexturePoint> m_vTextureScales;   // +0x60: texture per unit of length, one for each mesh
};

static inline ElementNodeMesh& GetNodeMesh(Element* pElement) { return *(ElementNodeMesh*)pElement->m_pad040; }

// The extra data of a scene node that belongs to an element.
class StreamedBase {
public:
    StreamedBase();                             // 0x006c5790
    virtual ~StreamedBase();                    // 0x006c5820
    char m_pad04[0x10];
};

class ElementExtraData : public StreamedBase {
public:
    ElementExtraData(Element* pElement) { m_pElement = pElement; }
    virtual ~ElementExtraData();
    Element* m_pElement;                        // +0x14
};

struct ExtraDataNode {
    void SetExtraData(ElementExtraData* pData);   // 0x006ea220
};

static inline int Round(float f) { return (int)floor(f + 0.5f); }

// The member itself, which can be a property, unlike what GetResolvedWidth returns.
static inline int GetOwnWidth(Element* pElement) { return pElement->m_iWidth; }
static inline int GetOwnHeight(Element* pElement) { return pElement->m_iHeight; }

inline void Element::SetWidth(int iWidth) {
    if (GetOwnWidth(this) != iWidth) m_bFlagSizeChanged = true;
    if (iWidth < GetMinWidth()) iWidth = GetMinWidth();
    if (iWidth > GetMaxWidth()) iWidth = GetMaxWidth();
    m_iWidth = iWidth;
}

inline void Element::SetHeight(int iHeight) {
    if (GetOwnHeight(this) != iHeight) m_bFlagSizeChanged = true;
    if (iHeight < GetMinHeight()) iHeight = GetMinHeight();
    if (iHeight > GetMaxHeight()) iHeight = GetMaxHeight();
    m_iHeight = iHeight;
}

static inline NiNode* ToNode(NiAVObject* pObject) {
    return (NiNode*)(((KindOfObject*)pObject)->IsKindOf(&NiNode::m_RTTI) ? pObject : 0);
}

static inline TriShape* ToTriShape(NiAVObject* pObject) {
    if (pObject) return (TriShape*)(((KindOfObject*)pObject)->IsKindOf(&NiTriShape::m_RTTI) ? pObject : 0);
    return 0;
}

static inline TriShapeData* GetData(TriShape* pShape) { return pShape->m_pData; }
static inline TexturePoint* GetTexturePoints(TriShape* pShape) { return *(TexturePoint**)GetData(pShape)->m_pad28; }
static inline unsigned short GetVertexCount(TriShape* pShape) { return GetData(pShape)->m_usVertices; }

// Whether moving a point into a rectangle leaves it where it is.
static inline bool StaysInside(int& iX, int& iY, int iMinX, int iMaxX, int iMinY, int iMaxY) {
    int iOldX = iX;
    int iOldY = iY;
    if (iX < iMinX) iX = iMinX;
    if (iX > iMaxX) iX = iMaxX;
    if (iY < iMinY) iY = iMinY;
    if (iY > iMaxY) iY = iMaxY;
    if (iOldX != iX || iOldY != iY) {
        iX = iOldX;
        iY = iOldY;
        return false;
    }
    return true;
}

static inline void SetLocalPosition(NiAVObject* pObject, const NiPoint3& kPosition) {
    CopyPoint((NiPoint3*)((char*)pObject + 0x30), &kPosition);
}

static inline void ResetLocalPosition(NiAVObject* pObject) { SetLocalPosition(pObject, NiPoint3(0.0f, 0.0f, 0.0f)); }

static inline int GetMinX(Element* pElement) { return pElement->m_iNodeMinX; }
static inline int GetMaxX(Element* pElement) { return pElement->m_iNodeMaxX; }
static inline int GetMaxY(Element* pElement) { return pElement->m_iNodeMaxY; }
static inline void SetOffsetX(Element* pElement, int i) { pElement->m_iCachedOffsetX = i; }
static inline void SetOffsetY(Element* pElement, int i) { pElement->m_iCachedOffsetY = i; }
static inline void SetNodeOffsetX(Element* pElement, int i) { pElement->m_iNodeOffsetX = i; }
static inline void SetNodeOffsetY(Element* pElement, int i) { pElement->m_iNodeOffsetY = i; }
static inline void SetElementExtraData(Element* pElement, ElementExtraData* pData) { pElement->m_pExtraData = pData; }

#endif
