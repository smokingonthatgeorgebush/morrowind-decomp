// Two small helpers on records of unknown class: a 16-bit field setter and a table lookup.
struct SixteenBitFlags {
    char m_pad00[0x14];
    unsigned short m_usFlags;                   // +0x14
    void SetField(int iValue, int iMask, int iShift);   // 0x00408a10: working name
};

void SixteenBitFlags::SetField(int iValue, int iMask, int iShift) {
    m_usFlags = (m_usFlags & ~(iMask << (iShift & 0xFFFF))) | (iValue << (iShift & 0xFFFF));
}

struct GlyphTable {
    char m_pad00[0x50];
    int m_aiEntries[1];                         // +0x50: 40 per row
    int Lookup(int iRow, int iColumn);          // 0x004068a0: working name
};

int GlyphTable::Lookup(int iRow, int iColumn) {
    int iEntry = m_aiEntries[iRow * 40 + iColumn];
    if ((unsigned short)iEntry == 0xFFFF) return -1;
    return iEntry / 4500 + 0x20;
}

#include <ni/NiPoint3.h>

struct PointPair {
    NiPoint3 m_kMin;                            // +0x00
    NiPoint3 m_kMax;                            // +0x0C
    PointPair();                                // 0x0046a160: working name
};

PointPair::PointPair() {
    m_kMin.x = NiPoint3::ZERO.x; m_kMin.y = NiPoint3::ZERO.y; m_kMin.z = NiPoint3::ZERO.z;
    m_kMax.x = NiPoint3::ZERO.x; m_kMax.y = NiPoint3::ZERO.y; m_kMax.z = NiPoint3::ZERO.z;
}

struct BitSet16 {
    char m_pad00[8];
    unsigned short m_usBits;                    // +0x08
    void SetBit(bool bOn, unsigned char ucBit); // 0x0051d2b0: working name
};

void BitSet16::SetBit(bool bOn, unsigned char ucBit) {
    if (bOn) m_usBits |= (unsigned short)(1 << ucBit);
    else m_usBits &= (unsigned short)~(1 << ucBit);
}

// Scales a vector by a scalar into a destination.
static void SetXYZ(float* pfOut, float fX, float fY, float fZ) {
    pfOut[0] = fX;
    pfOut[1] = fY;
    pfOut[2] = fZ;
}

void ScaleVector3(float* pfOut, float fScale, const float* pfIn) {
    SetXYZ(pfOut, fScale * pfIn[0], fScale * pfIn[1], fScale * pfIn[2]);
}

struct PointerArray {
    char m_pad00[8];
    unsigned int m_uiCount;                     // +0x08
    void** m_ppItems;                           // +0x0C
    void* FirstNonNull();                       // 0x00490dc0: working name
};

void* PointerArray::FirstNonNull() {
    for (unsigned int i = 0; i < m_uiCount; i++) {
        if (m_ppItems[i]) return m_ppItems[i];
    }
    return 0;
}
