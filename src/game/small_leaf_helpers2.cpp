// More small call-free helpers on classes that are not identified yet; the class and member
// names are working names taken from what the code does.

struct IntHolder {
    int m_iValue;                               // +0x00
    bool NotEqual(const IntHolder* pOther);     // 0x0050f490
};

bool IntHolder::NotEqual(const IntHolder* pOther) {
    return m_iValue != pOther->m_iValue;
}

struct Accumulator298 {
    char m_pad00[0x298];
    int m_iTotal;                               // +0x298
    void Add(int iAmount);                      // 0x0050fb70
};

void Accumulator298::Add(int iAmount) {
    m_iTotal += iAmount;
}

struct SlotArray2F0 {
    char m_pad00[0x2F0];
    int m_aiSlots[1];                           // +0x2F0
    void SetSlot(int iIndex, int iValue);       // 0x0050f7c0
};

void SlotArray2F0::SetSlot(int iIndex, int iValue) {
    m_aiSlots[iIndex] = iValue;
}

struct Level74 {
    char m_pad00[0x74];
    int m_iLevel;                               // +0x74
    void SetLevel(int iLevel);                  // 0x004812f0
};

void Level74::SetLevel(int iLevel) {
    if (iLevel >= 0 && iLevel < 10) m_iLevel = iLevel;
}

struct Counter30 {
    char m_pad00[0x30];
    unsigned short m_usCounter;                 // +0x30
    void Next();                                // 0x00414890
};

void Counter30::Next() {
    m_usCounter++;
    if (m_usCounter == 0) m_usCounter = 1;
}

struct ZeroPair {
    int m_iFirst;                               // +0x00
    int m_iSecond;                              // +0x04
    ZeroPair();                                 // 0x00493490
};

ZeroPair::ZeroPair() {
    m_iFirst = 0;
    m_iSecond = 0;
}

struct ZeroPairB {
    int m_iFirst;                               // +0x00
    int m_iSecond;                              // +0x04
    ZeroPairB();                                // 0x0051d2e0
};

ZeroPairB::ZeroPairB() {
    m_iFirst = 0;
    m_iSecond = 0;
}

struct Flags54 {
    char m_pad00[0x54];
    unsigned int m_uiFlags;                     // +0x54
    void AddFlags(unsigned int uiFlags);        // 0x0046c850
};

void Flags54::AddFlags(unsigned int uiFlags) {
    m_uiFlags |= uiFlags;
}

struct Optional44 {
    char m_pad00[0x44];
    int m_iValue;                               // +0x44
    int* GetIfSet();                            // 0x004088b0
};

int* Optional44::GetIfSet() {
    if (m_iValue) return &m_iValue;
    return 0;
}

struct PairStore {
    int m_iFirst;                               // +0x00
    int m_iSecond;                              // +0x04
};

void __stdcall SetPairStore(PairStore* pOut, int iFirst, int iSecond) {   // 0x00482140
    pOut->m_iFirst = iFirst;
    pOut->m_iSecond = iSecond;
}

struct Entry20Array2 {
    char m_pad00[0x24];
    unsigned int m_uiCount;                     // +0x24
    int* m_piEntries;                           // +0x28
    int* GetEntry(unsigned int uiIndex);        // 0x00492c50
};

int* Entry20Array2::GetEntry(unsigned int uiIndex) {
    if (uiIndex < m_uiCount) return m_piEntries + uiIndex * 5;
    return 0;
}
