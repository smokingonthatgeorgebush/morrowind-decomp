// TES3::Script: reading local variables, from the script's own values or
// from those of the reference running it.
#include <game/debug.h>
#include <game/script.h>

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
