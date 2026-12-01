// TES3::ScriptCompiler: construction and destruction.
#include <stdlib.h>
#include <game/debug.h>
#include <game/script.h>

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
    if (g_iScriptFunctionNameCount != 0x11BD) FUN_00476e20("The script function list doesn't have all the names filled in.\r\n");
}

ScriptCompiler::~ScriptCompiler() {
    free(m_pcScriptLineBuffer);
    free(m_pucScriptBuffer);
}
