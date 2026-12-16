// Third batch of small call-free helpers on classes that are not identified yet; the class
// and member names are working names taken from what the code does.

struct TripleStore5D8 {
    char m_pad00[0x5D8];
    int m_iA;                                   // +0x5D8
    int m_iB;                                   // +0x5DC
    int m_iC;                                   // +0x5E0
    void Set(int iA, int iB, int iC);           // 0x00611200
};

void TripleStore5D8::Set(int iA, int iB, int iC) {
    m_iA = iA;
    m_iB = iB;
    m_iC = iC;
}

struct RectFloats {
    char m_pad00[0x24];
    float m_fLeft;                              // +0x24
    char m_pad28[4];
    float m_fTop;                               // +0x2C
    float m_fRight;                             // +0x30
    char m_pad34[4];
    float m_fBottom;                            // +0x38
    void SetFromInts(int iLeft, int iTop, int iRight, int iBottom);   // 0x00408740
};

void RectFloats::SetFromInts(int iLeft, int iTop, int iRight, int iBottom) {
    m_fLeft = (float)iLeft;
    m_fTop = (float)iTop;
    m_fRight = (float)iRight;
    m_fBottom = (float)iBottom;
}

struct IndexedLookupA {
    char m_pad00[0xA71C];
    int m_aiTable[1];                           // +0xA71C
    int Lookup(int iRow, int iColumn);          // 0x004c2760
};

int IndexedLookupA::Lookup(int iRow, int iColumn) {
    if (iRow == -1) return 0;
    return m_aiTable[iRow * 2 + iColumn];
}

struct IndexedLookupB {
    char m_pad00[0xA72C];
    int m_aiTable[1];                           // +0xA72C
    int Lookup(int iRow, int iColumn);          // 0x004c2790
};

int IndexedLookupB::Lookup(int iRow, int iColumn) {
    if (iRow == -1) return 0;
    return m_aiTable[iRow * 2 + iColumn];
}

struct ThreeShorts {
    short m_sA;                                 // +0x00
    short m_sB;                                 // +0x02
    short m_sC;                                 // +0x04
    ThreeShorts(const ThreeShorts& rOther);     // 0x00553b60
};

ThreeShorts::ThreeShorts(const ThreeShorts& rOther) {
    m_sA = rOther.m_sA;
    m_sB = rOther.m_sB;
    m_sC = rOther.m_sC;
}

struct Entry20Array3 {
    char m_pad00[0x24];
    unsigned int m_uiCount;                     // +0x24
    char* m_pEntries;                           // +0x28
    void SetEntryInt(unsigned int uiIndex, int iValue);      // 0x00492b00
    void SetEntryFloat(unsigned int uiIndex, float fValue);  // 0x00492b50
};

void Entry20Array3::SetEntryInt(unsigned int uiIndex, int iValue) {
    if (uiIndex < m_uiCount && m_pEntries) {
        *(int*)(m_pEntries + uiIndex * 20 + 0x10) = iValue;
    }
}

void Entry20Array3::SetEntryFloat(unsigned int uiIndex, float fValue) {
    if (uiIndex < m_uiCount && m_pEntries) {
        *(float*)(m_pEntries + uiIndex * 20 + 0x0C) = fValue;
    }
}

struct OwnerHandle2 {
    struct Owner104 {
        char m_pad00[0x8C];
        int m_iField8C;                         // +0x8C
        char m_pad90[0x74];
        int m_iField104;                        // +0x104
    };
    Owner104* m_pOwner;                         // +0x00
    bool m_bValid;                              // +0x04
    void SetField104(int iValue);               // 0x0051db50
    void SetField8C(int iValue);                // 0x0051db70
};

void OwnerHandle2::SetField104(int iValue) {
    if (m_bValid == true && m_pOwner) m_pOwner->m_iField104 = iValue;
}

void OwnerHandle2::SetField8C(int iValue) {
    if (m_bValid == true && m_pOwner) m_pOwner->m_iField8C = iValue;
}

struct CopyPair42 {
    int m_iValue;                               // +0x00
    unsigned char m_ucByte;                     // +0x04
    CopyPair42(const int* piValue, const unsigned char* pucByte);   // 0x0042b230
};

CopyPair42::CopyPair42(const int* piValue, const unsigned char* pucByte) {
    m_iValue = *piValue;
    m_ucByte = *pucByte;
}
