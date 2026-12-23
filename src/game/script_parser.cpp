// The parts of the script compiler that read ahead: counting the lines of a
// block, and reading the next argument of a command.
#include <ctype.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/world_controller.h>

// Compiles a whole command text (the console and dialogue results). False when
// a command fails.
bool ScriptCompiler::Compile(const char* pcText) {
    m_iCurrentLine = 0;
    m_iCompiledScriptLength = 0;
    m_kScriptHeader.m_uiDataSize = 0;
    *(int*)m_pucScriptBuffer = 0;
    m_pcCommandIterator = pcText;
    m_pcCommand = pcText;
    int iFunction = ParseFunctionName();
    if (iFunction == 0xFFFF) return true;
    while (iFunction != 0xFFFF) {
        if (!compileFunction(iFunction)) return false;
        if (m_pcCommand - pcText >= strlen(pcText)) break;
        iFunction = ParseFunctionName();
        if (DAT_007cec0c != 2 && iFunction == 0xFFFF) return false;
    }
    m_kScriptHeader.m_uiDataSize = m_iCompiledScriptLength;
    return true;
}

// Counts the commands up to the matching "elseif", "else" or "endif", and
// goes back to where it started.
int ScriptCompiler::ParseExpression() {
    const char* pcCommand = m_pcCommand;
    int iLine = m_iCurrentLine;
    int iCount = 0;
    int iDepth = 0;
    bool bDone = false;
    while (!bDone) {
        switch (ParseFunctionName()) {
        case 0x102:   // short, long and float compile to nothing
        case 0x103:
        case 0x104:
            break;
        case 0x106:   // if
            iCount++;
            iDepth++;
            if (iDepth >= 10) {
                ReportScriptError(this, "Script %s\nMax nesting of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
                return -1;
            }
            break;
        case 0x107:   // else
        case 0x108:   // elseif
            if (!iDepth) {
                bDone = true;
                break;
            }
            iCount++;
            break;
        case 0x109:   // endif
            if (!iDepth) {
                bDone = true;
                break;
            }
            iDepth--;
            iCount++;
            break;
        case 0xFFFF:
            ReportScriptError(this, "Script %s\nMiss matched if/else/endif starting on line %d.", m_kScriptHeader.m_szName, iLine);
            return -1;
        default:
            iCount++;
            break;
        }
    }
    m_iCurrentLine = iLine;
    m_pcCommand = pcCommand;
    return iCount;
}

// The same for "while" and "endwhile".
int ScriptCompiler::ParseFloatExpression() {
    const char* pcCommand = m_pcCommand;
    int iLine = m_iCurrentLine;
    int iCount = 0;
    int iDepth = 0;
    bool bDone = false;
    while (!bDone) {
        switch (ParseFunctionName()) {
        case 0x102:
        case 0x103:
        case 0x104:
            break;
        case 0x10a:   // while
            iCount++;
            iDepth++;
            if (iDepth >= 10) {
                ReportScriptError(this, "Script %s\nMax nesting of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
                return -1;
            }
            break;
        case 0x10b:   // endwhile
            if (!iDepth) {
                bDone = true;
                break;
            }
            iDepth--;
            break;
        case 0xFFFF:
            ReportScriptError(this, "Script %s\nMiss matched while/endwhile starting on line %d.", m_kScriptHeader.m_szName, iLine);
            return -1;
        default:
            iCount++;
            break;
        }
    }
    m_iCurrentLine = iLine;
    m_pcCommand = pcCommand;
    return iCount;
}

static inline bool HasMatchedQuotes(const char* pcChar) {
    int iQuotes = 0;
    while (*pcChar) {
        if (*pcChar == '"') iQuotes++;
        pcChar++;
    }
    return iQuotes >= 2 && !(iQuotes & 1);
}

// Copies the next argument of the command to m_acTokenBuffer and returns its
// length. An "object." prefix is resolved into m_pTargetReference or
// m_pTargetObject and left out.
int ScriptCompiler::ParseArgument() {
    while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') m_iCommandIndex++;
    int iLength = 0;
    if (m_acCommandBuffer[m_iCommandIndex] == '"') {
        if (!HasMatchedQuotes(&m_acCommandBuffer[m_iCommandIndex])) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return 0;
        }
        char* pcStart = strchr(&m_acCommandBuffer[m_iCommandIndex], '"');
        *pcStart = ' ';
        char* pcEnd = strchr(&m_acCommandBuffer[m_iCommandIndex], '"');
        *pcEnd = 0;
        strcpy(m_acTokenBuffer, pcStart + 1);
        iLength = strlen(m_acTokenBuffer);
        *pcStart = '"';
        *pcEnd = '"';
        m_iCommandIndex += iLength + 2;
        if (m_acCommandBuffer[m_iCommandIndex] == '.') {
            m_iCommandIndex++;
            if (!_stricmp(m_acTokenBuffer, "Player")) m_pTargetReference = g_pWorldController->GetMobilePlayer()->m_pReference;
            else {
                NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
                m_pTargetReference = pData->FindFirstInstanceOfObjectId(m_acTokenBuffer);
            }
            if (!m_pTargetReference) {
                m_pTargetObject = g_pDataHandler->m_pNonDynamicData->FindScriptByName(m_acTokenBuffer);
                if (!m_pTargetObject) {
                    ReportScriptError(this, "Script %s\nObject/Script ID \"%s\" not found on line %d.", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                    return 0;
                }
            }
            iLength = 0;
        }
        m_acTokenBuffer[iLength] = 0;
    }
    if (!iLength) {
        while (isalnum(m_acCommandBuffer[m_iCommandIndex]) || m_acCommandBuffer[m_iCommandIndex] == '.' || m_acCommandBuffer[m_iCommandIndex] == '-' || m_acCommandBuffer[m_iCommandIndex] == '_') {
            m_acTokenBuffer[iLength] = m_acCommandBuffer[m_iCommandIndex];
            iLength++;
            m_iCommandIndex++;
            if (m_acTokenBuffer[iLength - 1] == '.' && isalpha(m_acTokenBuffer[0])) {
                m_acTokenBuffer[iLength - 1] = 0;
                if (!_stricmp(m_acTokenBuffer, "Player")) m_pTargetReference = g_pWorldController->GetMobilePlayer()->m_pReference;
                else {
                NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
                m_pTargetReference = pData->FindFirstInstanceOfObjectId(m_acTokenBuffer);
            }
                if (!m_pTargetReference) {
                    m_pTargetObject = g_pDataHandler->m_pNonDynamicData->FindScriptByName(m_acTokenBuffer);
                    if (!m_pTargetObject) {
                        ReportScriptError(this, "Script %s\nObject/Script ID \"%s\" not found on line %d.", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                        return 0;
                    }
                }
                iLength = 0;
            }
            m_acTokenBuffer[iLength] = 0;
        }
    }
    return iLength;
}
