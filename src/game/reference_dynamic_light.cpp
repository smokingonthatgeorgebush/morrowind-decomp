// Giving a reference a dynamic light. Working names.
#include <game/reference.h>
#include <ni/NiLight.h>

// MWSE's LightAttachmentNode: the light attachment's data with the field
// after the light. Here its destructor is inlined, so it is left implicit.
struct LightAttachmentNode {
    NiPointer<NiLight> m_spLight;   // +0x00
    float m_fFlickerPhase;          // +0x04
};

struct LightAttachment : public Attachment {
    LightAttachment(LightAttachmentNode* pData) {
        m_iType = ATTACHMENT_LIGHT;
        m_pNext = 0;
        m_pData = pData;
    }
};

static inline Attachment* FindAttachment(Reference* pReference, int iType) {
    for (Attachment* p = pReference->m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

static inline Attachment* SetLightData(Reference* pReference, LightAttachmentNode* pData) {
    Attachment* p = FindAttachment(pReference, ATTACHMENT_LIGHT);
    if (p) {
        delete (LightAttachmentNode*)p->m_pData;
        p->m_pData = pData;
        return p;
    }
    p = new LightAttachment(pData);
    pReference->AppendAttachment(p);
    return p;
}

// Attaches the light, replacing any earlier one; the phase restarts at 1.
void Reference::SetAttachedDynamicLight(NiLight* pLight) {   // 0x004eb690
    Attachment* p = FindAttachment(this, ATTACHMENT_LIGHT);
    if (p) {
        ((LightAttachmentNode*)p->m_pData)->m_spLight = 0;
    } else {
        p = SetLightData(this, new LightAttachmentNode);
    }
    ((LightAttachmentNode*)p->m_pData)->m_spLight = pLight;
    ((LightAttachmentNode*)p->m_pData)->m_fFlickerPhase = 1.0f;
}
