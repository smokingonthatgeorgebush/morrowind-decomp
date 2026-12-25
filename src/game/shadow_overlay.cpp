// ShadowManager::CreateOverlay.
#include <string.h>
#include <game/empty_node.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/shadow_manager.h>
#include <game/tri_shape.h>

extern NiPoint3 g_akOverlayVertices[4];         // 0x007c7810: working name
extern unsigned short g_ausOverlayTriangles[6]; // 0x00785d38: working name

NiNode* ShadowManager::CreateOverlay() {   // 0x004357a0
    NiNode* pNode = new EmptyNode;
    NiPoint3* pVertices = (NiPoint3*)operator new(sizeof(g_akOverlayVertices));
    memcpy(pVertices, g_akOverlayVertices, sizeof(g_akOverlayVertices));
    unsigned short* pusTriangles = (unsigned short*)operator new(sizeof(g_ausOverlayTriangles));
    memcpy(pusTriangles, g_ausOverlayTriangles, sizeof(g_ausOverlayTriangles));
    TriShape* pShape = new TriShape(4, pVertices, 0, 0, 0, 2, pusTriangles, 0);
    VertexColorProperty* pVertexColor = new VertexColorProperty;
    pVertexColor->SetSourceMode(VertexColorProperty::SOURCE_IGNORE);
    pVertexColor->SetLightingMode(VertexColorProperty::LIGHTING_EMISSIVE);
    NODE_PROPERTIES(pNode)->AttachProperty(pVertexColor);
    MaterialProperty* pMaterial = new MaterialProperty;
    pMaterial->SetEmittance(NiPoint3(0.5f, 0.5f, 0.5f));
    NODE_PROPERTIES(pNode)->AttachProperty(pMaterial);
    pNode->AttachChild(pShape, true);
    NODE_PROPERTIES(pNode)->SetName("shadow overlay");
    m_pOverlayRoot->AttachChild(pNode, true);
    pNode->UpdateProperties();
    pNode->SetAppCulled(true);
    return pNode;
}
