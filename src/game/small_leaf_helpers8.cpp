// Eighth batch of small helpers on classes that are not identified yet; class and member names
// are working names.

unsigned char RemapIndex(unsigned char ucIndex) {   // 0x004927d0
    if (ucIndex == 0xFF) return ucIndex;
    if (ucIndex > 0x17) ucIndex += 3;
    if (ucIndex > 0x24) ucIndex += 2;
    if (ucIndex > 0x85) ucIndex += 3;
    return ucIndex;
}

struct HistoryValue {
    int m_iCurrent;                             // +0x00
    int m_iPrevious;                            // +0x04
    void Set(int iValue, bool bKeepPrevious);   // 0x0065eeb0
};

void HistoryValue::Set(int iValue, bool bKeepPrevious) {
    if (bKeepPrevious) {
        m_iPrevious = m_iCurrent;
        m_iCurrent = iValue;
    } else {
        m_iCurrent = iValue;
    }
}

struct FlagTarget19 {
    char m_pad00[0x19];
    bool m_bFlag19;                             // +0x19
};

struct FlagTargetOwner {
    char m_pad00[4];
    FlagTarget19* m_pTarget;                    // +0x04
    char m_pad08[0x26C];
    bool m_bFlag274;                            // +0x274
};

struct FlagHandle {
    FlagTargetOwner* m_pOwner;                  // +0x00
    void MarkDirty();                           // 0x0051e150
};

void FlagHandle::MarkDirty() {
    if (m_pOwner && m_pOwner->m_pTarget) {
        m_pOwner->m_bFlag274 = true;
        m_pOwner->m_pTarget->m_bFlag19 = false;
    }
}

struct SelectedTable {
    char m_pad00[0x23C];
    int m_iSelector;                            // +0x23C
    char m_pad240[0x50];
    int m_aiTable[11];                          // +0x290
    int m_iAlternate;                           // +0x2BC
    int GetCurrent();                           // 0x006534a0
};

int SelectedTable::GetCurrent() {
    int iIndex = 0;
    if (m_iSelector >= 0 && m_iSelector <= 1) iIndex = m_iAlternate;
    return m_aiTable[iIndex];
}

struct IndexedLookupB2 {
    char m_pad00[0xA72C];
    struct Entry { char m_pad00[0x10]; int m_iValue; }* m_apTable[1];   // +0xA72C
    int LookupValue(int iRow, int iColumn);     // 0x004c26d0
};

int IndexedLookupB2::LookupValue(int iRow, int iColumn) {
    if (iRow != -1) {
        Entry* pEntry = m_apTable[iRow * 2 + iColumn];
        if (pEntry) return pEntry->m_iValue;
    }
    return 0;
}
