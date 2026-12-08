// Reporting a compile error: log it and note that there was one.
#include <stdarg.h>
#include <stdio.h>
#include <game/debug.h>
#include <game/script.h>
#include <game/world_controller.h>

void ReportScriptError(ScriptCompiler* pCompiler, const char* pcFormat, ...) {
    char acBuffer[260];
    va_list args;
    va_start(args, pcFormat);
    vsprintf(acBuffer, pcFormat, args);
    if (DAT_007cec0c == 1) {
        ConsolePrintf(g_pWorldController, acBuffer);
    } else {
        ReportWarning(acBuffer);
    }
    DAT_007cec10 = 1;
}

void ReportScriptSyntaxError(ScriptCompiler* pCompiler, const char* pcFormat, ...) {
    char acBuffer[260];
    va_list args;
    va_start(args, pcFormat);
    vsprintf(acBuffer, pcFormat, args);
    if (DAT_007cec0c == 1) {
        ConsolePrintf(g_pWorldController, acBuffer);
    } else {
        ReportWarning(acBuffer);
    }
    pCompiler->m_kScriptHeader.m_uiLocalVarNameSize = 0;
    DAT_007cec10 = 1;
}
