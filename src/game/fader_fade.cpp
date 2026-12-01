// Fader::FadeTo, UpdateMaterialProperty and Destroy, apart from fader.cpp:
// UpdateForFrame and the destructor call them rather than inlining them.
#include <math.h>
#include <game/fader.h>
#include <game/world_controller.h>
#include <ni/NiMaterialProperty.h>

// Fades from the current alpha (or, outside queue mode, from the opposite
// end) to fTarget over fDuration seconds. In queue mode a fade already
// running queues this one instead.
void Fader::FadeTo(float fTarget, float fDuration, FaderCallback pfnCallback) {
    if (fDuration <= 0.0f) return;
    if (m_bUseQueue) {
        if (m_iFadeDirection) {
            AddToQueue(fTarget, fDuration, pfnCallback);
            return;
        }
    } else {
        if (m_iFadeDirection) return;
        m_fCurrentAlpha = fTarget == 1.0f ? 0.0f : 1.0f;
    }
    if (m_fCurrentAlpha == fTarget) return;
    m_pfnCallback = pfnCallback;
    m_iUnused24 = 0;
    m_iFadeDirection = fTarget < m_fCurrentAlpha ? -1 : 1;
    m_fFadeDuration = fDuration * 0.05f;
    m_iUnused10 = 0;
    m_fTargetAlpha = fTarget;
    m_fFadeRate = (float)fabs(m_fCurrentAlpha - fTarget) / fDuration;
    // Activate(), inlined (it lives in fader.cpp).
    if (!m_bActive) {
        m_spNode->SetAppCulled(false);
        m_spNode->Update(0.0f, false, true);
        m_spNode->UpdateProperties();
        m_spNode->UpdateEffects();
        m_bActive = true;
    }
}

// Sets the quad's alpha, clamped to 0-1 in the material (the current alpha
// keeps the value as given).
void Fader::UpdateMaterialProperty(float fAlpha) {
    m_fCurrentAlpha = fAlpha;
    float fClamped;
    if (fAlpha > 1.0f) fClamped = 1.0f;
    else if (fAlpha < 0.0f) fClamped = 0.0f;
    else fClamped = fAlpha;
    NiMaterialProperty* pMaterial = (NiMaterialProperty*)(NiProperty*)m_spGeometry->GetProperty(NiProperty::MATERIAL);
    pMaterial->m_usFlags |= 1;
    pMaterial->m_fAlpha = fClamped;
    m_spGeometry->Update(0.0f, false, true);
    m_spGeometry->UpdateProperties();
    m_spGeometry->UpdateEffects();
    m_spNode->Update(0.0f, false, true);
    m_spNode->UpdateProperties();
    m_spNode->UpdateEffects();
}

// Hides the quad, takes it out of the menu camera's scene and frees any
// queued fades.
void Fader::Destroy() {
    // Deactivate(), inlined (it lives in fader.cpp).
    if (m_bActive) {
        m_spNode->SetAppCulled(true);
        UpdateMaterialProperty(0.0f);
        m_bActive = false;
    }
    if (m_spNode) {
        g_pWorldController->m_kMenuCamera.m_spCameraRoot->DetachChild(m_spNode);
    }
    m_spNode = 0;
    m_spGeometry = 0;
    m_fCurrentAlpha = 0.0f;
    if (m_pQueueHead) {
        FaderNode* pNode = m_pQueueHead;
        do {
            FaderNode* pNext = pNode->m_pNext;
            if (pNode) delete pNode;
            pNode = pNext;
        } while (pNode);
        m_pQueueHead = 0;
        m_pQueueTail = 0;
    }
}
