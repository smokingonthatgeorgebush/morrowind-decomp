// Fader::SetColor and WorldControllerRenderTarget::InitPicking. They share a file
// because of the order: once AlphaProperty's functions are compiled, as they
// are by SetColor, the compiler knows that they throw nothing and leaves out
// the exception states in InitPicking, as in the original.
#include <game/fader.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/render_target.h>
#include <game/vector3.h>

// An additive fader brightens what is behind it, as the sun's glare does.
void Fader::SetColor(Vector3 kColor, bool bAdditive) {   // 0x0040a230
    if (m_spGeometry) {
        NiPointer<MaterialProperty> spMaterial = (MaterialProperty*)(NiProperty*)m_spGeometry->GetProperty(PROPERTY_MATERIAL);
        if (spMaterial) {
            spMaterial->SetAmbient(*(NiPoint3*)&kColor);
            spMaterial->SetDiffuse(*(NiPoint3*)&kColor);
            spMaterial->SetEmittance(*(NiPoint3*)&kColor);
            spMaterial = 0;
        }
        NiPointer<AlphaProperty> spAlpha = (AlphaProperty*)(NiProperty*)m_spGeometry->GetProperty(PROPERTY_ALPHA);
        if (spAlpha) {
            if (bAdditive) {
                spAlpha->SetSourceBlend(AlphaProperty::BLEND_SRC_ALPHA);
                spAlpha->SetDestinationBlend(AlphaProperty::BLEND_ONE);
            } else {
                spAlpha->SetSourceBlend(AlphaProperty::BLEND_SRC_ALPHA);
                spAlpha->SetDestinationBlend(AlphaProperty::BLEND_INV_SRC_ALPHA);
            }
            spAlpha = 0;
        }
        m_spGeometry->Update(0.0f, false, true);
        m_spGeometry->UpdateProperties();
        m_spGeometry->UpdateEffects();
        m_spNode->Update(0.0f, false, true);
        m_spNode->UpdateProperties();
        m_spNode->UpdateEffects();
    }
}

// Blends so that what is drawn replaces what was there, alpha included.
void WorldControllerRenderTarget::InitPicking() {   // 0x0042ff50
    if (!m_bPickingReady) {
        m_bPickingReady = true;
        m_pucPickPixels = new unsigned char[m_iHeight * m_iWidth];
        m_pSavedMaterials = new IteratedList;
        m_pSavedAlphas = new IteratedList;
        m_spPickAlpha = new AlphaProperty;
        m_spPickAlpha->SetBlending(true);
        m_spPickAlpha->SetSourceBlend(AlphaProperty::BLEND_ONE);
        m_spPickAlpha->SetDestinationBlend(AlphaProperty::BLEND_ZERO);
        m_spPickVertexColor = new VertexColorProperty;
        m_spPickVertexColor->SetSourceMode(VertexColorProperty::SOURCE_IGNORE);
    }
}
