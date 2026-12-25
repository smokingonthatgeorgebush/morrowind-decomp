// The volume a mesh's shadow fills. Working names; MWSE has none.
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/tri_shape.h>
#include <ni/NiNode.h>

struct NamedObject {
    const char* GetName();              // 0x006ea1b0
};

class ShadowVolume {
public:
    void CreateMesh(int iUnknown);      // 0x00436de0
    void FillMesh(int iUnknown);        // 0x00436f80

    int m_iUnknown00;                   // +0x00
    NiNode* m_pParent;                  // +0x04
    NiAVObject* m_pSource;              // +0x08: what casts the shadow
    char m_pad0C[0x2C - 0x0C];
    TriShape* m_pShape;                 // +0x2C
    char m_pad30[0x38 - 0x30];
    unsigned short m_usTriangles;       // +0x38: of the source
};
MW_ASSERT_OFFSET(ShadowVolume, m_usTriangles, 0x38);

// Room for eight triangles' worth of vertices and nine triangles for each one
// of the source. The volume hides behind other things but hides none itself.
void ShadowVolume::CreateMesh(int iUnknown) {
    if (!m_pShape) {
        NiPoint3* pVertices = new NiPoint3[m_usTriangles * 24 + 1];
        unsigned short* pusTriangles = new unsigned short[m_usTriangles * 27 + 1];
        m_pShape = new TriShape(m_usTriangles * 24, pVertices, 0, 0, 0, m_usTriangles * 9, pusTriangles, 0);
        NODE_PROPERTIES(m_pShape)->SetName(((NamedObject*)m_pSource)->GetName());
        m_pParent->AttachChild(m_pShape, true);
        m_pShape->SetPropagationMode(0);
        ZBufferProperty* pZBuffer = new ZBufferProperty;
        pZBuffer->SetTesting(true);
        pZBuffer->SetWriting(false);
        NODE_PROPERTIES(m_pShape)->AttachProperty(pZBuffer);
        m_pShape->UpdateProperties();
    }
    FillMesh(iUnknown);
}
