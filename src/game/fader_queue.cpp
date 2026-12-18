// Fader: taking the next queued fade, and jumping to the end of the running
// one. Function names are working names.
#include <game/fader.h>

// A queued fade, copied out before its node is freed.
struct FaderFade {
    float m_fDuration;
    float m_fTarget;
};

static inline FaderNode* UnlinkQueueHead(Fader* pFader) {
    FaderNode* pNode = pFader->m_pQueueHead;
    if (pNode == pFader->m_pQueueTail) {
        pFader->m_pQueueHead = 0;
        pFader->m_pQueueTail = 0;
    } else {
        pFader->m_pQueueHead = pNode->m_pNext;
    }
    return pNode;
}

void Fader::StartNextFade() {   // 0x0040a1d0
    FaderNode* pNode = m_pQueueHead;
    if (pNode) {
        FaderFade kFade;
        kFade.m_fTarget = pNode->m_fTarget;
        kFade.m_fDuration = pNode->m_fDuration;
        FaderCallback pfnCallback = pNode->m_pfnCallback;
        FaderNode* pOld = UnlinkQueueHead(this);
        if (pOld) delete pOld;
        FadeTo(kFade.m_fTarget, kFade.m_fDuration, pfnCallback);
    }
}

void Fader::FinishFade() {   // 0x004097c0
    if (m_iFadeDirection) {
        float fTarget = m_fTargetAlpha;
        if (m_fCurrentAlpha != fTarget) {
            UpdateMaterialProperty(fTarget);
        }
        if (m_fCurrentAlpha <= 0.0f && m_bActive) {
            m_spNode->SetAppCulled(true);
            UpdateMaterialProperty(0.0f);
            m_bActive = false;
        }
        if (m_pfnCallback) m_pfnCallback();
        bool bUseQueue = m_bUseQueue;
        m_iFadeDirection = 0;
        if (bUseQueue) StartNextFade();
    }
}
