// Orphan setters and flag helpers (see the header).
#include <game/global_setters.h>

void SetGlobalByte7D00C4(unsigned char ucValue) { g_uc7D00C4 = ucValue; }
void SetGlobalInt7D00CC(int iValue) { g_i7D00CC = iValue; }
void SetGlobalInt7D5000(int iValue) { g_i7D5000 = iValue; }
bool ResetBool7D207D() { g_b7D207D = false; return true; }
