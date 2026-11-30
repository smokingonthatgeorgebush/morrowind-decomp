// TES3::Reference: the action attachment's flags and target, and the script
// variables.
#include <game/item_data.h>
#include <game/reference.h>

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
