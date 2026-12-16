// Small call-free helpers on classes that are not identified yet; the class and member
// names are working names taken from what the code does.

struct FlagWord14 {
    char m_pad00[0x14];
    unsigned short m_usFlags;                   // +0x14
    void SetMode(int iMode);                    // 0x004d3760
};

void FlagWord14::SetMode(int iMode) {
    m_usFlags = (unsigned short)((m_usFlags & 0xFFF9) | (iMode << 1));
}

struct Entry20Array {
    char m_pad00[0x24];
    unsigned int m_uiCount;                     // +0x24
    char* m_pEntries;                           // +0x28
    void SetEntryFirst(unsigned int uiIndex, int iValue);   // 0x00492ae0
};

void Entry20Array::SetEntryFirst(unsigned int uiIndex, int iValue) {
    if (uiIndex < m_uiCount && m_pEntries) {
        *(int*)(m_pEntries + uiIndex * 20) = iValue;
    }
}

struct Owner100 {
    char m_pad00[0xFC];
    int m_iFieldFC;                             // +0xFC
    int m_iField100;                            // +0x100
};

struct OwnerHandle {
    Owner100* m_pOwner;                         // +0x00
    bool m_bValid;                              // +0x04
    void SetFieldFC(int iValue);                // 0x0051db10
    void SetField100(int iValue);               // 0x0051db30
};

void OwnerHandle::SetFieldFC(int iValue) {
    if (m_bValid == true && m_pOwner) m_pOwner->m_iFieldFC = iValue;
}

void OwnerHandle::SetField100(int iValue) {
    if (m_bValid == true && m_pOwner) m_pOwner->m_iField100 = iValue;
}

struct Vec3Holder {
    char m_pad00[0x30];
    float m_afValue[3];                         // +0x30
    void SetValue(const float* pfIn);           // 0x0050e000
};

void Vec3Holder::SetValue(const float* pfIn) {
    m_afValue[0] = pfIn[0];
    m_afValue[1] = pfIn[1];
    m_afValue[2] = pfIn[2];
}

struct TripleInit {
    int m_iA;                                   // +0x00
    int m_iB;                                   // +0x04
    int m_iC;                                   // +0x08
    TripleInit();                               // 0x0042e260
    void ToFloats(float* pfOut);                // 0x004f3120
};

TripleInit::TripleInit() {
    m_iA = 5;
    m_iB = 2;
    m_iC = 3;
}

static void SetXYZ(float* pfOut, float fX, float fY, float fZ) {
    pfOut[0] = fX;
    pfOut[1] = fY;
    pfOut[2] = fZ;
}

void TripleInit::ToFloats(float* pfOut) {
    SetXYZ(pfOut, (float)m_iA, (float)m_iB, (float)m_iC);
}

struct TypedByte {
    char m_pad00[0xDD];
    unsigned char m_ucType;                     // +0xDD
    bool IsType12Or13();                        // 0x0050f6e0
};

bool TypedByte::IsType12Or13() {
    return m_ucType == 0x13 || m_ucType == 0x12;
}

struct PairField {
    char m_pad00[0x1F8];
    int m_iFirst;                               // +0x1F8
    int m_iSecond;                              // +0x1FC
    void SetPair(int iFirst, int iSecond);      // 0x00652160
};

void PairField::SetPair(int iFirst, int iSecond) {
    m_iFirst = iFirst;
    m_iSecond = iSecond;
}

struct PtrTable94 {
    char m_pad00[0x94];
    void** m_ppItems;                           // +0x94
    char m_pad98[4];
    unsigned int m_uiCount;                     // +0x9C
    void* GetItem(unsigned int uiIndex);        // 0x0041ca30
};

void* PtrTable94::GetItem(unsigned int uiIndex) {
    if (m_uiCount <= uiIndex) return 0;
    return m_ppItems[uiIndex];
}
