// A table of 20-byte entries: a count at +0x24 and the entries at +0x28.
// Working names; the owning class is not identified yet. Each setter checks
// the index against the count and that the table exists.
#ifndef GAME_ENTRY20_TABLE_H
#define GAME_ENTRY20_TABLE_H

struct Entry20 {
    int m_iFirst;                               // +0x00
    char m_pad04[0x0C - 0x04];
    float m_fValue;                             // +0x0C
    int m_iValue;                               // +0x10
};

struct Entry20Table {
    char m_pad00[0x24];
    unsigned int m_uiCount;                     // +0x24
    Entry20* m_pEntries;                        // +0x28
    void SetEntryFirst(unsigned int uiIndex, int iValue);    // 0x00492ae0
    void SetEntryInt(unsigned int uiIndex, int iValue);      // 0x00492b00
    void SetEntryFloat(unsigned int uiIndex, float fValue);  // 0x00492b50
    int* GetEntry(unsigned int uiIndex);                     // 0x00492c50
};

#endif // GAME_ENTRY20_TABLE_H
