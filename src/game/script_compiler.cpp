// TES3::ScriptCompiler: construction and destruction, and compileFunction,
// the compiler of one script command into VM bytecode.
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/global_variable.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/ui.h>

// The console menu: its UI id and the property holding the selected object.
extern UI_ID DAT_007d2ecc;     // 0x007d2ecc: the console menu id
extern short DAT_007d2f7c;     // 0x007d2f7c: the "console object" property id

// The animation group name table (0x96 entries), and the month name tables.
extern const char* DAT_0078a970[];   // 0x0078a970: animation group names
extern int DAT_0079454c[];           // 0x0079454c: month order (indices into DAT_00794800)
extern const char* DAT_00794800[];   // 0x00794800: month names, 5 dwords per entry

// Global variables the scripts can also read: a table of two names and an
// opcode per entry (0x7a9540, 104 entries of 12 bytes).
extern const char* DAT_007a9540[];
extern Script* DAT_007cec14;         // 0x007cec14: the script running the opcodes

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

// NOT MATCHING YET (0x004f73e0): all 0x11BD cases are in place and the
// dispatch tree is byte-identical, but the register allocation differs
// (not yet registered in build/units.json).
bool ScriptCompiler::compileFunction(int function) {
    InfixToPostfix kParser;
    char* pcStringBuffer = g_kThreadSafeStringBuffer.Get();
    char* pcSecondBuffer = g_kThreadSafeStringBuffer.GetSecondary();
    m_pTargetReference = 0;
    m_pTargetObject = 0;
    if (m_pReference) {
        EmitWord(0x10c);
        BaseObject* pObject;
        if (m_pReference->m_kObjectType.Get() == 0x52464552 /* REFR */) {
            pObject = m_pReference->m_pBaseObject;
        }
        else {
            pObject = m_pReference;
        }
        strcpy(pcStringBuffer, pObject->GetObjectID());
        EmitString(pcStringBuffer);
    }
    switch (function) {
    case 0x100:   // Begin: the script's name
        ParseArgument();
        strcpy(m_kScriptHeader.m_szName, m_acTokenBuffer);
        break;
    case 0x101:   // End: the compiled script ends here
        EmitWord(function);
        m_kScriptHeader.m_uiDataSize = m_iCompiledScriptLength;
        break;
    case 0x102:   // declare a short
        ParseArgument();
        if (strstr(m_pcCommandIterator, m_acTokenBuffer)) {
            m_kScriptHeader.m_uiShortCount++;
            m_pShortVarList->AddTail(strstr(m_pcCommandIterator, m_acTokenBuffer));
        }
        break;
    case 0x103:   // declare a long
        ParseArgument();
        if (strstr(m_pcCommandIterator, m_acTokenBuffer)) {
            m_kScriptHeader.m_uiLongCount++;
            m_pLongVarList->AddTail(strstr(m_pcCommandIterator, m_acTokenBuffer));
        }
        break;
    case 0x104:   // declare a float
        ParseArgument();
        if (strstr(m_pcCommandIterator, m_acTokenBuffer)) {
            m_kScriptHeader.m_uiFloatCount++;
            m_pFloatVarList->AddTail(strstr(m_pcCommandIterator, m_acTokenBuffer));
        }
        break;
    case 0x105: {   // set <var> to <expression>
        ParseArgument();
        int iIndex = 0;
        char cType = ParseVariableReference(&iIndex, 1);
        if (cType != 0) {
            ParseArgument();
            if (tolower(m_acTokenBuffer[0]) == 't' && tolower(m_acTokenBuffer[1]) == 'o') {
                int iParens = 0;
                const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
                while (*pcChar) {
                    if (*pcChar == '(') {
                        iParens++;
                    }
                    else if (*pcChar == ')') {
                        iParens--;
                    }
                    pcChar++;
                }
                if (iParens != 0) {
                    ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached parenthesis.", iParens, m_iCurrentLine);
                    return false;
                }
                while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') {
                    m_iCommandIndex++;
                }
                char* pcResult = kParser.Parse(m_acCommandBuffer + m_iCommandIndex, 0);
                if (kParser.m_iError == 0) {
                    int iType = GetVariableType(pcResult);
                    if (iType == 0) return false;
                    EmitWord(function);
                    if (m_pTargetReference == 0) {
                        if (m_pTargetObject != 0) {
                            EmitByte('M');
                            EmitString(m_pTargetObject->GetObjectID());
                        }
                    }
                    else {
                        EmitByte('R');
                        EmitString(m_pTargetReference->m_pBaseObject->GetObjectID());
                    }
                    EmitByte(cType);
                    if (cType == 'G') {
                        EmitString(((BaseObject*)iIndex)->GetObjectID());
                    }
                    else {
                        EmitShort((short)(iIndex + 1));
                    }
                    EmitByte((unsigned char)iType);
                    memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, &m_acCommandBuffer[0], iType);
                    m_iCompiledScriptLength += iType;
                    return true;
                }
                ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", kParser.m_iError, m_iCurrentLine);
            }
            else {
                ReportScriptError(this, "Script %s\nSyntax Error in line %d missing \"to\"", m_kScriptHeader.m_szName, m_iCurrentLine);
            }
        }
        return false;
    }
    case 0x106:
    case 0x108: {
        int iParens = 0;
        const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '(') {
                iParens++;
            }
            else if (*pcChar == ')') {
                iParens--;
            }
            pcChar++;
        }
        if (iParens != 0) {
            ReportScriptError(this, "Script %s\nScript %s\nSyntax Error Line %d.\r\nMiss mached quotes.\r\nMiss mached parenthesis.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') {
            m_iCommandIndex++;
        }
        char* pcResult = kParser.Parse(m_acCommandBuffer + m_iCommandIndex, 0);
        if (kParser.m_iError != 0) {
            ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iResult = ParseExpression();
        if (iResult == -1) return false;
        int iType = GetVariableType(pcResult);
        if (iType == 0) return false;
        EmitWord(function);
        EmitByte((unsigned char)iResult);
        EmitByte((unsigned char)iType);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, &m_acCommandBuffer[0], iType);
        m_iCompiledScriptLength += iType;
        return true;
    }
    case 0x107: {
        int iResult = ParseExpression();
        if (iResult == -1) return false;
        EmitWord(function);
        EmitByte((unsigned char)iResult);
        return true;
    }
    case 0x10a: {
        int iParens = 0;
        const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '(') {
                iParens++;
            }
            else if (*pcChar == ')') {
                iParens--;
            }
            pcChar++;
        }
        if (iParens != 0) {
            ReportScriptError(this, "Script %s\nScript %s\nSyntax Error Line %d.\r\nMiss mached quotes.\r\nMiss mached parenthesis.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') {
            m_iCommandIndex++;
        }
        char* pcResult = kParser.Parse(m_acCommandBuffer + m_iCommandIndex, 0);
        if (kParser.m_iError != 0) {
            ReportScriptError(this, "Script %s\nInfixToPostfix Error in line %d", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iResult = ParseFloatExpression();
        if (iResult != -1) {
            int iType = GetVariableType(pcResult);
            if (iType == 0) return false;
            EmitWord(function);
            EmitByte((unsigned char)iResult);
            EmitByte((unsigned char)iType);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, &m_acCommandBuffer[0], iType);
            m_iCompiledScriptLength += iType;
            return true;
        }
        return false;
    }
    case 0x10d: {   // Show
        int iIndex;
        if (!ParseArgument()) return false;
        char cType = ParseVariableReference(&iIndex, 1);
        if (cType == 0) return false;
        EmitWord(function);
        if (m_pTargetReference != 0) {
            EmitByte('R');
            EmitInt((int)m_pTargetReference);
        }
        else if (m_pTargetObject != 0) {
            EmitByte('M');
            EmitInt((int)m_pTargetObject);
        }
        if (cType == 'G') {
            EmitByte((unsigned char)toupper(((GlobalVariable*)iIndex)->m_cValueType));
            EmitInt(iIndex);
        }
        else {
            EmitByte(cType);
            EmitShort((short)(iIndex + 1));
        }
        return true;
    }
    case 0x126: {
        int nLen = ParseArgument();
        EmitWord(function);
        EmitShort((short)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        return true;
    }
    case 0x12a: {   // set the console object's comment
        Element* pMenu = UI_FindMenu(DAT_007d2ecc);
        if (pMenu == 0) {
            ReportScriptError(this, "No console menu found.");
            return false;
        }
        PropertyKey kKey;
        kKey.m_id = *(UI_ID*)&DAT_007d2f7c;
        PropertyValue kValue = pMenu->GetProperty(kKey, 8, 0, 0);
        m_pTargetReference = (Reference*)kValue.m_pPointer;
        if (m_pTargetReference == 0 || m_pTargetReference->m_pBaseObject == 0) {
            ReportScriptError(this, "No object found on the console menu.");
            return false;
        }
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "You need to enter a comment for the slected object!");
            return false;
        }
        if (nLen >= 0x200) {
            ReportScriptError(this, "Your comment is too big. Please limit your comment to 512 characters or less.");
            return false;
        }
        EmitWord(function);
        EmitInt((int)m_pTargetReference);
        EmitShort((short)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        return true;
    }
    case 0x139: {
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "You need to enter a file that you want to map!");
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->GetGameFile(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "File not found.");
            return false;
        }
        EmitWord(function);
        EmitShort((short)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        return true;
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
        EmitWord(function);
        return true;
    case 0x1003: {   // StreamMusic
        int iQuotes = 0;
        const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '"') {
                iQuotes++;
            }
            pcChar++;
        }
        if (iQuotes > 1 && (iQuotes & 1) == 0) {
            char* pcFirst = strchr(m_acCommandBuffer, '"');
            *pcFirst = ' ';
            pcFirst++;
            char* pcSecond = strchr(m_acCommandBuffer, '"');
            *pcSecond = '\0';
            int nLen = strlen(pcFirst);
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcFirst, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1004: {   // Position
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fZ = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fRot = (float)atof(m_acTokenBuffer);
        EmitWord(function);
        EmitFloat(fX);
        EmitFloat(fY);
        EmitFloat(fZ);
        EmitFloat(fRot);
        return true;
    }
    case 0x1005: {   // PositionCell
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fZ = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fRot = (float)atof(m_acTokenBuffer);
        int nLen = ParseArgument();
        if (nLen != 0) {
            EmitWord(function);
            EmitFloat(fX);
            EmitFloat(fY);
            EmitFloat(fZ);
            EmitFloat(fRot);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1006:
    case 0x1007:
    case 0x1008:
    case 0x1009: {   // Move / MoveWorld
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = (char)toupper(m_acTokenBuffer[0]);
        int nOK = ParseArgument();
        if (nOK != 0) {
            float fValue = (float)atof(m_acTokenBuffer);
            EmitWord(function);
            EmitByte(cAxis);
            EmitFloat(fValue);
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x100c:
    case 0x100e:
    case 0x100f: {   // SetAngle
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = (char)toupper(m_acTokenBuffer[0]);
        EmitWord(function);
        EmitByte(cAxis);
        return true;
    }
    case 0x100a: {   // GetPos
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = (char)toupper(m_acTokenBuffer[0]);
        EmitWord(function);
        EmitByte(cAxis);
        return true;
    }
    case 0x100b:
    case 0x100d: {   // SetPos / GetPos
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an axis (X,Y,Z) on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        char cAxis = (char)toupper(m_acTokenBuffer[0]);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            float fValue = (float)atof(m_acTokenBuffer);
            EmitWord(function);
            EmitByte(cAxis);
            EmitFloat(fValue);
            return true;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        int iType = GetVariableType(pcStringBuffer);
        if (iType == 4) {
            if (m_acCommandBuffer[0] == 's' || m_acCommandBuffer[0] == 'l' || m_acCommandBuffer[0] == 'f') {
                EmitWord(function);
                EmitByte(cAxis);
                EmitInt(*(int*)m_acCommandBuffer);
                return true;
            }
            ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (iType == 0) return false;
        ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1014: {   // PlayGroup
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an animation group on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        unsigned char ucIndex = 0;
        const char* pcGroup = m_acTokenBuffer;
        do {
            if (_stricmp(pcGroup, DAT_0078a970[ucIndex]) == 0) {
                if (ucIndex == 0xff) {
                    ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcGroup, m_iCurrentLine);
                    return false;
                }
                int nOK = ParseArgument();
                int iCount = 0;
                if (nOK != 0) {
                    iCount = atoi(m_acTokenBuffer);
                }
                EmitWord(function);
                EmitShort((short)ucIndex);
                EmitByte((unsigned char)iCount);
                return true;
            }
            ucIndex++;
        } while (ucIndex < 0x96);
        ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcGroup, m_iCurrentLine);
        return false;
    }
    case 0x1015: {   // LoopGroup
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an animation group on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        unsigned char ucIndex = 0;
        const char* pcGroup = m_acTokenBuffer;
        do {
            if (_stricmp(pcGroup, DAT_0078a970[ucIndex]) == 0) {
                if (ucIndex == 0xff) {
                    ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcGroup, m_iCurrentLine);
                    return false;
                }
                if (!ParseArgument()) {
                    ReportScriptError(this, "Script %s\nAnimation group loop count not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                    return false;
                }
                int iCount = atoi(m_acTokenBuffer);
                int nOK = ParseArgument();
                int iCount2 = 0;
                if (nOK != 0) {
                    iCount2 = atoi(m_acTokenBuffer);
                }
                EmitWord(function);
                EmitShort((short)ucIndex);
                EmitByte((unsigned char)iCount);
                EmitByte((unsigned char)iCount2);
                return true;
            }
            ucIndex++;
        } while (ucIndex < 0x96);
        ReportScriptError(this, "Script %s\nAnimation group \"%s\" not found on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcGroup, m_iCurrentLine);
        return false;
    }
    case 0x101b:
    case 0x101c:
    case 0x101d: {   // StartScript
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nNeed a script id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->FindScriptByName(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nScript %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (nLen < 4) nLen = 4;
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        return true;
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
        EmitWord(function);
        return true;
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
        EmitWord(function);
        return true;
    case 0x1002:   // PlaySound
    case 0x112c:
    case 0x112e:
    case 0x1151:
    case 0x1188: {
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->FindSound(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nSound %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            if (nLen < 4) nLen = 4;
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nWell what sound do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x112b:
    case 0x112d:
    case 0x112f: {
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nWell what sound do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->FindSound(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nSound %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a volume on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fVolume = (float)atof(m_acTokenBuffer);
        if (fVolume < 0.0f || fVolume > 1.0f) {
            ReportScriptError(this, "Script %s\nYour volume must be between 0.0 and 1.0 on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a pitch on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fPitch = (float)atof(m_acTokenBuffer);
        unsigned int uiLen = 4;
        if (nLen > 3) uiLen = nLen;
        EmitWord(function);
        EmitByte((unsigned char)uiLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, uiLen);
        m_iCompiledScriptLength += uiLen;
        EmitFloat(fVolume);
        EmitFloat(fPitch);
        return true;
    }
    case 0x1162: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter target x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter target y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        EmitWord(function);
        EmitFloat(fX);
        EmitFloat(fY);
        return true;
    }
    case 0x10d6:
    case 0x1112:
    case 0x1152: {
        int nLen = ParseArgument();
        if (nLen != 0) {
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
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
        EmitWord(function);
        EmitShort((short)iX);
        EmitShort((short)iY);
        return true;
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
            EmitWord(function);
            EmitFloat(fValue);
            return true;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        int iType = GetVariableType(pcStringBuffer);
        if (iType == 4) {
            if (m_acCommandBuffer[0] == 's' || m_acCommandBuffer[0] == 'l' || m_acCommandBuffer[0] == 'f') {
                EmitWord(function);
                EmitInt(*(int*)m_acCommandBuffer);
                return true;
            }
            ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (iType == 0) return false;
        ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1138: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Magic Effect name on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        short sIndex = 0;
        int* piMonth = DAT_0079454c;
        do {
            if (_stricmp(DAT_00794800[*piMonth * 5], m_acTokenBuffer) == 0) {
                EmitWord(function);
                EmitShort(sIndex);
                return true;
            }
            piMonth++;
            sIndex++;
        } while ((int)piMonth < 0x794788);
        return true;
    }
    case 0x11ac: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a value (float or int) on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            float fValue = (float)atof(m_acTokenBuffer);
            EmitWord(function);
            EmitFloat(fValue);
            return true;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        int iType = GetVariableType(pcStringBuffer);
        if (iType == 4) {
            if (m_acCommandBuffer[0] == 's' || m_acCommandBuffer[0] == 'l' || m_acCommandBuffer[0] == 'f') {
                EmitWord(function);
                EmitInt(*(int*)m_acCommandBuffer);
                return true;
            }
            ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (iType == 0) return false;
        ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1001:   // GetDistance
    case 0x1019:   // StartCombat
    case 0x10fc:
    case 0x114e:
    case 0x1150: {
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (_stricmp(m_acTokenBuffer, "player") != 0 && g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            if (nLen < 4) nLen = 4;
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1021:   // Random
    case 0x1156:
    case 0x1198: {
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iValue = atoi(m_acTokenBuffer);
        EmitWord(function);
        EmitShort((short)iValue);
        return true;
    }
    case 0x1022:   // AddTopic
    case 0x10cd: {   // GetJournalIndex
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->FindDialogue(m_acTokenBuffer) != 0) {
                if (nLen < 4) nLen = 4;
                EmitWord(function);
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
                m_iCompiledScriptLength += nLen;
                return true;
            }
            ReportScriptError(this, "Script %s\nDialogue topic %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        ReportScriptError(this, "Script %s\nFunction needs to have a dialogue topic ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10cc:
    case 0x11aa: {
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nJournal needs to have a dialogue jounal ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->FindDialogue(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nDialogue topic %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        int iOK = ParseArgument();
        if (iOK != 0) {
            if (m_acTokenBuffer[0] <= '9') {
                int iIndex = atoi(m_acTokenBuffer);
                EmitWord(function);
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
                m_iCompiledScriptLength += nLen;
                EmitShort((short)iIndex);
                EmitShort(0xffff);
                return true;
            }
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            int iType = GetVariableType(pcSecondBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            EmitInt(*(int*)m_acCommandBuffer);
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a journal index on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10d4:   // AddItem
    case 0x10d5:
    case 0x110d: {
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        int iOK = ParseArgument();
        if (iOK != 0) {
            int iCount = atoi(m_acTokenBuffer);
            if (iCount == 0 && DAT_007cec14 != 0) {
                GlobalVariable* pGlobal = g_pDataHandler->m_pNonDynamicData->FindGlobalVariable(m_acTokenBuffer);
                if (pGlobal == 0) {
                    int i = 0;
                    const char** ppNames = &DAT_007a9540[1];
                    do {
                        if (_stricmp(ppNames[-1], m_acTokenBuffer) == 0 || _stricmp(ppNames[0], m_acTokenBuffer) == 0) {
                            if (*(int*)&DAT_007a9540[i * 3 + 2] != 0xffff) {
                                iCount = (int)((Script*)DAT_007cec14)->executeScriptOpCode(*(int*)&DAT_007a9540[i * 3 + 2], 0, 0);
                            }
                            break;
                        }
                        i++;
                        ppNames += 3;
                    } while ((int)ppNames < 0x7aaa20);
                }
                else {
                    iCount = (int)pGlobal->m_fValue;
                }
            }
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            EmitShort((short)iCount);
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a count on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }

    case 0x1195: {   // PlaceItem
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an X coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Y coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
            return true;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        float fSavedIndex = *(float*)&m_iCommandIndex;
        int iType = GetVariableType(pcStringBuffer);
        if (iType != 4) {
            if (iType == 0) return false;
            ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acCommandBuffer[0] == 's' || m_acCommandBuffer[0] == 'l' || m_acCommandBuffer[0] == 'f') {
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
            return true;
        }
        ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1000: {   // MessageBox
        int iQuotes = 0;
        const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '"') {
                iQuotes++;
            }
            pcChar++;
        }
        if (iQuotes < 2 || (iQuotes & 1)) {
            ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iPercent = 0;
        pcChar = m_acCommandBuffer;
        while (*pcChar) {
            if (*pcChar == '%') {
                iPercent++;
            }
            pcChar++;
        }
        if (iPercent > 9) {
            ReportScriptError(this, "Script %s\nMax variables of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
        }
        EmitWord(function);
        char* pcFirst = strchr(m_acCommandBuffer, '"');
        *pcFirst = ' ';
        pcFirst++;
        char* pcSecond = strchr(m_acCommandBuffer, '"');
        *pcSecond = '\0';
        int nLen = strlen(pcFirst);
        EmitShort((short)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcFirst, nLen);
        m_iCompiledScriptLength += nLen;
        memset(m_acCommandBuffer, ' ', pcSecond - m_acCommandBuffer);
        EmitByte((unsigned char)iPercent);
        int i = 0;
        if (iPercent > 0) {
            do {
                m_pTargetReference = 0;
                ParseArgument();
                int iIndex;
                char cType = ParseVariableReference(&iIndex, 1);
                if (cType == 0) return false;
                if (m_pTargetReference != 0) {
                    EmitByte('r');
                    EmitString(m_pTargetReference->m_pBaseObject->GetObjectID());
                }
                EmitByte(cType);
                if (cType == 'G') {
                    EmitString(((BaseObject*)iIndex)->GetObjectID());
                }
                else {
                    EmitShort((short)(iIndex + 1));
                }
                i++;
            } while (i < iPercent);
        }
        iQuotes = 0;
        pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '"') {
                iQuotes++;
            }
            pcChar++;
        }
        int iButtons = iQuotes / 2;
        if (iButtons > 9) {
            ReportScriptError(this, "Script %s\nMax buttons of %d exceded on line %d.", m_kScriptHeader.m_szName, 10, m_iCurrentLine);
        }
        EmitByte((unsigned char)iButtons);
        if (iButtons > 0) {
            do {
                ParseArgument();
                int nLen = strlen(m_acTokenBuffer) + 1;
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
                m_iCompiledScriptLength += nLen;
            } while (--iButtons);
        }
        return true;
    }
    case 0x1196: {   // PlaceItemCell
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nFunction needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        int nCellLen = ParseArgument();
        if (nCellLen == 0) {
            ReportScriptError(this, "Script %s\nFunction needs to have a Cell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->GetCellByName(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nCell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (nCellLen < 4) nCellLen = 4;
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitByte((unsigned char)nCellLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nCellLen);
        m_iCompiledScriptLength += nCellLen;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an X coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Y coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z coordinate on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
        }
        else {
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            float fSavedIndex = *(float*)&m_iCommandIndex;
            int iType = GetVariableType(pcStringBuffer);
            if (iType != 4) {
                if (iType == 0) return false;
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (m_acCommandBuffer[0] != 's' && m_acCommandBuffer[0] != 'l' && m_acCommandBuffer[0] != 'f') {
                ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a Z rotation on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acTokenBuffer[0] <= '9') {
            EmitFloat((float)atof(m_acTokenBuffer));
            return true;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        float fSavedIndex = *(float*)&m_iCommandIndex;
        int iType = GetVariableType(pcStringBuffer);
        if (iType != 4) {
            if (iType == 0) return false;
            ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (m_acCommandBuffer[0] == 's' || m_acCommandBuffer[0] == 'l' || m_acCommandBuffer[0] == 'f') {
            EmitInt(*(int*)m_acCommandBuffer);
            *(float*)&m_iCommandIndex = fSavedIndex;
            return true;
        }
        ReportScriptError(this, "Script %s\nOnly local variables allowed on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }

    case 0x11a6:
    case 0x11a7: {   // AddToLevCreature
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nLeveledCreature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            if (((BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer))->m_kObjectType.Get() != 0x4356454c /* LEVC */) {
                ReportScriptError(this, "Script %s\nObject %s on line %d must be a LeveledCreature.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            if (nLen < 4) nLen = 4;
            int nLen2 = ParseArgument();
            if (nLen2 == 0) {
                ReportScriptError(this, "Script %s\nFunction needs to have a Creature, NPC, or LeveledCreature ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nCreature, NPC, or LeveledCreature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            int iType = ((BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer))->m_kObjectType.Get();
            if (iType != 0x41455243 /* CREA */ && iType != 0x5f43504e /* NPC_ */ && iType != 0x4356454c /* LEVC */) {
                ReportScriptError(this, "Script %s\nObject %s on line %d must be an NPC, Creature, or LeveledCreature.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            if (nLen2 < 4) nLen2 = 4;
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter a PC level on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            float fLevel = (float)atof(m_acTokenBuffer);
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            EmitByte((unsigned char)nLen2);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nLen2);
            m_iCompiledScriptLength += nLen2;
            EmitFloat(fLevel);
            return true;
        }
        ReportScriptError(this, "Script %s\nFunction needs to have an LeveledCreature ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x11a8:
    case 0x11a9: {   // AddToLevItem
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s LeveledScript %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            if (((BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer))->m_kObjectType.Get() != 0x4956454c /* LEVI */) {
                ReportScriptError(this, "Script %s\nObject %s on line %d must be a LeveledItem.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            if (nLen < 4) nLen = 4;
            int nLen2 = ParseArgument();
            if (nLen2 == 0) {
                ReportScriptError(this, "Script %s\nFunction needs to have an object ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nObject %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            int iType = ((BaseObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer))->m_kObjectType.Get();
            if (iType == 0x524f4f44 /* DOOR */ || iType == 0x48434e45 /* ENCH */ || iType == 0x41455243 /* CREA */ || iType == 0x4356454c /* LEVC */ ||
                iType == 0x49544341 /* ACTI */ || iType == 0x4c455053 /* SPEL */ || iType == 0x59444f42 /* BODY */ || iType == 0x54415453 /* STAT */ ||
                iType == 0x544e4f43 /* CONT */ || iType == 0x5f43504e /* NPC_ */) {
                ReportScriptError(this, "Script %s\nObject %s on line %d is invalid type.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcSecondBuffer, m_acTokenBuffer);
            if (nLen2 < 4) nLen2 = 4;
            if (!ParseArgument()) {
                ReportScriptError(this, "Script %s\nYou need to enter a PC level on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            float fLevel = (float)atof(m_acTokenBuffer);
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            EmitByte((unsigned char)nLen2);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nLen2);
            m_iCompiledScriptLength += nLen2;
            EmitFloat(fLevel);
            return true;
        }
        ReportScriptError(this, "Script %s\nFunction needs to have an LeveledItem ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10e6:
    case 0x11ba: {   // PlaceItem-ish with distance and direction
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a count on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iCount = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a distance on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fDistance = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a direction on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iDirection = atoi(m_acTokenBuffer);
        if (iDirection < 0 || iDirection > 3) {
            ReportScriptError(this, "Script %s\nThe direction entered is wrong on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitShort((short)iCount);
        EmitFloat(fDistance);
        EmitShort((short)iDirection);
        return true;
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
    case 0x1199: {   // RemoveItem / DropSoulGem / ...
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            if (nLen < 4) nLen = 4;
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10eb: {   // AddSoulGem
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            if (nLen < 4) nLen = 4;
            int nLen2 = ParseArgument();
            if (nLen2 == 0) {
                ReportScriptError(this, "Script %s\nItem function needs to have two item IDs after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) != 0) {
                strcpy(pcSecondBuffer, m_acTokenBuffer);
                if (nLen2 < 4) nLen2 = 4;
                EmitWord(function);
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
                m_iCompiledScriptLength += nLen;
                EmitByte((unsigned char)nLen2);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nLen2);
                m_iCompiledScriptLength += nLen2;
                return true;
            }
            ReportScriptError(this, "Script %s\nItem %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        ReportScriptError(this, "Script %s\nItem function needs to have an item ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10c9: {   // Choice
        EmitWord(function);
        while (m_acCommandBuffer[m_iCommandIndex] == '\t' || m_acCommandBuffer[m_iCommandIndex] == ' ' || m_acCommandBuffer[m_iCommandIndex] == ',') {
            m_iCommandIndex++;
        }
        int nLen = strlen(m_acCommandBuffer + m_iCommandIndex);
        EmitShort((short)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acCommandBuffer + m_iCommandIndex, nLen);
        m_iCompiledScriptLength += nLen;
        return true;
    }
    case 0x109f:
    case 0x10d0:
    case 0x10d1:
    case 0x10d2:
    case 0x10d3:
    case 0x10d7:
    case 0x110c:
    case 0x113b: {   // GetEffect / ...
        int nLen = ParseArgument();
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        if (nLen != 0) {
            if (nLen < 4) nLen = 4;
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        return true;
    }
    case 0x10d8:
    case 0x10d9: {   // PlaySound3D / ...
        int nOK = ParseArgument();
        if (nOK == 0) {
            ReportScriptError(this, "Script %s\nYou need to enter a value on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fValue = (float)atof(m_acTokenBuffer);
        int nLen = ParseArgument();
        EmitWord(function);
        EmitFloat(fValue);
        EmitByte((unsigned char)nLen);
        if (nLen != 0) {
            if (nLen < 4) nLen = 4;
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        return true;
    }
    case 0x10f3: {   // AIActivate
        int nLen = ParseArgument();
        if (nLen != 0) {
            const char* pcTarget = m_acTokenBuffer;
            if (_stricmp(pcTarget, "player") == 0 || g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(pcTarget) != 0) {
                if (nLen < 4) nLen = 4;
                int nOK = ParseArgument();
                EmitWord(function);
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcTarget, nLen);
                m_iCompiledScriptLength += nLen;
                EmitByte((unsigned char)nOK);
                return true;
            }
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcTarget, m_iCurrentLine);
            return false;
        }
        ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x10f4:
    case 0x10f6: {   // AIEscort / AIFollow
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        const char* pcTarget = m_acTokenBuffer;
        if (_stricmp(pcTarget, "player") != 0 && g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(pcTarget) == 0) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcTarget, m_iCurrentLine);
            return false;
        }
        if (nLen < 4) nLen = 4;
        strcpy(pcStringBuffer, pcTarget);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iDuration = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fZ = (float)atof(m_acTokenBuffer);
        ParseArgument();
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitShort((short)iDuration);
        EmitFloat(fX);
        EmitFloat(fY);
        EmitFloat(fZ);
        return true;
    }
    case 0x10f5:
    case 0x10f7: {   // AIEscortCell / AIFollowCell
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nNeed an NPC/Creature id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        const char* pcTarget = m_acTokenBuffer;
        if (_stricmp(pcTarget, "player") != 0 && g_pDataHandler->m_pNonDynamicData->FindFirstInstanceOfObjectId(pcTarget) == 0) {
            ReportScriptError(this, "Script %s\nNPC/Creature %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, pcTarget, m_iCurrentLine);
            return false;
        }
        if (nLen < 4) nLen = 4;
        strcpy(pcStringBuffer, pcTarget);
        int nCellLen = ParseArgument();
        if (nCellLen == 0) {
            ReportScriptError(this, "Script %s\nNeed a Cell id on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->GetCellByName(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nCell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        if (nCellLen < 4) nCellLen = 4;
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iDuration = atoi(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fZ = (float)atof(m_acTokenBuffer);
        ParseArgument();
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitByte((unsigned char)nCellLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nCellLen);
        m_iCompiledScriptLength += nCellLen;
        EmitShort((short)iDuration);
        EmitFloat(fX);
        EmitFloat(fY);
        EmitFloat(fZ);
        return true;
    }
    case 0x10f8: {   // AITravel
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an x position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fX = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a y position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fY = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a z position on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fZ = (float)atof(m_acTokenBuffer);
        ParseArgument();
        EmitWord(function);
        EmitFloat(fX);
        EmitFloat(fY);
        EmitFloat(fZ);
        return true;
    }
    case 0x10f9: {   // AIWander
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a range on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fRange = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a duration on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fDuration = (float)atof(m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a time on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fTime = (float)atof(m_acTokenBuffer);
        char cIdle = (char)ParseArgument();
        EmitWord(function);
        EmitFloat(fRange);
        EmitFloat(fDuration);
        EmitFloat(fTime);
        int iCountPosition = m_iCompiledScriptLength;
        m_iCompiledScriptLength += 2;
        short sCount = 0;
        while (ParseArgument()) {
            EmitShort((short)atoi(m_acTokenBuffer));
            sCount++;
        }
        *(short*)(iCountPosition + m_pucScriptBuffer) = sCount;
        EmitByte(cIdle);
        return true;
    }
    case 0x1110:
    case 0x1111:
    case 0x1153: {   // SetFactionReaction
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nFaction reaction needs to have a faction ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->FindFaction(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nFaction %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        int nLen2 = ParseArgument();
        if (nLen2 == 0) {
            ReportScriptError(this, "Script %s\nFaction reaction needs to have two faction IDs after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->FindFaction(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nFaction %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcSecondBuffer, m_acTokenBuffer);
        if (nLen2 < 4) nLen2 = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter an amount on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iAmount = atoi(m_acTokenBuffer);
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitByte((unsigned char)nLen2);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nLen2);
        m_iCompiledScriptLength += nLen2;
        EmitInt(iAmount);
        return true;
    }
    case 0x111b: {   // message on a sound
        int iQuotes = 0;
        const char* pcChar = m_acCommandBuffer + m_iCommandIndex;
        while (*pcChar) {
            if (*pcChar == '"') {
                iQuotes++;
            }
            pcChar++;
        }
        if (iQuotes > 1 && (iQuotes & 1) == 0) {
            int nLen = ParseArgument();
            if (nLen == 0) {
                ReportScriptError(this, "Script %s\nYou need to enter a sound filename on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            int nLen2 = ParseArgument();
            if (nLen2 == 0) {
                ReportScriptError(this, "Script %s\nYou need to enter a text message on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (nLen2 >= 0x200) {
                ReportScriptError(this, "Script %s\nYour text message on line %d is too big.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            EmitShort((short)nLen2);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen2);
            m_iCompiledScriptLength += nLen2;
            return true;
        }
        ReportScriptError(this, "Script %s\nSyntax Error Line %d.\r\nMiss mached quotes.", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x111d:
    case 0x111e:
    case 0x111f:
    case 0x1120:
    case 0x1121: {   // AddSpell / ...
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            EmitWord(function);
            EmitString(m_acTokenBuffer);
            return true;
        }
        ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1122: {   // effect integer
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the effect integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iEffect = atoi(m_acTokenBuffer);
        EmitWord(function);
        EmitShort((short)iEffect);
        return true;
    }
    case 0x11ad: {   // RemoveSpell / ...
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            EmitWord(function);
            EmitString(m_acTokenBuffer);
            return true;
        }
        ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1123: {   // Cast
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nSpell %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            strcpy(pcStringBuffer, m_acTokenBuffer);
            if (nLen < 4) nLen = 4;
            int nLen2 = ParseArgument();
            if (nLen2 == 0) {
                ReportScriptError(this, "Script %s\nCast function needs to have a target ID after the spell ID on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
                return false;
            }
            if (g_pDataHandler->m_pNonDynamicData->ResolveObject(m_acTokenBuffer) != 0) {
                strcpy(pcSecondBuffer, m_acTokenBuffer);
                if (nLen2 < 4) nLen2 = 4;
                EmitWord(function);
                EmitByte((unsigned char)nLen);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
                m_iCompiledScriptLength += nLen;
                EmitByte((unsigned char)nLen2);
                memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, nLen2);
                m_iCompiledScriptLength += nLen2;
                return true;
            }
            ReportScriptError(this, "Script %s\nTarget ID %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        ReportScriptError(this, "Script %s\nSpell function needs to have a spell ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1124: {   // ChangeWeather
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nWeather function needs to have a region ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->GetRegionById(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nRegion %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the weather type on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iWeather = atoi(m_acTokenBuffer);
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitShort((short)iWeather);
        return true;
    }
    case 0x1125: {   // region weather chances
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nWeather function needs to have a region ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (g_pDataHandler->m_pNonDynamicData->GetRegionById(m_acTokenBuffer) == 0) {
            ReportScriptError(this, "Script %s\nRegion %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (nLen < 4) nLen = 4;
        int iTotal = 0;
        int i = 0;
        do {
            int nOK = ParseArgument();
            int iChance;
            if (nOK == 0) {
                iChance = 0;
            }
            else {
                iChance = atoi(m_acTokenBuffer);
                if (iChance > 100) {
                    iChance = 100;
                }
            }
            iTotal += iChance;
            pcSecondBuffer[i] = (char)iChance;
            i++;
        } while (i < 10);
        if (iTotal == 100) {
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcSecondBuffer, 10);
            m_iCompiledScriptLength += 10;
            return true;
        }
        ReportScriptError(this, "Script %s\nThe weather chances must total 100 on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1130:
    case 0x1131: {   // FadeIn / FadeOut
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the fade time float on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fTime = (float)atof(m_acTokenBuffer);
        if (fTime > 0.0f && fTime <= 10.0f) {
            EmitWord(function);
            EmitFloat(fTime);
            return true;
        }
        ReportScriptError(this, "Script %s\nYour value on line %d must be greater than 0 and less than or equal to 10", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1145: {   // FadeTo
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the fade target integer alpha on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iAlpha = atoi(m_acTokenBuffer);
        if (iAlpha < 0 || iAlpha > 100) {
            ReportScriptError(this, "Script %s\nYour value on line %d must be greater than or equal to 0 and less than or equal to 100", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter the fade time float on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        float fTime = (float)atof(m_acTokenBuffer);
        if (fTime > 0.0f && fTime <= 10.0f) {
            EmitWord(function);
            EmitInt(iAlpha);
            EmitFloat(fTime);
            return true;
        }
        ReportScriptError(this, "Script %s\nYour value on line %d must be greater than 0 and less than or equal to 10", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x11ab: {   // SetDelete
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a 1 or 0 on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iValue = 0xffffffff;
        if (isdigit(m_acTokenBuffer[0])) {
            iValue = atoi(m_acTokenBuffer);
        }
        if (iValue != 1 && iValue != 0) {
            ReportScriptError(this, "Script %s\nYou need to enter a 1 or 0 on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        EmitWord(function);
        EmitShort((short)iValue);
        return true;
    }
    case 0x1136: {   // lock level
        int nOK = ParseArgument();
        if (nOK != 0) {
            int iLevel = atoi(m_acTokenBuffer);
            EmitWord(function);
            EmitShort((short)iLevel);
            return true;
        }
        ReportScriptError(this, "Script %s\nYou need to enter a lock level integer on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1139: {   // race
        int nLen = ParseArgument();
        if (nLen != 0) {
            if (g_pDataHandler->m_pNonDynamicData->FindRace(m_acTokenBuffer) == 0) {
                ReportScriptError(this, "Script %s\nRace %s was not found on line %d.\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_acTokenBuffer, m_iCurrentLine);
                return false;
            }
            if (nLen < 4) nLen = 4;
            EmitWord(function);
            EmitByte((unsigned char)nLen);
            memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, m_acTokenBuffer, nLen);
            m_iCompiledScriptLength += nLen;
            return true;
        }
        ReportScriptError(this, "Script %s\nRace function needs to have a race ID after it on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
        return false;
    }
    case 0x1155: {   // PlayBink
        int nLen = ParseArgument();
        if (nLen == 0) {
            ReportScriptError(this, "Script %s\nWell what bink do you want me to play on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        strcpy(pcStringBuffer, m_acTokenBuffer);
        if (!ParseArgument()) {
            ReportScriptError(this, "Script %s\nYou need to enter a flag for interupt on line %d?\r\nCompiled script not saved!", m_kScriptHeader.m_szName, m_iCurrentLine);
            return false;
        }
        int iFlag = atoi(m_acTokenBuffer);
        EmitWord(function);
        EmitByte((unsigned char)nLen);
        memcpy(m_iCompiledScriptLength + m_pucScriptBuffer, pcStringBuffer, nLen);
        m_iCompiledScriptLength += nLen;
        EmitByte((unsigned char)iFlag);
        return true;
    }
    case 0x10c:
    default:
        break;
    }
    return true;
}
