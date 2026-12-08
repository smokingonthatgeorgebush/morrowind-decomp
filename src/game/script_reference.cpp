// The "object->" prefix of a script command.
#include <ctype.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/world_controller.h>

void ScriptCompiler::ParseReference() {
    m_pReference = 0;
    for (int i = 0; i < m_iUnknown068; i++) {
        if (m_acCommandBuffer[i] == g_pcScriptReferenceOperator[0]
            && m_acCommandBuffer[i + 1] == g_pcScriptReferenceOperator[1]) {
            int iLength = 3;
            m_acCommandBuffer[i] = 0;
            i--;
            if (m_acCommandBuffer[i] == '"') {
                do {
                    i--;
                    iLength++;
                } while (i && m_acCommandBuffer[i] != '"');
            } else {
                do {
                    i--;
                    iLength++;
                } while (i && (isalnum(m_acCommandBuffer[i]) || m_acCommandBuffer[i] == '.'
                               || m_acCommandBuffer[i] == '-' || m_acCommandBuffer[i] == '_'));
            }
            m_iCommandIndex = i;
            ParseArgument();
            if (!_stricmp(m_acTokenBuffer, "Player")) {
                m_pReference = g_pWorldController->GetMobilePlayer()->m_pReference;
            } else {
                m_pReference = g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer);
            }
            if (!m_pReference) {
                ReportScriptError(this, "Script %s\nLine %d function reference object \"%s\" not found.", &m_kScriptHeader, m_iCurrentLine, m_acTokenBuffer);
            }
            strcpy(&m_acCommandBuffer[i], &m_acCommandBuffer[i + iLength]);
            m_iUnknown068 -= iLength;
            m_iCommandIndex = 0;
            return;
        }
    }
}
