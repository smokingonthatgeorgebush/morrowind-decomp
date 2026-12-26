// WaterController: the scene nodes for the ripples and the water surface.
#include <game/empty_node.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/water_controller.h>

void WaterController::CreateRippleNode(NiNode* pParent) {   // 0x0051d2f0
    if (!m_bUsePixelShader && !m_spRippleNode) {
        m_spRippleNode = new EmptyNode;
        AlphaProperty* pAlpha = new AlphaProperty;
        pAlpha->SetBlending(true);
        pAlpha->SetSourceBlend(AlphaProperty::BLEND_SRC_ALPHA);
        pAlpha->SetDestinationBlend(AlphaProperty::BLEND_INV_SRC_ALPHA);
        pAlpha->SetTesting(false);
        pAlpha->SetNoSorter(false);
        NODE_PROPERTIES(m_spRippleNode)->AttachProperty(pAlpha);
        NODE_PROPERTIES(m_spRippleNode)->SetName("Ripple Node");
        pParent->AttachChild(m_spRippleNode, true);
    }
}

// The surface is transparent, lit fully, drawn from both sides, and does not
// hide what is under it.
void WaterController::CreateWaterNode() {   // 0x0051d790
    if (!m_spWaterNode) {
        m_spWaterNode = new EmptyNode;
        AlphaProperty* pAlpha = new AlphaProperty;
        pAlpha->SetBlending(true);
        pAlpha->SetNoSorter(true);
        pAlpha->SetTesting(false);
        pAlpha->SetSourceBlend(AlphaProperty::BLEND_SRC_ALPHA);
        pAlpha->SetDestinationBlend(AlphaProperty::BLEND_INV_SRC_ALPHA);
        NODE_PROPERTIES(m_spWaterNode)->AttachProperty(pAlpha);
        m_spWaterAlpha = pAlpha;
        MaterialProperty* pMaterial = new MaterialProperty;
        pMaterial->SetAmbient(NiPoint3(1.0f, 1.0f, 1.0f));
        pMaterial->SetDiffuse(NiPoint3(1.0f, 1.0f, 1.0f));
        NODE_PROPERTIES(m_spWaterNode)->AttachProperty(pMaterial);
        ZBufferProperty* pZBuffer = new ZBufferProperty;
        pZBuffer->SetTesting(true);
        pZBuffer->SetWriting(false);
        NODE_PROPERTIES(m_spWaterNode)->AttachProperty(pZBuffer);
        StencilProperty* pStencil = new StencilProperty;
        pStencil->SetDrawMode(StencilProperty::DRAW_BOTH);
        NODE_PROPERTIES(m_spWaterNode)->AttachProperty(pStencil);
        NODE_PROPERTIES(m_spWaterNode)->SetName("Water Node");
    }
}
