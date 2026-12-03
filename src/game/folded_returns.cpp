// Wrappers with a small return fixup: return true after a call, return a
// field of the call's result, or return one component of a filled struct.
// Generated placeholders; replace with real classes once known.
extern "C" void* DAT_007c67dc;
extern "C" char DAT_007d207d;
extern "C" void* DAT_007c67e0;

extern "C" void __cdecl FUN_005c7ed0();
extern "C" bool __cdecl R_005bae30() { FUN_005c7ed0(); return true; }

extern "C" void __cdecl FUN_0063d460(int);
extern "C" bool __cdecl R_0063cc50() { FUN_0063d460(0x0); return true; }
extern "C" bool __cdecl R_0063cc60(int a0, int a1, int a2, int a3, int a4) {
    FUN_0063d460(a4);
    return true;
}

class W { public: char pad[0x50]; void* m_p; };
class C00408620 { public: void Forward(int, int); };
extern "C" bool __cdecl R_005eddb0() {
    ((C00408620*)((W*)DAT_007c67dc)->m_p)->Forward(0xffffffff, 0x0);
    return true;
}

class W2 { public: char pad[0x2e4]; void* m_p; };
class W3 { public: char pad[0x10]; void* m_p; };
class C0058e9e0 { public: void Forward(int); };
extern "C" bool __cdecl R_00647570() {
    DAT_007d207d = 0;
    ((C0058e9e0*)((W3*)((W2*)DAT_007c67dc)->m_p)->m_p)->Forward(0x1);
    return true;
}

struct RV { float x, y, z; };
extern "C" void FUN_0057f610(RV*, int);
extern "C" float __cdecl R_0057f4f0(int a0) { RV r = {0.0f, 0.0f, 0.0f}; FUN_0057f610(&r, a0); return r.x; }
extern "C" float __cdecl R_0057f530(int a0) { RV r = {0.0f, 0.0f, 0.0f}; FUN_0057f610(&r, a0); return r.y; }
extern "C" float __cdecl R_0057f570(int a0) { RV r = {0.0f, 0.0f, 0.0f}; FUN_0057f610(&r, a0); return r.z; }

class C00488810 { public: void* Forward(int); };
struct RF { char pad[0x10]; float m; };
struct RI { char pad[0x10]; int m; };
extern "C" float __stdcall R_0040f950(int a0) {
    return ((RF*)((C00488810*)DAT_007c67e0)->Forward(a0))->m;
}
extern "C" int __stdcall R_0040f930(int a0) {
    return ((RI*)((C00488810*)DAT_007c67e0)->Forward(a0))->m;
}
