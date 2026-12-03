// Copies of 12-byte vector globals. A three-int POD assignment reproduces
// the original's load-all-then-store integer copy (a float operator= would
// use the x87 stack instead).
struct V3 { int a, b, c; };

extern "C" V3 DAT_007de6cc;
extern "C" V3 DAT_007cea48;
extern "C" void __cdecl F_004f7190() { DAT_007cea48 = DAT_007de6cc; }
extern "C" V3 DAT_007ceb08;
extern "C" void __cdecl F_004f71c0() { DAT_007ceb08 = DAT_007de6cc; }

extern "C" V3 DAT_007de804;
extern "C" V3 DAT_007d2a08;
extern "C" void __cdecl F_005aca30() { DAT_007d2a08 = DAT_007de804; }

extern "C" V3 DAT_007d4610;
extern "C" void __cdecl F_005ec220() { DAT_007d4610 = DAT_007de6cc; }
