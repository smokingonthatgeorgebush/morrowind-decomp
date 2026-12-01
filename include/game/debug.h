// Debug output. The release build's debug functions have empty bodies, and
// the linker folded every empty function into one "ret" at 0x006e9a00; calls
// to it still evaluate their arguments, so they remain in the code.
#ifndef GAME_DEBUG_H
#define GAME_DEBUG_H

void DebugTrace(...);   // 0x006e9a00

void FUN_00476e20(const char* pcFormat, ...);   // reports an error

// Appends the message to Warnings.txt and, unless Morrowind.ini's
// AllowYesToAll says otherwise, shows it in a Yes / Yes to All box.
void ReportWarning(const char* pcFormat, ...);   // 0x00477400

// While set, ReportWarning only writes Warnings.txt (no message box).
extern bool g_bSuppressWarningDialog;           // 0x007c8f71

#endif // GAME_DEBUG_H
