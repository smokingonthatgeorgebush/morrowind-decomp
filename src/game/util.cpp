// TES3's general helpers: the random number generator and heap string slots.
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <game/util.h>

int TES3_Rand(unsigned int uiSeed) {
    if (uiSeed) {
        srand(uiSeed);
        g_bRandNotSeeded = false;
    } else if (g_bRandNotSeeded) {
        srand(time(0));
        g_bRandNotSeeded = false;
    }
    return rand();
}

// Returns iValue clamped to [iMin, iMax].
int ClampInt(int iValue, int iMin, int iMax) {
    if (iValue < iMin) return iMin;
    if (iValue > iMax) return iMax;
    return iValue;
}

void TES3_SetStringSlot(char** ppcSlot, const char* pcValue) {
    if (*ppcSlot == pcValue) return;
    if (*ppcSlot) delete *ppcSlot;
    if (pcValue && *pcValue) {
        *ppcSlot = new char[strlen(pcValue) + 1];
        strcpy(*ppcSlot, pcValue);
    } else {
        *ppcSlot = 0;
    }
}
