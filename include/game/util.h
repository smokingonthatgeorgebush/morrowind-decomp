// TES3's general helpers (MWSE TES3Util): heap string slots and the random
// number generator.
#ifndef GAME_UTIL_H
#define GAME_UTIL_H

// Seeds rand() with uiSeed, or with the time on first use, and returns rand().
int TES3_Rand(unsigned int uiSeed);                            // 0x0047b3b0
// Returns iValue clamped to [iMin, iMax].
int ClampInt(int iValue, int iMin, int iMax);                  // 0x0047b3f0: working name
// Replaces the heap string in *ppcSlot with a copy of pcValue (none if empty).
void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);  // 0x0047b410

// Round with the FPU's current mode instead of the C runtime's truncation.
inline int FloatToInt(float f) {
    int i;
    __asm fld f
    __asm fistp i
    return i;
}

extern bool g_bRandNotSeeded;   // 0x00789cac
extern char g_szEmptyString[];  // 0x007c6180: zeroed data, used as ""

#endif // GAME_UTIL_H
