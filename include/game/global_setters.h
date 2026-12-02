// Orphan setters and flag helpers whose classes have not been identified
// yet; each is a one-liner folded out of a larger class somewhere.
#ifndef GAME_GLOBAL_SETTERS_H
#define GAME_GLOBAL_SETTERS_H

extern unsigned char g_uc7D00C4;   // 0x007d00c4
extern int g_i7D00CC;              // 0x007d00cc
extern int g_i7D5000;              // 0x007d5000
extern bool g_b7D207D;             // 0x007d207d

void SetGlobalByte7D00C4(unsigned char ucValue);   // 0x00542270
void SetGlobalInt7D00CC(int iValue);               // 0x00542280
void SetGlobalInt7D5000(int iValue);               // 0x005ff260
bool ResetBool7D207D();                            // 0x005ee790


#endif // GAME_GLOBAL_SETTERS_H
