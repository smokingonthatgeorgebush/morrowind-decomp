// TES3::Reference script data: make sure the variables attachment of a
// reference has instanced ItemData for its base object's script.
#include <game/actor.h>
#include <game/item_data.h>
#include <game/reference.h>
#include <game/script.h>

// Built by the reference's variables setup; the call is out of line.
ItemData* FUN_004e7750(BaseObject* pObject);

// The original inlined Reference::GetAttachment at every call here; spell
// the search out so this unit reproduces that (the out-of-line copy lives
// in reference.cpp).
static inline Attachment* FindAttachment(Reference* pReference, int iType) {
    for (Attachment* p = pReference->m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

// Ensure the variables attachment has instanced script data.
void Reference::EnsureScriptDataIsInstanced() {
    Attachment* pAttachment = FindAttachment(this, ATTACHMENT_VARIABLES);
    bool bDeleted = (m_uiObjectFlags >> 5) & 1;
    if (bDeleted) return;
    if (pAttachment && ((ItemData*)pAttachment->m_pData)->m_pScript) return;
    BaseObject* pBaseObject = m_pBaseObject;
    Script* pScript = pBaseObject->GetScript();
    if (!pScript) goto tail;
    if (!pAttachment) {
        if (m_pBaseObject) {
            Attachment* pOld = FindAttachment(this, ATTACHMENT_VARIABLES);
            if (pOld) {
                ItemData* pOldData = (ItemData*)pOld->m_pData;
                if (pOldData) delete pOldData;
                RemoveAttachment(pOld);
            }
            SetAttachedItemData(FUN_004e7750(m_pBaseObject));
        }
        pAttachment = FindAttachment(this, ATTACHMENT_VARIABLES);
    }
    ((ItemData*)pAttachment->m_pData)->m_pScript = pScript;
    if (((ItemData*)pAttachment->m_pData)->m_pScript) {
        ((ItemData*)pAttachment->m_pData)->m_pVariables =
            ((Script*)((ItemData*)pAttachment->m_pData)->m_pScript)->FUN_004ff600();
    }
tail:
    int iType = pBaseObject->m_kObjectType.Get();
    if (iType == 0x41455243 || iType == 0x544E4F43 || iType == 0x5F43504E) {
        ((Actor*)pBaseObject)->m_kInventory.FUN_0049a2b0();
    }
}
