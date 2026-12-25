// The scripts' variables: what a name in a command stands for.
#include <ctype.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/iterated_list.h>
#include <game/reference.h>
#include <game/script.h>


// NOT MATCHING YET (0x004fc900): one byte differs at +0x165. In the first list
// loop the original encodes [ecx+edi], this gives [edi+ecx]. Tried: a shared or
// local character and node, index and pointer forms, for loops, an unsigned
// length, and an inline end-of-name test.
char ScriptCompiler::ParseVariableReference(int* pIndex, int bFlag) {
    char c;
    int iLength = strlen(m_acTokenBuffer);
    if (m_pTargetReference) {
        ScriptVariables* pVariables = (ScriptVariables*)m_pTargetReference->GetItemDataScript();
        if (!pVariables) {
            m_pTargetReference->EnsureScriptDataIsInstanced();
            pVariables = (ScriptVariables*)m_pTargetReference->GetItemDataScript();
            if (!pVariables) {
                if (bFlag) ReportScriptError(this, "Script %s\nCould not find a script on object \"%s\" on line %d.", m_kScriptHeader.m_szName, m_pTargetReference->m_pBaseObject->GetObjectID(), m_iCurrentLine);
                return 0;
            }
        }
        char cType = ((Script*)pVariables)->GetLocalVarIndexAndType(m_acTokenBuffer, pIndex);
        if (cType) return cType;
        if (bFlag) ReportScriptError(this, "Script %s\nCould not find variable \"%s.%s\" on line %d.", m_kScriptHeader.m_szName, m_pTargetReference->m_pBaseObject->GetObjectID(), m_acTokenBuffer, m_iCurrentLine);
        return 0;
    }
    if (m_pTargetObject) {
        char cType = ((Script*)m_pTargetObject)->GetLocalVarIndexAndType(m_acTokenBuffer, pIndex);
        if (cType) return cType;
        if (bFlag) ReportScriptError(this, "Script %s\nCould not find variable \"%s.%s\" on line %d.", m_kScriptHeader.m_szName, m_pTargetObject->GetObjectID(), m_acTokenBuffer, m_iCurrentLine);
        return 0;
    }
    if (m_pShortVarList) {
        IteratedList::Node* pNode = m_pShortVarList->GetFirst();
        *pIndex = 0;
        while (pNode) {
            const char* pcName = (const char*)pNode->m_pData;
            if (!_strnicmp(pcName, m_acTokenBuffer, iLength)) {
                c = ((const char*)pNode->m_pData)[iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 's';
            }
            pNode = m_pShortVarList->GetNext();
            (*pIndex)++;
        }
    }
    if (m_pLongVarList) {
        IteratedList::Node* pNode = m_pLongVarList->GetFirst();
        *pIndex = 0;
        while (pNode) {
            const char* pcName = (const char*)pNode->m_pData;
            if (!_strnicmp(pcName, m_acTokenBuffer, iLength)) {
                c = ((const char*)pNode->m_pData)[iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 'l';
            }
            pNode = m_pLongVarList->GetNext();
            (*pIndex)++;
        }
    }
    if (m_pFloatVarList) {
        IteratedList::Node* pNode = m_pFloatVarList->GetFirst();
        *pIndex = 0;
        while (pNode) {
            const char* pcName = (const char*)pNode->m_pData;
            if (!_strnicmp(pcName, m_acTokenBuffer, iLength)) {
                c = ((const char*)pNode->m_pData)[iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 'f';
            }
            pNode = m_pFloatVarList->GetNext();
            (*pIndex)++;
        }
    }
    if (m_ppcShortVarNames) {
        unsigned int i = 0;
        *pIndex = 0;
        for (; i < m_kScriptHeader.m_uiShortCount; i++, (*pIndex)++) {
            if (!_strnicmp(m_ppcShortVarNames[i], m_acTokenBuffer, iLength)) {
                c = m_ppcShortVarNames[i][iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 's';
            }
        }
    }
    if (m_ppcLongVarNames) {
        unsigned int i = 0;
        *pIndex = 0;
        for (; i < m_kScriptHeader.m_uiLongCount; i++, (*pIndex)++) {
            if (!_strnicmp(m_ppcLongVarNames[i], m_acTokenBuffer, iLength)) {
                c = m_ppcLongVarNames[i][iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 'l';
            }
        }
    }
    if (m_ppcFloatVarNames) {
        unsigned int i = 0;
        *pIndex = 0;
        for (; i < m_kScriptHeader.m_uiFloatCount; i++, (*pIndex)++) {
            if (!_strnicmp(m_ppcFloatVarNames[i], m_acTokenBuffer, iLength)) {
                c = m_ppcFloatVarNames[i][iLength];
                if (!isalnum(c) && c != '-' && c != '_') return 'f';
            }
        }
    }
    *pIndex = (int)g_pDataHandler->m_pNonDynamicData->FindGlobalVariable(m_acTokenBuffer);
    if (*pIndex) return 'G';
    if (bFlag) ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nCould not find variable \"%s\".", m_kScriptHeader.m_szName, m_iCurrentLine, m_acTokenBuffer);
    return 0;
}
