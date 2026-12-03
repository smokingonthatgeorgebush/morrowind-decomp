// Dynamic initialisers that only zero a global and register its destructor.
#include <stdlib.h>

extern "C" int DAT_007c9520, DAT_007c9524, DAT_007c9528, DAT_007c952c;
extern "C" void FUN_0047f040();
extern "C" void __cdecl I_0047f010() {
    DAT_007c9520 = 0;
    DAT_007c9524 = 0;
    DAT_007c9528 = 0;
    DAT_007c952c = 0;
    atexit(FUN_0047f040);
}

extern "C" void FUN_004d51a0();
extern "C" void __cdecl I_004d5190() { atexit(FUN_004d51a0); }
