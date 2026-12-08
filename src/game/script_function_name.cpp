// Looking a command line's first word up in the command name tables.
#include <string.h>
#include <game/script.h>

int ScriptCompiler::ParseFunctionName() {
    if (ReadLine()) {
        ParseReference();
        int iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\n%s\r\nCould not parse this line.", &m_kScriptHeader, m_iCurrentLine, &m_acCommandBuffer[m_iCommandIndex]);
            return 0xFFFF;
        }
        int i;
        for (i = 0; i < 66; i++) {
            if (!_stricmp(g_akScriptStatements[i].m_pcName, m_acTokenBuffer)
                || !_stricmp(g_akScriptStatements[i].m_pcShortName, m_acTokenBuffer)) {
                return g_akScriptStatements[i].m_iOpCode;
            }
        }
        for (i = 0; i < 445; i++) {
            if (!_stricmp(g_akScriptFunctions[i].m_pcName, m_acTokenBuffer)
                || !_stricmp(g_akScriptFunctions[i].m_pcShortName, m_acTokenBuffer)) {
                return g_akScriptFunctions[i].m_iOpCode;
            }
        }
        ReportScriptError(this, "Script %s\nScript command \"%s\" not found on line %d.\r\n%s", &m_kScriptHeader, m_acTokenBuffer, m_iCurrentLine, &m_acCommandBuffer[m_iCommandIndex - iLength]);
    }
    return 0xFFFF;
}
