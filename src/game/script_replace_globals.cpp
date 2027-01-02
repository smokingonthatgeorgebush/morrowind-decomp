// Script::ReplaceGlobalsInData: an expression in a compiled script holds the names of the objects it uses.
// Each name is replaced by a pointer to its object, in the same bytes, and its letter by the capital one.
#include <ctype.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/script_opcodes.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

extern int g_iScriptParamTextLength;         // 0x007cebb8

void ReportScriptError(Script* pScript, const char* pcFormat, ...);   // 0x004fd9c0

// Copies the name after a letter and a length, and returns the length. A name of four characters may have been
// a pointer before, with its zero bytes marked: the marks at its end are taken off again.
static inline int ReadName(Script* pScript, char* pcName, const char* pcText, char* pcZeros, char& rcZeroCount) {
    int iLength = pcText[1];
    memcpy(pcName, pcText + 2, iLength);
    pcName[iLength] = 0;
    if (iLength == 4) {
        for (int i = 3; pcName[i] == '#'; i--) {
            bool bFound = false;
            for (int j = 0; j < rcZeroCount; j++) {
                if (pcZeros[j] == pcText + 2 + i - (char*)pScript->m_pucMachineCode - g_iScriptProgramCounter) bFound = true;
                if (bFound) pcZeros[j] = pcZeros[j + 1];
            }
            if (bFound) rcZeroCount--;
            pcName[i] = 0;
        }
    }
    return iLength;
}

// Starts a resolved name: the new letter, and the characters are blanked out.
static inline void BlankName(char* pcText, char cType, int iLength) {
    pcText[0] = cType;
    memset(pcText + 2, '@', iLength);
}

void Script::ReplaceGlobalsInData(int iOperandSize) {   // 0x004fe910
    char cZeroCount = 0;
    char acZeros[10];
    char* pcName = g_kThreadSafeStringBuffer.Get();
    if (iOperandSize) {
        g_iScriptProgramCounter -= iOperandSize;
        for (int i = 0; i < iOperandSize; i++) {
            if (!m_pucMachineCode[g_iScriptProgramCounter + i]) {
                m_pucMachineCode[g_iScriptProgramCounter + i] = '#';
                if (cZeroCount >= 10) ReportError("Need more room for zero pointers in Script::ReplaceGlobalsInData");
                acZeros[cZeroCount++] = (char)i;
            }
        }
    }

    // Each part of the expression follows a space.
    char* pcText = 0;
    for (int i = 0; !pcText && i < g_iScriptParamTextLength; i++) {
        switch ((char)m_pucMachineCode[g_iScriptProgramCounter + i]) {
        case 'S':
        case 'L':
        case 'F':
            i += 3;
            break;
        case 'M':
        case 'R':
        case 'T':
        case 'A':
        case 'B':
        case 'D':
            i += (char)m_pucMachineCode[g_iScriptProgramCounter + i + 1];
            break;
        case ' ':
            pcText = (char*)m_pucMachineCode + g_iScriptProgramCounter + i;
            break;
        }
    }
    while (pcText && pcText - (char*)m_pucMachineCode - g_iScriptProgramCounter + 1 < g_iScriptParamTextLength) {
        switch (*++pcText) {
        case 'X':   // a function
            g_iScriptOpCode = *(short*)(pcText + 1);
            if (g_iScriptOpCode >= 0x1000 && g_iScriptOpCode < SCRIPT_OP_END_OF_FUNCTIONS) pcText += 3;
            break;
        case 's':
        case 'l':
        case 'f':
            pcText += 3;
            break;
        case 'G': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            GlobalVariable* p = g_pDataHandler->GetNonDynamicData()->FindGlobalVariable(pcName);
            if (!p) ReportScriptError(this, "Expression Error Unable to find global variable \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, (char)toupper(p->m_cValueType), iLength);
            *(GlobalVariable**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'm': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Script* p = g_pDataHandler->GetNonDynamicData()->FindScriptByName(pcName);
            if (!p) ReportScriptError(this, "Expression Error Unable to find global script \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'M', iLength);
            *(Script**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'o': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcName);
            if (p) {
                switch (g_iScriptOpCode) {
                case SCRIPT_OP_HIT_ATTEMPT_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || p->m_kObjectType.Get() == OBJECT_TYPE_AMMO) {
                        m_kVarValues.SetWeaponHit08((Weapon*)p);
                    }
                    break;
                case SCRIPT_OP_HIT_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || p->m_kObjectType.Get() == OBJECT_TYPE_AMMO) {
                        m_kVarValues.SetWeaponHit04((Weapon*)p);
                    }
                    break;
                case SCRIPT_OP_REPAIRED_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL) m_kVarValues.SetWeaponHit01((Weapon*)p);
                    break;
                }
            } else {
                ReportError("Expression Error Unable to find object \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            }
            BlankName(pcText, 'O', iLength);
            *(BaseObject**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 't': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Faction* p = g_pDataHandler->GetNonDynamicData()->FindFaction(pcName);
            if (!p) ReportError("Expression Error Unable to find faction id \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'T', iLength);
            *(Faction**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'a': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Race* p = g_pDataHandler->GetNonDynamicData()->FindRace(pcName);
            if (!p) ReportError("Expression Error Unable to find race id \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'A', iLength);
            *(Race**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'b': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Sound* p = g_pDataHandler->GetNonDynamicData()->FindSound(pcName);
            if (!p) ReportError("Expression Error Unable to find sound id \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'B', iLength);
            *(Sound**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'd': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Dialogue* p = g_pDataHandler->GetNonDynamicData()->FindDialogue(pcName);
            if (!p) ReportError("Expression Error Unable to find dialogue id \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'D', iLength);
            *(Dialogue**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'c': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            Cell* p = g_pDataHandler->GetNonDynamicData()->GetCellByName(pcName);
            if (!p) ReportError("Expression Error Unable to find cell id \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            BlankName(pcText, 'C', iLength);
            *(Cell**)(pcText + 2) = p;
            pcText += iLength + 2;
            break;
        }
        case 'r': {
            int iLength = ReadName(this, pcName, pcText, acZeros, cZeroCount);
            if (!_stricmp(pcName, "Player")) {
                g_pScriptVariableReference = g_pWorldController->GetMobilePlayer()->m_pReference;
            } else {
                g_pScriptVariableReference = g_pDataHandler->GetNonDynamicData()->FindFirstInstanceOfObjectId(pcName);
            }
            if (!g_pScriptVariableReference) {
                ReportError("Expression Error Unable to find referenced object \"%s\" in script %s.", pcName, m_kHeader.m_szName);
            }
            BlankName(pcText, 'R', iLength);
            *(Reference**)(pcText + 2) = g_pScriptVariableReference;
            pcText += iLength + 2;
            break;
        }
        }
        pcText = strchr(pcText, ' ');
    }

    if (iOperandSize) {
        for (; cZeroCount; cZeroCount--) m_pucMachineCode[g_iScriptProgramCounter + acZeros[cZeroCount - 1]] = 0;
        g_iScriptProgramCounter += iOperandSize;
    }
}
