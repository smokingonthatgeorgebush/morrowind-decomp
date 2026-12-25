// The scene that pictures are drawn in (the object at 0x007c6ab8). Working
// names; MWSE has none.
#include <game/empty_node.h>
#include <game/node_properties.h>
#include <game/render_properties.h>

class ImageScene {
public:
    void CreateNode();                               // 0x00414430

    char m_pad00[0x18];
    NiPointer<NiNode> m_spRoot;                      // +0x18
    int m_iUnknown1C;                                // +0x1C
    NiPointer<VertexColorProperty> m_spVertexColor;  // +0x20
    NiPointer<TexturingProperty> m_spTexturing;      // +0x24
    NiProperty* m_pUnknown28;                        // +0x28
};
MW_ASSERT_OFFSET(ImageScene, m_pUnknown28, 0x28);

void ImageScene::CreateNode() {
    m_spRoot = new EmptyNode;
    m_spTexturing = new TexturingProperty;
    m_spVertexColor = new VertexColorProperty;
    NODE_PROPERTIES(m_spRoot)->SetName("Image Root Node ");
    m_spTexturing->SetName("Image Texture Property");
    m_spVertexColor->SetName("Image VertexColorProperty");
    m_spVertexColor->SetSourceMode(VertexColorProperty::SOURCE_AMBIENT_DIFFUSE);
    NODE_PROPERTIES(m_spRoot)->AttachProperty(m_pUnknown28);
    NODE_PROPERTIES(m_spRoot)->AttachProperty(m_spVertexColor);
}
