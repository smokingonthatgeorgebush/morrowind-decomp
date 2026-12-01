// Dialogue text.
#include <stdlib.h>
#include <mw/common.h>

struct DialogueText {
    char* m_pcText;
    int m_iUnknown4;
    int m_iUnknown8;
};

class DialogueInfo {
public:
    void UnloadId();
    char m_pad00[0x10];
    DialogueText* m_pText;   // +0x10
};

void DialogueInfo::UnloadId() {
    if (m_pText) {
        free(m_pText->m_pcText);
        m_pText->m_pcText = 0;
        m_pText->m_iUnknown4 = 0;
        m_pText->m_iUnknown8 = 0;
        delete m_pText;
        m_pText = 0;
    }
}
