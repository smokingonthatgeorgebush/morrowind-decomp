// Script::GetLocalVarIndexAndType.
#include <string.h>
#include <game/script.h>

char Script::GetLocalVarIndexAndType(const char* pcName, int* piIndex) {
    unsigned int i = 0;
    *piIndex = i;
    for (; i < m_kHeader.m_uiShortCount; i++, (*piIndex)++) {
        if (m_ppcShortVarNames[i] && !_stricmp(m_ppcShortVarNames[i], pcName)) return 's';
    }
    i = 0;
    *piIndex = i;
    for (; i < m_kHeader.m_uiLongCount; i++, (*piIndex)++) {
        if (m_ppcLongVarNames[i] && !_stricmp(m_ppcLongVarNames[i], pcName)) return 'l';
    }
    i = 0;
    *piIndex = i;
    for (; i < m_kHeader.m_uiFloatCount; i++, (*piIndex)++) {
        if (m_ppcFloatVarNames[i] && !_stricmp(m_ppcFloatVarNames[i], pcName)) return 'f';
    }
    return 0;
}
