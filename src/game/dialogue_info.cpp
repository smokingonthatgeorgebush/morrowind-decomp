// TES3::DialogueInfo: dropping the load-time links.
#include <stdlib.h>
#include <game/dialogue.h>

void DialogueInfo::UnloadId() {
    if (m_pLoadLinkNode) {
        free(m_pLoadLinkNode->m_pcName);
        m_pLoadLinkNode->m_pcName = 0;
        m_pLoadLinkNode->m_pcPrevious = 0;
        m_pLoadLinkNode->m_pcNext = 0;
        delete m_pLoadLinkNode;
        m_pLoadLinkNode = 0;
    }
}
