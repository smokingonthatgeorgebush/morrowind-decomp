// Small setters, zeroing constructors and vector getters (generated
// placeholders; replace with real classes once known).
struct V3 { int a, b, c; };

class S00496fc0 { public: void* m_p; unsigned char m_tag; S00496fc0* Set(void* p); };
S00496fc0* S00496fc0::Set(void* p) { m_p = p; m_tag = 1; return this; }
class S00496fd0 { public: void* m_p; unsigned char m_tag; S00496fd0* Set(void* p); };
S00496fd0* S00496fd0::Set(void* p) { m_p = p; m_tag = 2; return this; }
class S00496fe0 { public: void* m_p; unsigned char m_tag; S00496fe0* Set(void* p); };
S00496fe0* S00496fe0::Set(void* p) { m_p = p; m_tag = 3; return this; }

class C004d3fa0 { public: int m0; int m4; int m8; C004d3fa0(); };
C004d3fa0::C004d3fa0() { m4 = 0; m8 = 0; m0 = 0; }
class C004d3fb0 { public: int m0; int m4; int m8; C004d3fb0(); };
C004d3fb0::C004d3fb0() { m0 = 0; m4 = 0; m8 = 0; }
class C0066daea { public: int m0; int m4; int m8; C0066daea(); };
C0066daea::C0066daea() { m0 = 0; m4 = 0; m8 = 0; }

class G00453260 { public: char pad[0x90]; int a, b, c; void Get(V3* out) const; };
void G00453260::Get(V3* out) const { out->a = a; out->b = b; out->c = c; }
