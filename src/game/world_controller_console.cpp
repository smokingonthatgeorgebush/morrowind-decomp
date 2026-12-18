// The runtime trace logger: a formatted line shown in the console while it is
// open.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <game/script.h>
#include <game/ui.h>

extern UI_ID g_idMenuConsole;                      // 0x007d2ecc

void ConsolePrintf(void* pWorldController, const char* pcFormat, ...) {   // 0x0040f970
    if (UI_FindMenu(g_idMenuConsole)) {
        va_list kArguments;
        va_start(kArguments, pcFormat);
        char acLine[260];
        vsprintf(acLine, pcFormat, kArguments);
        int iLength = strlen(acLine);
        for (int i = 0; i < iLength; ++i) {
            if (acLine[i] == '\r' || acLine[i] == '\n') {
                acLine[i] = ' ';
            }
        }
        UI_ConsoleLogResult(acLine, false);
    }
}
