// TES3::ScriptCompiler: construction and destruction, and compileFunction,
// the compiler of one script command into VM bytecode.
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/game_setting.h>
#include <game/global_variable.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/object_type.h>
#include <ni/NiPoint3.h>

extern UI_ID g_idMenuConsole;               // 0x007d2ecc
extern UI_ID g_idMenuConsole_current_ref;   // 0x007d2f7c: property with the selected object

extern const char* g_apcAnimationGroupNames[];   // 0x0078a970: 150 names (working name)
extern Script* g_pRunningScript;                 // 0x007cec14: working name

ScriptCompiler::ScriptCompiler() {
    m_pcScriptLineBuffer = (char*)calloc(1, 0x1000);
    m_pucScriptBuffer = (unsigned char*)calloc(1, 0x4000);
    m_iUnknown478 = 0;
    m_ppcShortVarNames = 0;
    m_ppcLongVarNames = 0;
    m_ppcFloatVarNames = 0;
    m_pShortVarList = 0;
    m_pLongVarList = 0;
    m_pFloatVarList = 0;
    if (g_iScriptFunctionNameCount != 0x11BD) ReportError("The script function list doesn't have all the names filled in.\r\n");
}

ScriptCompiler::~ScriptCompiler() {
    free(m_pcScriptLineBuffer);
    free(m_pucScriptBuffer);
}

// The compiler writes its bytecode with macros: the value of EMIT_STRING is
// evaluated twice.
#define EMIT_BYTE(value) \
    m_pucScriptBuffer[m_iCompiledScriptLength] = (value); \
    m_iCompiledScriptLength++;
#define EMIT_WORD(value) \
    *(short*)&m_pucScriptBuffer[m_iCompiledScriptLength] = (value); \
    m_iCompiledScriptLength += 2;
#define EMIT_INT(value) \
    *(int*)&m_pucScriptBuffer[m_iCompiledScriptLength] = (value); \
    m_iCompiledScriptLength += 4;
#define EMIT_FLOAT(value) \
    *(float*)&m_pucScriptBuffer[m_iCompiledScriptLength] = (value); \
    m_iCompiledScriptLength += 4;
#define EMIT_DATA(data, length) \
    memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], data, length); \
    m_iCompiledScriptLength += length;
#define EMIT_STRING_AS(type, value) \
    { \
        type length = strlen(value); \
        if (length < 4) length = 4; \
        EMIT_BYTE(length) \
        EMIT_DATA(value, length) \
    }
#define EMIT_STRING(value) EMIT_STRING_AS(int, value)
#define SKIP_SEPARATORS() \
    while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') { \
        m_iCommandIndex++; \
    }

static inline void* GetMenuPointer(Element* pMenu, UI_ID id) {
    PropertyKey kKey;
    kKey.m_id = id;
    return pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

static inline bool HasMatchedQuotes(const char* pcChar) {
    int iQuotes = 0;
    while (*pcChar) {
        if (*pcChar == '"') iQuotes++;
        pcChar++;
    }
    return iQuotes >= 2 && !(iQuotes & 1);
}

static inline unsigned char FindAnimationGroup(const char* pcName) {
    for (unsigned char uc = 0; uc < 150; uc++) {
        if (!_stricmp(pcName, g_apcAnimationGroupNames[uc])) return uc;
    }
    return 0xFF;
}

// 0x004f73e0: compiles one command. Returns false after reporting an error.
// VC6 shares identical error blocks between the commands, and which copy
// survives depends on the exits: the three commands that "goto fail" need it.
bool ScriptCompiler::compileFunction(int function) {
    InfixToPostfix kParser;
    unsigned int uiValue;
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    int iLength;
    int iSecond;
    char* pcStringBuffer = g_kThreadSafeStringBuffer.Get();
    char* pcSecondBuffer = g_kThreadSafeStringBuffer.GetSecondary();
    m_pTargetReference = 0;
    m_pTargetObject = 0;
    if (m_pReference) {
        EMIT_WORD(0x10c);
        BaseObject* pObject;
        if (m_pReference->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
            pObject = m_pReference->m_pBaseObject;
        }
        else {
            pObject = m_pReference;
        }
        strcpy(pcStringBuffer, pObject->GetObjectID());
        EMIT_STRING(pcStringBuffer);
    }
    switch (function) {
    case 0x100:   // Begin: the script's name
        ParseArgument();
        strcpy(m_kScriptHeader.m_szName, m_acTokenBuffer);
        break;
    case 0x101:   // End: the compiled script ends here
        EMIT_WORD(function)
        m_kScriptHeader.m_uiDataSize = m_iCompiledScriptLength;
        break;
    case 0x102: {   // declares a short
        ParseArgument();
        char* pcName = strstr(m_pcCommandIterator, m_acTokenBuffer);
        if (pcName) {
            m_kScriptHeader.m_uiShortCount++;
            m_pShortVarList->AddTail(pcName);
        }
        break;
    }
    case 0x103: {   // declares a long
        ParseArgument();
        char* pcName = strstr(m_pcCommandIterator, m_acTokenBuffer);
        if (pcName) {
            m_kScriptHeader.m_uiLongCount++;
            m_pLongVarList->AddTail(pcName);
        }
        break;
    }
    case 0x104: {   // declares a float
        ParseArgument();
        char* pcName = strstr(m_pcCommandIterator, m_acTokenBuffer);
        if (pcName) {
            m_kScriptHeader.m_uiFloatCount++;
            m_pFloatVarList->AddTail(pcName);
        }
        break;
    }
    case 0x105: {   // set <variable> to <expression>
        ParseArgument();
        char cType = ParseVariableReference((int*)&uiValue, 1);
        if (!cType) return false;
        ParseArgument();
        if (tolower(m_acTokenBuffer[0]) == 't' && tolower(m_acTokenBuffer[1]) == 'o') {
            int iParens = 0;
            const char* pcChar = &m_acCommandBuffer[m_iCommandIndex];
            while (*pcChar) {
                if (*pcChar == '(') iParens++;
                else if (*pcChar == ')') iParens--;
                pcChar++;
            }
            if (iParens) {
                ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached parenthesis.", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            SKIP_SEPARATORS()
            char* pcResult = kParser.Parse(&m_acCommandBuffer[m_iCommandIndex], false);
            if (kParser.m_iError) {
                ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            iLength = GetVariableType(pcResult);
            if (!iLength) return false;
            EMIT_WORD(function)
            if (m_pTargetReference) {
                EMIT_BYTE('r')
                EMIT_STRING(m_pTargetReference->m_pBaseObject->GetObjectID())
            } else if (m_pTargetObject) {
                EMIT_BYTE('m')
                EMIT_STRING(m_pTargetObject->GetObjectID())
            }
            EMIT_BYTE(cType)
            if (cType == 'G') {
                BaseObject* pGlobal = (BaseObject*)uiValue;
                EMIT_STRING_AS(char, pGlobal->GetObjectID())
            } else {
                EMIT_WORD(uiValue + 1)
            }
            EMIT_BYTE(iLength)
            EMIT_DATA(m_acCommandBuffer, iLength)
        } else {
            ReportScriptError(this, "Script %s\nSyntax Error in line %d missing \"to\"", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        break;
    }
    case 0x106:
    case 0x108: {
        int iParens = 0;
        const char* pcChar = &m_acCommandBuffer[m_iCommandIndex];
        while (*pcChar) {
            if (*pcChar == '(') iParens++;
            else if (*pcChar == ')') iParens--;
            pcChar++;
        }
        if (iParens) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached parenthesis.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        SKIP_SEPARATORS()
        char* pcResult = kParser.Parse(&m_acCommandBuffer[m_iCommandIndex], false);
        if (kParser.m_iError) {
            ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iExpression = ParseExpression();
        if (iExpression == -1) return false;
        int iType = GetVariableType(pcResult);
        if (!iType) return false;
        EMIT_WORD(function)
        EMIT_BYTE(iExpression)
        EMIT_BYTE(iType)
        EMIT_DATA(m_acCommandBuffer, iType)
        break;
    }
    case 0x107: {
        int iExpression = ParseExpression();
        if (iExpression == -1) return false;
        EMIT_WORD(function)
        EMIT_BYTE(iExpression)
        break;
    }
    case 0x10a: {
        int iParens = 0;
        const char* pcChar = &m_acCommandBuffer[m_iCommandIndex];
        while (*pcChar) {
            if (*pcChar == '(') iParens++;
            else if (*pcChar == ')') iParens--;
            pcChar++;
        }
        if (iParens) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached parenthesis.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        SKIP_SEPARATORS()
        char* pcResult = kParser.Parse(&m_acCommandBuffer[m_iCommandIndex], false);
        if (kParser.m_iError) {
            ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iExpression = ParseFloatExpression();
        if (iExpression == -1) return false;
        int iType = GetVariableType(pcResult);
        if (!iType) return false;
        EMIT_WORD(function)
        EMIT_BYTE(iExpression)
        EMIT_BYTE(iType)
        EMIT_DATA(m_acCommandBuffer, iType)
        break;
    }
    case 0x10d: {
        if (!ParseArgument()) return false;
        char cType = ParseVariableReference((int*)&uiValue, 1);
        if (!cType) return false;
        EMIT_WORD(function)
        if (m_pTargetReference) {
            EMIT_BYTE('R')
            EMIT_INT((int)m_pTargetReference)
        } else if (m_pTargetObject) {
            EMIT_BYTE('M')
            EMIT_INT((int)m_pTargetObject)
        }
        if (cType == 'G') {
            GlobalVariable* pGlobal = (GlobalVariable*)uiValue;
            EMIT_BYTE(toupper(pGlobal->m_cValueType))
            EMIT_INT((int)pGlobal)
        } else {
            EMIT_BYTE(cType)
            EMIT_WORD(uiValue + 1)
        }
        break;
    }
    case 0x126: {
        iLength = ParseArgument();
        EMIT_WORD(function)
        EMIT_WORD(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x12a: {
        Element* pMenu = UI_FindMenu(g_idMenuConsole);
        if (!pMenu) {
            ReportScriptError(this, "No console menu found.");
            return false;
        }
        m_pTargetReference = (Reference*)GetMenuPointer(pMenu, g_idMenuConsole_current_ref);
        if (m_pTargetReference && m_pTargetReference->m_pBaseObject) {
            iLength = ParseArgument();
            if (!iLength) {
                ReportScriptError(this, "You need to enter a comment for the slected object!");
                return false;
            }
            if (iLength >= 0x200) {
                ReportScriptError(this, "Your comment is too big. Please limit your comment to 512 characters or less.");
                return false;
            }
            EMIT_WORD(function)
            EMIT_INT((int)m_pTargetReference)
            EMIT_WORD(iLength)
            EMIT_DATA(m_acTokenBuffer, iLength)
        } else {
            ReportScriptError(this, "No object found on the console menu.");
            return false;
        }
        break;
    }
    case 0x139: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "You need to enter a file that you want to map!");
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->GetGameFile(m_acTokenBuffer)) {
            ReportScriptError(this, "File not found.");
            return false;
        }
        EMIT_WORD(function)
        EMIT_WORD(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x1000: {
        if (!HasMatchedQuotes(&m_acCommandBuffer[m_iCommandIndex])) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        iSecond = 0;
        const char* pcChar;
        for (pcChar = m_acCommandBuffer; *pcChar; pcChar++) {
            if (*pcChar == '%') iSecond++;
        }
        if (iSecond >= 10) ReportScriptError(this, "Script %s\nMax variables of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
        EMIT_WORD(function)
        char* pcText = strchr(m_acCommandBuffer, '"');
        *pcText++ = ' ';
        char* pcEnd = strchr(m_acCommandBuffer, '"');
        *pcEnd++ = 0;
        iLength = strlen(pcText);
        EMIT_WORD(iLength)
        EMIT_DATA(pcText, iLength)
        memset(m_acCommandBuffer, ' ', pcEnd - m_acCommandBuffer);
        EMIT_BYTE(iSecond)
        int i;
        for (i = 0; i < iSecond; i++) {
            m_pTargetReference = 0;
            ParseArgument();
            char cType = ParseVariableReference((int*)&uiValue, 1);
            if (!cType) goto fail;
            if (m_pTargetReference) {
                EMIT_BYTE('r')
                EMIT_STRING(m_pTargetReference->m_pBaseObject->GetObjectID())
            }
            EMIT_BYTE(cType)
            if (cType == 'G') {
                BaseObject* pGlobal = (BaseObject*)uiValue;
                EMIT_STRING_AS(char, pGlobal->GetObjectID())
            } else {
                EMIT_WORD(uiValue + 1)
            }
        }
        int iQuotes = 0;
        for (pcChar = &m_acCommandBuffer[m_iCommandIndex]; *pcChar; pcChar++) {
            if (*pcChar == '"') iQuotes++;
        }
        iSecond = iQuotes / 2;
        if (iSecond >= 10) ReportScriptError(this, "Script %s\nMax buttons of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
        EMIT_BYTE(iSecond)
        for (i = 0; i < iSecond; i++) {
            ParseArgument();
            iLength = strlen(m_acTokenBuffer) + 1;
            EMIT_BYTE(iLength)
            EMIT_DATA(m_acTokenBuffer, iLength)
        }
        break;
    }
    case 0x109:
    case 0x10b:
    case 0x10e:
    case 0x10f:
    case 0x110:
    case 0x111:
    case 0x112:
    case 0x113:
    case 0x114:
    case 0x115:
    case 0x116:
    case 0x117:
    case 0x118:
    case 0x119:
    case 0x11a:
    case 0x11b:
    case 0x11c:
    case 0x11d:
    case 0x11e:
    case 0x11f:
    case 0x120:
    case 0x121:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x127:
    case 0x128:
    case 0x129:
    case 0x12b:
    case 0x12c:
    case 0x12d:
    case 0x12e:
    case 0x12f:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x13a:
    case 0x13b:
    case 0x13c:
    case 0x13d:
    case 0x13e:
    case 0x13f:
    case 0x140:
    case 0x141:
        EMIT_WORD(function)
        break;
    case 0x1003: {
        if (!HasMatchedQuotes(&m_acCommandBuffer[m_iCommandIndex])) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char* pcText = strchr(m_acCommandBuffer, '"');
        *pcText++ = ' ';
        char* pcEnd = strchr(m_acCommandBuffer, '"');
        *pcEnd = 0;
        iLength = strlen(pcText);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcText, iLength)
        break;
    }
    case 0x1004: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kRotation.z = (float)atof(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        EMIT_FLOAT(kRotation.z)
        break;
    }
    case 0x1005: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kRotation.z = (float)atof(m_acTokenBuffer);
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nYou need to enter a cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        EMIT_FLOAT(kRotation.z)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x1006:
    case 0x1007:
    case 0x1008:
    case 0x1009: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = toupper(m_acTokenBuffer[0]);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fValue = (float)atof(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(cAxis)
        EMIT_FLOAT(fValue)
        break;
    }
    case 0x100a:
    case 0x100c:
    case 0x100e:
    case 0x100f: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = toupper(m_acTokenBuffer[0]);
        EMIT_WORD(function)
        EMIT_BYTE(cAxis)
        break;
    }
    case 0x100b:
    case 0x100d: {
        {
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            char cAxis = toupper(m_acTokenBuffer[0]);
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter a value (float or int) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acTokenBuffer[0] <= '9') {
                float fValue = (float)atof(m_acTokenBuffer);
                EMIT_WORD(function)
                EMIT_BYTE(cAxis)
                EMIT_FLOAT(fValue)
            } else {
                strcpy(pcStringBuffer, m_acTokenBuffer);
                int iType = GetVariableType(pcStringBuffer);
                if (iType != 4) {
                    if (!iType) goto fail;
                    ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                    goto fail;
                }
                if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                    ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                    return false;
                }
                EMIT_WORD(function)
                EMIT_BYTE(cAxis)
                memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iType);
                m_iCompiledScriptLength += 4;
            }
        }
        break;
    fail:
        return false;
    }
    case 0x1014: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an animation group on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        unsigned char ucGroup = FindAnimationGroup(m_acTokenBuffer);
        if (ucGroup == 0xFF) {
            ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        int iFlag;
        if (!ParseArgument()) iFlag = 0;
        else iFlag = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(ucGroup)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x1015: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an animation group on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        unsigned char ucGroup = FindAnimationGroup(m_acTokenBuffer);
        if (ucGroup == 0xFF) {
            ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nAnimation group loop count not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        iSecond = atoi(m_acTokenBuffer);
        int iFlag;
        if (!ParseArgument()) iFlag = 0;
        else iFlag = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(ucGroup)
        EMIT_BYTE(iSecond)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x101b:
    case 0x101c:
    case 0x101d: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nNeed a script id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindScriptByName(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nScript %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x1010:
    case 0x1011:
    case 0x1012:
    case 0x1013:
    case 0x1016:
    case 0x1017:
    case 0x1018:
    case 0x101a:
    case 0x101e:
    case 0x101f:
    case 0x1020:
    case 0x1023:
    case 0x1026:
    case 0x1029:
    case 0x102c:
    case 0x102f:
    case 0x1032:
    case 0x1035:
    case 0x1038:
    case 0x103b:
    case 0x103e:
    case 0x1041:
    case 0x1044:
    case 0x1047:
    case 0x104a:
    case 0x104d:
    case 0x1050:
    case 0x1053:
    case 0x1056:
    case 0x1059:
    case 0x105c:
    case 0x105f:
    case 0x1062:
    case 0x1065:
    case 0x1068:
    case 0x106b:
    case 0x106e:
    case 0x1071:
    case 0x1074:
    case 0x1077:
    case 0x107a:
    case 0x107d:
    case 0x1080:
    case 0x1083:
    case 0x1086:
    case 0x1089:
    case 0x108c:
    case 0x108f:
    case 0x1092:
    case 0x1095:
    case 0x1098:
    case 0x109b:
    case 0x109e:
    case 0x10a0:
    case 0x10a1:
    case 0x10a2:
    case 0x10a5:
    case 0x10a8:
    case 0x10ab:
    case 0x10ae:
    case 0x10b1:
    case 0x10b4:
    case 0x10b7:
    case 0x10ba:
    case 0x10bd:
    case 0x10c0:
    case 0x10c3:
    case 0x10c6:
    case 0x10ca:
    case 0x10cb:
    case 0x10ce:
    case 0x10cf:
    case 0x10da:
    case 0x10db:
    case 0x10dc:
    case 0x10dd:
    case 0x10de:
    case 0x10df:
    case 0x10e0:
    case 0x10e1:
    case 0x10e2:
    case 0x10e3:
    case 0x10e4:
    case 0x10e5:
    case 0x10e7:
    case 0x10e8:
    case 0x10e9:
    case 0x10ee:
    case 0x10ef:
    case 0x10f0:
    case 0x10f1:
    case 0x10f2:
    case 0x10fa:
    case 0x10fb:
    case 0x10ff:
    case 0x1102:
    case 0x1105:
    case 0x1108:
    case 0x110b:
    case 0x1113:
    case 0x1114:
    case 0x1117:
    case 0x1118:
    case 0x1119:
    case 0x111a:
    case 0x111c:
    case 0x1126:
    case 0x1127:
    case 0x1128:
    case 0x1129:
    case 0x1137:
    case 0x113a:
    case 0x113c:
    case 0x113d:
    case 0x113e:
    case 0x113f:
    case 0x1140:
    case 0x1141:
    case 0x1142:
    case 0x1143:
    case 0x1144:
    case 0x1146:
    case 0x1147:
    case 0x1148:
    case 0x1149:
    case 0x114a:
    case 0x114b:
    case 0x114c:
    case 0x114d:
    case 0x114f:
    case 0x1154:
    case 0x1157:
    case 0x1158:
    case 0x1159:
    case 0x115a:
    case 0x115b:
    case 0x115c:
    case 0x115d:
    case 0x115e:
    case 0x115f:
    case 0x1160:
    case 0x1161:
    case 0x1163:
    case 0x1164:
    case 0x1165:
    case 0x1166:
    case 0x1167:
    case 0x116a:
    case 0x116d:
    case 0x1170:
    case 0x1173:
    case 0x1176:
    case 0x1179:
    case 0x117c:
    case 0x117f:
    case 0x1182:
    case 0x1185:
    case 0x1189:
    case 0x118a:
    case 0x118b:
    case 0x118c:
    case 0x118d:
    case 0x1190:
    case 0x1193:
    case 0x1194:
    case 0x1197:
    case 0x119a:
    case 0x119b:
    case 0x119c:
    case 0x119d:
    case 0x119e:
    case 0x119f:
    case 0x11a0:
    case 0x11a1:
    case 0x11a2:
    case 0x11a3:
    case 0x11a4:
    case 0x11ae:
    case 0x11af:
    case 0x11b0:
    case 0x11b3:
    case 0x11b4:
    case 0x11b5:
    case 0x11b6:
    case 0x11b7:
    case 0x11b8:
    case 0x11b9:
    case 0x11bb:
    case 0x11bc:
        EMIT_WORD(function)
        break;
    case 0x1002:
    case 0x112c:
    case 0x112e:
    case 0x1151:
    case 0x1188: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nWell what sound do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindSound(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nSound %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x112b:
    case 0x112d:
    case 0x112f: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nWell what sound do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindSound(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nSound %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a volume on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (kPosition.x >= 0.0f && kPosition.x <= 1.0f) {
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter a pitch on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            float fPitch = (float)atof(m_acTokenBuffer);
            if (iLength < 4) iLength = 4;
            EMIT_WORD(function)
            EMIT_BYTE(iLength)
            EMIT_DATA(pcStringBuffer, iLength)
            EMIT_FLOAT(kPosition.x)
            EMIT_FLOAT(fPitch)
        } else {
            ReportScriptError(this, "Script %s\nYour volume must be between 0.0 and 1.0 on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        break;
    }
    case 0x1162: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter target x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter target y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        break;
    }
    case 0x10d6:
    case 0x1112:
    case 0x1152: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nYou need to enter a cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x112a: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a cell x on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iX = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a cell y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iY = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(iX)
        EMIT_WORD(iY)
        break;
    }
    case 0x1024:
    case 0x1025:
    case 0x1027:
    case 0x1028:
    case 0x102a:
    case 0x102b:
    case 0x102d:
    case 0x102e:
    case 0x1030:
    case 0x1031:
    case 0x1033:
    case 0x1034:
    case 0x1036:
    case 0x1037:
    case 0x1039:
    case 0x103a:
    case 0x103c:
    case 0x103d:
    case 0x103f:
    case 0x1040:
    case 0x1042:
    case 0x1043:
    case 0x1045:
    case 0x1046:
    case 0x1048:
    case 0x1049:
    case 0x104b:
    case 0x104c:
    case 0x104e:
    case 0x104f:
    case 0x1051:
    case 0x1052:
    case 0x1054:
    case 0x1055:
    case 0x1057:
    case 0x1058:
    case 0x105a:
    case 0x105b:
    case 0x105d:
    case 0x105e:
    case 0x1060:
    case 0x1061:
    case 0x1063:
    case 0x1064:
    case 0x1066:
    case 0x1067:
    case 0x1069:
    case 0x106a:
    case 0x106c:
    case 0x106d:
    case 0x106f:
    case 0x1070:
    case 0x1072:
    case 0x1073:
    case 0x1075:
    case 0x1076:
    case 0x1078:
    case 0x1079:
    case 0x107b:
    case 0x107c:
    case 0x107e:
    case 0x107f:
    case 0x1081:
    case 0x1082:
    case 0x1084:
    case 0x1085:
    case 0x1087:
    case 0x1088:
    case 0x108a:
    case 0x108b:
    case 0x108d:
    case 0x108e:
    case 0x1090:
    case 0x1091:
    case 0x1093:
    case 0x1094:
    case 0x1096:
    case 0x1097:
    case 0x1099:
    case 0x109a:
    case 0x109c:
    case 0x109d:
    case 0x10a3:
    case 0x10a4:
    case 0x10a6:
    case 0x10a7:
    case 0x10a9:
    case 0x10aa:
    case 0x10ac:
    case 0x10ad:
    case 0x10af:
    case 0x10b0:
    case 0x10b2:
    case 0x10b3:
    case 0x10b5:
    case 0x10b6:
    case 0x10b8:
    case 0x10b9:
    case 0x10bb:
    case 0x10bc:
    case 0x10be:
    case 0x10bf:
    case 0x10c1:
    case 0x10c2:
    case 0x10c4:
    case 0x10c5:
    case 0x10c7:
    case 0x10c8:
    case 0x1100:
    case 0x1101:
    case 0x1103:
    case 0x1104:
    case 0x1106:
    case 0x1107:
    case 0x1109:
    case 0x110a:
    case 0x1132:
    case 0x1133:
    case 0x1134:
    case 0x1135:
    case 0x1168:
    case 0x1169:
    case 0x116b:
    case 0x116c:
    case 0x116e:
    case 0x116f:
    case 0x1171:
    case 0x1172:
    case 0x1174:
    case 0x1175:
    case 0x1177:
    case 0x1178:
    case 0x117a:
    case 0x117b:
    case 0x117d:
    case 0x117e:
    case 0x1180:
    case 0x1181:
    case 0x1183:
    case 0x1184:
    case 0x1186:
    case 0x1187:
    case 0x118e:
    case 0x118f:
    case 0x1191:
    case 0x1192:
    case 0x11a5:
    case 0x11b1:
    case 0x11b2: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            float fValue = (float)atof(m_acTokenBuffer);
            EMIT_WORD(function)
            EMIT_FLOAT(fValue)
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EMIT_WORD(function)
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
        }
        break;
    }
    case 0x1138: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Magic Effect name on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        for (int i = 0; i < 143; i++) {
            const char* pcName = g_akGameSettingInfo[g_aiMagicEffectNameSettings[i]].m_pcName;
            if (!_stricmp(pcName, m_acTokenBuffer)) {
                EMIT_WORD(function)
                EMIT_WORD(i)
                break;
            }
        }
        break;
    }
    case 0x11ac: {
        {
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter a value (float or int) on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acTokenBuffer[0] <= '9') {
                float fValue = (float)atof(m_acTokenBuffer);
                EMIT_WORD(function)
                EMIT_FLOAT(fValue)
            } else {
                strcpy(pcStringBuffer, m_acTokenBuffer);
                iLength = GetVariableType(pcStringBuffer);
                if (iLength != 4) {
                    if (!iLength) goto fail;
                    ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                    goto fail;
                }
                if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                    ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                    goto fail;
                }
                EMIT_WORD(function)
                memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
                m_iCompiledScriptLength += 4;
            }
        }
        break;
    }
    case 0x1001:
    case 0x1019:
    case 0x10fc:
    case 0x114e:
    case 0x1150: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (_stricmp(m_acTokenBuffer, "Player") && !g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x1021:
    case 0x1156:
    case 0x1198: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x1022:
    case 0x10cd: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nFunction needs to have a dialogue topic ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindDialogue(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nDialogue topic %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        break;
    }
    case 0x10cc:
    case 0x11aa: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nJournal needs to have a dialogue jounal ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindDialogue(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nDialogue topic %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a journal index on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            uiValue = atoi(m_acTokenBuffer);
            EMIT_WORD(function)
            EMIT_BYTE(iLength)
            EMIT_DATA(pcStringBuffer, iLength)
            EMIT_WORD(uiValue)
            uiValue = 0xFFFF;
            EMIT_WORD(uiValue)
        } else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            int iType = GetVariableType(pcSecondBuffer);
            if (iType != 4) {
                if (!iType) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EMIT_WORD(function)
            EMIT_BYTE(iLength)
            EMIT_DATA(pcStringBuffer, iLength)
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iType);
            m_iCompiledScriptLength += 4;
        }
        break;
    }
    case 0x10d4:
    case 0x10d5:
    case 0x110d: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a count on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        if (!uiValue && g_pRunningScript) {
            GlobalVariable* pGlobal = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable(m_acTokenBuffer);
            if (pGlobal) {
                uiValue = (int)pGlobal->m_fValue;
            } else {
                for (int i = 0; i < 445; i++) {
                    if (!_stricmp(g_akScriptFunctions[i].m_pcName, m_acTokenBuffer) || !_stricmp(g_akScriptFunctions[i].m_pcShortName, m_acTokenBuffer)) {
                        int iOpCode = g_akScriptFunctions[i].m_iOpCode;
                        if (iOpCode != 0xFFFF) uiValue = (int)g_pRunningScript->executeScriptOpCode(iOpCode, 0, 0);
                        break;
                    }
                }
            }
        }
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x1195: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an X coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Y coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        break;
    }
    case 0x1196: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nFunction needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nFunction needs to have a Cell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->GetCellByName(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nCell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an X coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Y coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EMIT_FLOAT((float)atof(m_acTokenBuffer))
        } else {
            strcpy(pcStringBuffer, m_acTokenBuffer);
            strcpy(pcSecondBuffer, m_acCommandBuffer);
            int iSavedIndex = m_iCommandIndex;
            iLength = GetVariableType(pcStringBuffer);
            if (iLength != 4) {
                if (!iLength) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            memcpy(&m_pucScriptBuffer[m_iCompiledScriptLength], m_acCommandBuffer, iLength);
            m_iCompiledScriptLength += 4;
            strcpy(m_acCommandBuffer, pcSecondBuffer);
            m_iCommandIndex = iSavedIndex;
        }
        break;
    }
    case 0x11a6:
    case 0x11a7: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nFunction needs to have an LeveledCreature ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        BaseObject* pList = (BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer);
        if (!pList) {
            ReportScriptError(this, "Script %s\nLeveledCreature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (pList->m_kObjectType.Get() != OBJECT_TYPE_LEVELED_CREATURE) {
            ReportScriptError(this, "Script %s\nObject %s on line %d must be a LeveledCreature.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nFunction needs to have a Creature, NPC, or LeveledCreature ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        BaseObject* pObject = (BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer);
        if (!pObject) {
            ReportScriptError(this, "Script %s\nCreature, NPC, or LeveledCreature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (pObject->m_kObjectType.Get() != OBJECT_TYPE_CREATURE && pObject->m_kObjectType.Get() != OBJECT_TYPE_NPC && pObject->m_kObjectType.Get() != OBJECT_TYPE_LEVELED_CREATURE) {
            ReportScriptError(this, "Script %s\nObject %s on line %d must be an NPC, Creature, or LeveledCreature.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a PC level on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fLevel = (float)atof(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        EMIT_FLOAT(fLevel)
        break;
    }
    case 0x11a8:
    case 0x11a9: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nFunction needs to have an LeveledItem ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        BaseObject* pList = (BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer);
        if (!pList) {
            ReportScriptError(this, "Script %s\nLeveledItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (pList->m_kObjectType.Get() != OBJECT_TYPE_LEVELED_ITEM) {
            ReportScriptError(this, "Script %s\nObject %s on line %d must be a LeveledItem.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nFunction needs to have an object ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        BaseObject* pObject = (BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer);
        if (!pObject) {
            ReportScriptError(this, "Script %s\nObject %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        switch (pObject->m_kObjectType.Get()) {
        // ACTI, BODY, CONT, CREA, DOOR, ENCH, LEVC, NPC_, SPEL and STAT
        case OBJECT_TYPE_ACTIVATOR:
        case OBJECT_TYPE_BODY_PART:
        case OBJECT_TYPE_CONTAINER:
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_DOOR:
        case OBJECT_TYPE_ENCHANTMENT:
        case OBJECT_TYPE_LEVELED_CREATURE:
        case OBJECT_TYPE_NPC:
        case OBJECT_TYPE_SPELL:
        case OBJECT_TYPE_STATIC:
            ReportScriptError(this, "Script %s\nObject %s on line %d is invalid type.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a PC level on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fLevel = (float)atof(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        EMIT_FLOAT(fLevel)
        break;
    }
    case 0x10e6:
    case 0x11ba: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a count on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a distance on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a direction on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atoi(m_acTokenBuffer);
        if (kPosition.y < 0.0f || kPosition.y >= 4.0f) {
            ReportScriptError(this, "Script %s\nThe direction entered is wrong on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_WORD(uiValue)
        EMIT_FLOAT(kPosition.x)
        EMIT_WORD((int)kPosition.y)
        break;
    }
    case 0x10ea:
    case 0x10ec:
    case 0x10ed:
    case 0x10fd:
    case 0x10fe:
    case 0x110e:
    case 0x110f:
    case 0x1115:
    case 0x1116:
    case 0x1199: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        break;
    }
    case 0x10eb: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nItem function needs to have two item IDs after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        break;
    }
    case 0x10c9: {
        EMIT_WORD(function)
        SKIP_SEPARATORS()
        iLength = strlen(&m_acCommandBuffer[m_iCommandIndex]);
        EMIT_WORD(iLength)
        EMIT_DATA(&m_acCommandBuffer[m_iCommandIndex], iLength)
        break;
    }
    case 0x109f:
    case 0x10d0:
    case 0x10d1:
    case 0x10d2:
    case 0x10d3:
    case 0x10d7:
    case 0x110c:
    case 0x113b: {
        iLength = ParseArgument();
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        if (iLength) {
            if (iLength < 4) iLength = 4;
            EMIT_DATA(m_acTokenBuffer, iLength)
        }
        break;
    }
    case 0x10d8:
    case 0x10d9: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fValue = (float)atof(m_acTokenBuffer);
        iLength = ParseArgument();
        EMIT_WORD(function)
        EMIT_FLOAT(fValue)
        EMIT_BYTE(iLength)
        if (iLength) {
            if (iLength < 4) iLength = 4;
            EMIT_DATA(m_acTokenBuffer, iLength)
        }
        break;
    }
    case 0x10f3: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (_stricmp(m_acTokenBuffer, "Player") && !g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        int iFlag = ParseArgument();
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(m_acTokenBuffer, iLength)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x10f4:
    case 0x10f6: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (_stricmp(m_acTokenBuffer, "Player") && !g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        int iFlag = ParseArgument();
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_WORD(uiValue)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x10f5:
    case 0x10f7: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (_stricmp(m_acTokenBuffer, "Player") && !g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iLength < 4) iLength = 4;
        strcpy(pcStringBuffer, m_acTokenBuffer);
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nNeed a Cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->GetCellByName(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nCell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (iSecond < 4) iSecond = 4;
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        int iFlag = ParseArgument();
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        EMIT_WORD(uiValue)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x10f8: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        int iFlag = ParseArgument();
        EMIT_WORD(function)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        EMIT_BYTE(iFlag)
        break;
    }
    case 0x10f9: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a range on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.x = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.y = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a time on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        kPosition.z = (float)atof(m_acTokenBuffer);
        char cIdles = ParseArgument();
        EMIT_WORD(function)
        EMIT_FLOAT(kPosition.x)
        EMIT_FLOAT(kPosition.y)
        EMIT_FLOAT(kPosition.z)
        iSecond = m_iCompiledScriptLength;
        m_iCompiledScriptLength += 2;
        int iCount = 0;
        while (ParseArgument()) {
            uiValue = atoi(m_acTokenBuffer);
            EMIT_WORD(uiValue)
            iCount++;
        }
        *(short*)&m_pucScriptBuffer[iSecond] = iCount;
        EMIT_BYTE(cIdles)
        break;
    }
    case 0x1110:
    case 0x1111:
    case 0x1153: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nFaction reaction needs to have a faction ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindFaction(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nFaction %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nFaction reaction needs to have two faction IDs after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindFaction(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nFaction %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an amount on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x111b: {
        if (!HasMatchedQuotes(&m_acCommandBuffer[m_iCommandIndex])) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nYou need to enter a sound filename on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        int iTextLength = ParseArgument();
        if (!iTextLength) {
            ReportScriptError(this, "Script %s\nYou need to enter a text message on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (iTextLength >= 0x200) {
            ReportScriptError(this, "Script %s\nYour text message on line %d is too big.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_WORD(iTextLength)
        EMIT_DATA(m_acTokenBuffer, iTextLength)
        break;
    }
    case 0x111d:
    case 0x111e:
    case 0x111f:
    case 0x1120:
    case 0x1121: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        break;
    }
    case 0x1122: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the effect integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x11ad: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        break;
    }
    case 0x1123: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        iSecond = ParseArgument();
        if (!iSecond) {
            ReportScriptError(this, "Script %s\nCast function needs to have a target ID after the spell ID on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nTarget ID %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (iSecond < 4) iSecond = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iSecond)
        EMIT_DATA(pcSecondBuffer, iSecond)
        break;
    }
    case 0x1124: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nWeather function needs to have a region ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->GetRegionById(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nRegion %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the weather type on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x1125: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nWeather function needs to have a region ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->GetRegionById(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nRegion %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        int iTotal = 0;
        for (int i = 0; i < 10; i++) {
            if (ParseArgument()) {
                uiValue = atoi(m_acTokenBuffer);
                if (uiValue > 100) uiValue = 100;
            } else {
                uiValue = 0;
            }
            iTotal += uiValue;
            pcSecondBuffer[i] = uiValue;
        }
        if (iTotal != 100) {
            ReportScriptError(this, "Script %s\nThe weather chances must total 100 on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_DATA(pcSecondBuffer, 10)
        break;
    }
    case 0x1130:
    case 0x1131: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the fade time float on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fTime = (float)atof(m_acTokenBuffer);
        if (fTime > 0.0f && fTime <= 10.0f) {
            EMIT_WORD(function)
            EMIT_FLOAT(fTime)
        } else {
            ReportScriptError(this, "Script %s\nYour value on line %d must be greater than 0 and less than or equal to 10", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        break;
    }
    case 0x1145: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the fade target integer alpha on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iAlpha = atoi(m_acTokenBuffer);
        if (iAlpha >= 0 && iAlpha <= 100) {
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter the fade time float on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            float fTime = (float)atof(m_acTokenBuffer);
            if (fTime > 0.0f && fTime <= 10.0f) {
                EMIT_WORD(function)
                EMIT_INT(iAlpha)
                EMIT_FLOAT(fTime)
            } else {
                ReportScriptError(this, "Script %s\nYour value on line %d must be greater than 0 and less than or equal to 10", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
        } else {
            ReportScriptError(this, "Script %s\nYour value on line %d must be greater than or equal to 0 and less than or equal to 100", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        break;
    }
    case 0x11ab: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a 1 or 0 on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = -1;
        if (isdigit(m_acTokenBuffer[0])) uiValue = atoi(m_acTokenBuffer);
        if (uiValue != 1 && uiValue != 0) {
            ReportScriptError(this, "Script %s\nYou need to enter a 1 or 0 on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EMIT_WORD(function)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x1136: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a lock level integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        uiValue = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_WORD(uiValue)
        break;
    }
    case 0x1139: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nRace function needs to have a race ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!g_pDataHandler->m_pNonDynamicData->FindRace(m_acTokenBuffer)) {
            ReportScriptError(this, "Script %s\nRace %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (iLength < 4) iLength = 4;
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        break;
    }
    case 0x1155: {
        iLength = ParseArgument();
        if (!iLength) {
            ReportScriptError(this, "Script %s\nWell what bink do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a flag for interupt on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iFlag = atoi(m_acTokenBuffer);
        EMIT_WORD(function)
        EMIT_BYTE(iLength)
        EMIT_DATA(pcStringBuffer, iLength)
        EMIT_BYTE(iFlag)
        break;
    }
    }
    return true;
}
