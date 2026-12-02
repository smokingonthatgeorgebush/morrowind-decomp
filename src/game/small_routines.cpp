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

// ResetAll: sets nine limit fields to INT_MAX.
class ResetLimits {
public:
    void ResetAll();
    char m_pad00[0xa0];
    int m_iA0;
    int m_iA4;
    char m_padA8[0xb8 - 0xa8];
    int m_iB8;
    int m_iBC;
    char m_padC0[0xb4c0 - 0xc0];
    int m_iB4C0;
    int m_iB4C4;
    int m_iB4C8;
    int m_iB4CC;
};
void ResetLimits::ResetAll() {
    m_iA0 = 0x7fffffff;
    m_iA4 = 0x7fffffff;
    m_iB4C0 = 0x7fffffff;
    m_iB4C4 = 0x7fffffff;
    m_iB4C8 = 0x7fffffff;
    m_iB4CC = 0x7fffffff;
    m_iB8 = 0x7fffffff;
    m_iBC = 0x7fffffff;
}

