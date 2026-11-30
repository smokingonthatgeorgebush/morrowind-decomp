// Debug output. The release build's debug functions have empty bodies, and
// the linker folded every empty function into one "ret" at 0x006e9a00; calls
// to it still evaluate their arguments, so they remain in the code.
#ifndef GAME_DEBUG_H
#define GAME_DEBUG_H

void DebugTrace(...);   // 0x006e9a00

void FUN_00476e20(const char* pcFormat, ...);   // reports an error

#endif // GAME_DEBUG_H
