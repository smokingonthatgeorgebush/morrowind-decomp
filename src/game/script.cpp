// TES3::Script: construction, and reading local variables, from the
// script's own values or from those of the reference running it.
#include <stdlib.h>
#include <string.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/script.h>

// The interpreter's state, which a new script resets (not identified yet).
extern int DAT_007cead0[10];
extern int DAT_007ce944[10];
extern int DAT_007cebd0;
extern int DAT_007cebd4;
extern char DAT_007cebdc;
extern int DAT_007cec00;
extern int DAT_007cebcc;

Script::Script() {
    memset(&m_kHeader, 0, sizeof(m_kHeader));
    memset(DAT_007cead0, 0, sizeof(DAT_007cead0));
    memset(DAT_007ce944, 0, sizeof(DAT_007ce944));
    m_ppcShortVarNames = 0;
    m_ppcLongVarNames = 0;
    m_ppcFloatVarNames = 0;
    m_pcVarNames = 0;
    m_pucMachineCode = 0;
    m_pUnknown54 = 0;
    g_pScriptLocalVariables = 0;
    DAT_007cebd0 = 0;
    DAT_007cebd4 = 0;
    DAT_007cebdc = 0;
    DAT_007cec00 = 0;
    DAT_007cebcc = 0;
    g_uiScriptOpCode = 0xFFFF;
    m_kObjectType.m_iType = 0x54504353;   // SCPT
}

short Script::GetShortValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiShortCount) {
        ReportWarning("Trying to access short %d in script %s when there are only %d local shorts.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiShortCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_psShortValues[uiIndex];
    return m_kVarValues.m_psShortValues[uiIndex];
}

long Script::GetLongValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiLongCount) {
        ReportWarning("Trying to access long %d in script %s when there are only %d local longs.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiLongCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_plLongValues[uiIndex];
    return m_kVarValues.m_plLongValues[uiIndex];
}

float Script::GetFloatValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiFloatCount) {
        ReportWarning("Trying to access float %d in script %s when there are only %d local floats.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiFloatCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_pfFloatValues[uiIndex];
    return m_kVarValues.m_pfFloatValues[uiIndex];
}

// Takes copies of the compiled machine code and variable names.
void Script::SetToCompiledResult(ScriptHeader* pHeader, void* pMachineCode, const char* pcVarNames, bool bUnknown) {
    m_kHeader = *pHeader;
    free(m_pcVarNames);
    m_pcVarNames = 0;
    if (m_kHeader.m_uiLocalVarNameSize) {
        m_pcVarNames = (char*)calloc(1, m_kHeader.m_uiLocalVarNameSize);
        memcpy(m_pcVarNames, pcVarNames, m_kHeader.m_uiLocalVarNameSize);
    }
    free(m_pucMachineCode);
    m_pucMachineCode = 0;
    if (m_kHeader.m_uiDataSize) {
        m_pucMachineCode = (unsigned char*)calloc(1, m_kHeader.m_uiDataSize);
        memcpy(m_pucMachineCode, pMachineCode, m_kHeader.m_uiDataSize);
    }
    ResetEventsAndVars();
    if (bUnknown) FUN_004fdb00();
}

ScriptVariables::~ScriptVariables() {
    if (m_pHitWeapons) {
        while (m_pHitWeapons->m_uiCount) {
            WeaponHitFlags* pFlags = (WeaponHitFlags*)m_pHitWeapons->GetFirst()->m_pData;
            m_pHitWeapons->RemoveData(pFlags);
            delete pFlags;
        }
        delete m_pHitWeapons;
        m_pHitWeapons = 0;
    }
    free(m_psShortValues);
    free(m_plLongValues);
    free(m_pfFloatValues);
}

Script::~Script() {
    free(m_ppcShortVarNames);
    free(m_ppcLongVarNames);
    free(m_ppcFloatVarNames);
    free(m_pcVarNames);
    free(m_pucMachineCode);
    free(m_pUnknown54);
}
