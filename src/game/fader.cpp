// TES3::Fader: a full-screen quad faded in and out.
#include <game/fader.h>

Fader::Fader(int iUnknown1, int iUnknown2) {
    FUN_00409ae0(iUnknown1, iUnknown2);
}

Fader::~Fader() {
    FUN_0040a0b0();
}

void Fader::Activate() {
    if (!m_bActive) {
        m_spNode->SetAppCulled(false);
        m_spNode->Update(0.0f, false, true);
        m_spNode->UpdateProperties();
        m_spNode->UpdateEffects();
        m_bActive = true;
    }
}

void Fader::Deactivate() {
    if (m_bActive) {
        m_spNode->SetAppCulled(true);
        UpdateMaterialProperty(0.0f);
        m_bActive = false;
    }
}
