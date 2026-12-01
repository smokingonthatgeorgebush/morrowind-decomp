// TES3::Reference: construction, attachments (action, light, leveled base,
// variables).
#include <string.h>
#include <game/item_data.h>
#include <game/reference.h>
#include <ni/NiNode.h>

Reference::Reference() {
    memset(&m_pBaseObject, 0, 0x1C);   // base object, orientation, position
    m_pAttachments = 0;
    m_kObjectType.m_iType = 0x52464552;   // REFR
    m_uiSourceID = 0;
    m_uiTargetID = 0;
    m_spSceneCollisionRoot = 0;
    SetSharedStrings(true);
}

// NOT MATCHING YET (0x004e4c10): right shape; the original keeps the
// attachment in edi and its type in esi (ours swaps them).
void Reference::RemoveAttachment(Attachment* pAttachment) {
    Attachment* pPrev = 0;
    for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == pAttachment->m_iType) {
            if (pPrev) {
                pPrev->m_pNext = pAttachment->m_pNext;
                delete pAttachment;
                return;
            }
            break;
        }
        pPrev = p;
    }
    m_pAttachments = pAttachment->m_pNext;
    delete pAttachment;
}

// NOT MATCHING YET (0x004e50f0): inlines RemoveAttachment; the original saves
// edi only on the found path and loads the type before the loop.
void Reference::DeleteDynamicLightAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) {
        LightAttachmentData* pData = (LightAttachmentData*)p->m_pData;
        if (pData) delete pData;
        RemoveAttachment(p);
    }
}

Reference* Reference::GetActionReference() {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) return 0;
    return p->m_pReference;
}

void Reference::ClearActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = FUN_004e5480();
    p->m_uiFlags &= ~uiFlag;
}

void Reference::SetActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = FUN_004e5480();
    p->m_uiFlags |= uiFlag;
}

void Reference::SetActionReference(Reference* pReference) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = FUN_004e5480();
    p->m_pReference = pReference;
}

// Without an action attachment the flags read as 1.
bool Reference::TestActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    unsigned int uiFlags = p ? p->m_uiFlags : 1;
    return (uiFlags & uiFlag) ? true : false;
}

// The variables attachment holds the reference's ItemData.
ScriptVariables* Reference::GetScriptVariables() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) {
        ItemData* pData = (ItemData*)p->m_pData;
        if (pData) return pData->m_pVariables;
    }
    return 0;
}

Reference* Reference::GetLeveledBaseReference() {
    Attachment* p = GetAttachment(ATTACHMENT_LEVELED_BASE);
    int iType = m_pBaseObject->m_kObjectType.Get();
    if ((iType == 0x41455243 /* CREA */ || iType == 0x4356454C /* LEVC */ || iType == 0x5F43504E /* NPC_ */) && p) {
        return (Reference*)p->m_pData;
    }
    return 0;
}

void Reference::DetachDynamicLightFromAffectedNodes() {
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) {
        NiLight* pLight = ((LightAttachmentData*)p->m_pData)->m_pLight;
        if (pLight) FUN_004d3360(pLight);
    }
}
