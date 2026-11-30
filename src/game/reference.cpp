// TES3::Reference: the action attachment's flags and target.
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
