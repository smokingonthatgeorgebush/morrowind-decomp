// Small standalone game routines reconstructed one at a time.
#ifndef GAME_SMALL_ROUTINES_H
#define GAME_SMALL_ROUTINES_H

struct Quad {
    int m_i00;
    int m_i04;
    int m_i08;
    int m_i0C;
};
struct Pair {
    int m_i00;
    int m_i04;
};
struct Triple {
    int m_i00;
    int m_i04;
    int m_i08;
};
struct Shorts {
    short m_s00;
    short m_s02;
    short m_s04;
};

Quad* CopyQuads(Quad* pSource, Quad* pEnd, Quad* pDst);   // 0x0065b030
int* __stdcall CopyIntsGuarded(int* pSource, int* pEnd, int* pDst); // 0x00421ed0
int* CopyInts(int* pSource, int* pEnd, int* pDst);                      // 0x0051a670
Pair* CopyPairs(Pair* pSource, Pair* pEnd, Pair* pDst);                 // 0x0065b070
Triple* CopyTriples(Triple* pSource, Triple* pEnd, Triple* pDst);       // 0x0058c4a0
Pair* __stdcall CopyPairsGuarded(Pair* pSource, Pair* pEnd, Pair* pDst);   // 0x0058c0e0
Triple* __stdcall CopyTriplesGuarded(Triple* pSource, Triple* pEnd, Triple* pDst); // 0x00653d90
Quad* __stdcall CopyQuadsGuarded(Quad* pSource, Quad* pEnd, Quad* pDst);   // 0x0065afa0
void ShortsToFloats(float* pOut, Shorts kValues);                       // 0x004ce720

#endif // GAME_SMALL_ROUTINES_H
