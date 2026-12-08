// Splitting a script's source into command lines and naming their commands.
#include <ctype.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x004fce50): 306 bytes against 307. The original keeps
// &m_acCommandBuffer in ebp and has no zero register, and gives each of the two
// appends its own block. Tried: both spellings of the increment and of the
// flag's order, three shapes of the comment loop, and a goto past the "\n" test.
bool ScriptCompiler::ReadLine() {
    m_pcCommandIterator = m_pcCommand;
    m_iCommandIndex = 0;
    m_iUnknown068 = 0;
    memset(m_acCommandBuffer, 0, sizeof(m_acCommandBuffer));
    m_iCurrentLine++;
    bool bLeading = true;
    char c;
    for (;;) {
        while ((c = *m_pcCommand++) != 0) {
            if (c == '\r') break;
            if (c == ';') {
                while (c != '\n') {
                    c = *m_pcCommand++;
                    if (!c) goto endOfText;
                }
                break;
            }
            if (m_iUnknown068 + 1 >= 0x200) {
                ReportScriptError(this, "Script %s\nLine %d too long in script", &m_kScriptHeader, m_iCurrentLine);
            }
            if (isalnum(c) || c == '"') {
                m_acCommandBuffer[m_iUnknown068] = c;
                bLeading = false;
                m_iUnknown068 = m_iUnknown068 + 1;
            } else if (!bLeading) {
                m_acCommandBuffer[m_iUnknown068] = c;
                m_iUnknown068++;
            }
        }
        if (c && *m_pcCommand == '\n') m_pcCommand++;
    endOfText:
        if (!bLeading) {
            while (m_iUnknown068 && (m_acCommandBuffer[m_iUnknown068 - 1] == ' ' || m_acCommandBuffer[m_iUnknown068 - 1] == '\t')) {
                m_iUnknown068--;
                m_acCommandBuffer[m_iUnknown068] = 0;
            }
            if (m_iUnknown068) return true;
        } else if (!c) {
            return false;
        }
        m_iCurrentLine++;
        m_pcCommandIterator = m_pcCommand;
        m_iUnknown068 = 0;
        memset(m_acCommandBuffer, 0, sizeof(m_acCommandBuffer));
    }
}
