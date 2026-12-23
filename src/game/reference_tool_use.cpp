// Whether a probe or lockpick does anything on a reference. Working name.
#include <game/item_data.h>
#include <game/object.h>
#include <game/reference.h>

static inline Attachment* FindAttachment(Reference* pReference, int iType) {
    for (Attachment* p = pReference->m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

// Ensure the variables attachment has instanced script data.

// A probe needs a trap and a lockpick a locked lock with a level; either
// way the tool must still have uses left.
bool Reference::CanUseLockTool(BaseObject* pTool, ItemData* pItemData) {   // 0x004eb0d0
    Attachment* pLock = FindAttachment(this, ATTACHMENT_LOCK);
    switch (pTool->m_kObjectType.Get()) {
    case 'BORP':
        if (pLock && ((LockData*)pLock->m_pData)->m_pTrap && pItemData && pItemData->m_iCondition) return true;
        break;
    case 'KCOL':
        if (pLock) {
            LockData* pData = (LockData*)pLock->m_pData;
            if (pData->m_iLevel > 0 && pItemData && pItemData->m_iCondition && (pData->m_iLocked & 1)) return true;
        }
        break;
    }
    return false;
}
