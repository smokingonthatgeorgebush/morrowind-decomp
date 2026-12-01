// TES3::Fader: a full-screen quad faded in and out, and its queue of fades.
#include <game/fader.h>
#include <game/world_controller.h>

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

// Steps the fade; at the target it runs the callback and starts the next
// queued fade.
void Fader::UpdateForFrame() {
    int iDirection = m_iFadeDirection;
    if (!iDirection) return;
    float fAlpha = g_pWorldController->m_fDeltaTime * m_fFadeRate * iDirection + m_fCurrentAlpha;
    if ((iDirection > 0 && fAlpha >= m_fTargetAlpha) || (iDirection < 0 && fAlpha <= m_fTargetAlpha)) {
        float fTarget = m_fTargetAlpha;
        if (m_fCurrentAlpha != fTarget) UpdateMaterialProperty(fTarget);
        if (m_fCurrentAlpha <= 0.0f) Deactivate();
        if (m_pfnCallback) m_pfnCallback();
        m_iFadeDirection = 0;
        if (m_bUseQueue && m_pQueueHead) {
            FaderNode* pNode = m_pQueueHead;
            float fNextTarget = pNode->m_fTarget;
            float fDuration = pNode->m_fDuration;
            FaderCallback pfnCallback = pNode->m_pfnCallback;
            if (pNode == m_pQueueTail) {
                m_pQueueHead = 0;
                m_pQueueTail = 0;
            } else {
                m_pQueueHead = pNode->m_pNext;
            }
            if (pNode) delete pNode;
            FadeTo(fNextTarget, fDuration, pfnCallback);
        }
    } else {
        UpdateMaterialProperty(fAlpha);
    }
}

// Queues a fade to run after the current one.
void Fader::AddToQueue(float fTarget, float fDuration, FaderCallback pfnCallback) {
    FaderNode* pNode = new FaderNode;
    pNode->m_fTarget = fTarget;
    pNode->m_fDuration = fDuration;
    pNode->m_pfnCallback = pfnCallback;
    pNode->m_pNext = 0;
    if (!m_pQueueHead) m_pQueueHead = pNode;
    if (m_pQueueTail) m_pQueueTail->m_pNext = pNode;
    m_pQueueTail = pNode;
}
