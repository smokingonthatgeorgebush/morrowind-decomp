// The shadow manager: switching real-time shadows on and off.
#include <game/shadow_manager.h>

void ShadowManager::SetUseRealtimeShadows(bool bUse) {
    if (m_pShadows) {
        if (!bUse) {
            if (m_bUseRealtimeShadows) {
                for (IteratedList::Node* p = m_pShadows->GetFirst(); p; p = m_pShadows->GetNext()) ((ShadowEntry*)p->m_pData)->m_bEnabled = false;
            }
        } else if (!m_bUseRealtimeShadows) {
            for (IteratedList::Node* p = m_pShadows->GetFirst(); p; p = m_pShadows->GetNext()) ((ShadowEntry*)p->m_pData)->m_bEnabled = true;
        }
    }
    m_bUseRealtimeShadows = bUse;
}
