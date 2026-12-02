// Small standalone game routines reconstructed one at a time.
#include <game/small_routines.h>

// Copies 16-byte structures until the source reaches pEnd; returns pDst.
Quad* CopyQuads(Quad* pSource, Quad* pEnd, Quad* pDst) {
    while (pSource != pEnd) {
        *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

// Copies ints; a null destination skips the stores but still advances. The
// __stdcall convention and void-ish pointer return are both confirmed by the
// original epilogue (ret 0xc, advance of pDst in eax).
int* __stdcall CopyIntsGuarded(int* pSource, int* pEnd, int* pDst) {
    while (pSource != pEnd) {
        if (pDst) *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

int* CopyInts(int* pSource, int* pEnd, int* pDst) {
    while (pSource != pEnd) {
        *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

Pair* CopyPairs(Pair* pSource, Pair* pEnd, Pair* pDst) {
    while (pSource != pEnd) {
        *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

Triple* CopyTriples(Triple* pSource, Triple* pEnd, Triple* pDst) {
    while (pSource != pEnd) {
        *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

Pair* __stdcall CopyPairsGuarded(Pair* pSource, Pair* pEnd, Pair* pDst) {
    while (pSource != pEnd) {
        if (pDst) *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

Triple* __stdcall CopyTriplesGuarded(Triple* pSource, Triple* pEnd, Triple* pDst) {
    while (pSource != pEnd) {
        if (pDst) *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

Quad* __stdcall CopyQuadsGuarded(Quad* pSource, Quad* pEnd, Quad* pDst) {
    while (pSource != pEnd) {
        if (pDst) *pDst = *pSource;
        pSource++;
        pDst++;
    }
    return pDst;
}

void ShortsToFloats(float* pOut, Shorts kValues) {
    pOut[0] = (float)kValues.m_s00;
    pOut[1] = (float)kValues.m_s02;
    pOut[2] = (float)kValues.m_s04;
}
