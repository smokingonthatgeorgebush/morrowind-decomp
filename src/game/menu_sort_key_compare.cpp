// A sort order over eight 16-bit words used by a menu list. Names are working
// names.

struct UI_SortWords {
    unsigned short m_ausWord[8];
};

bool __cdecl UI_SortWordsLess(const UI_SortWords& kA, const UI_SortWords& kB) {   // 0x005ddd40
    if (kA.m_ausWord[0] < kB.m_ausWord[0]) return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] < kB.m_ausWord[1]) return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] == kB.m_ausWord[1] && kA.m_ausWord[3] < kB.m_ausWord[3])
        return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] == kB.m_ausWord[1] && kA.m_ausWord[3] == kB.m_ausWord[3] &&
        kA.m_ausWord[4] < kB.m_ausWord[4])
        return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] == kB.m_ausWord[1] && kA.m_ausWord[3] == kB.m_ausWord[3] &&
        kA.m_ausWord[4] == kB.m_ausWord[4] && kA.m_ausWord[5] < kB.m_ausWord[5])
        return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] == kB.m_ausWord[1] && kA.m_ausWord[3] == kB.m_ausWord[3] &&
        kA.m_ausWord[4] == kB.m_ausWord[4] && kA.m_ausWord[5] == kB.m_ausWord[5] && kA.m_ausWord[6] < kB.m_ausWord[6])
        return true;
    if (kA.m_ausWord[0] == kB.m_ausWord[0] && kA.m_ausWord[1] == kB.m_ausWord[1] && kA.m_ausWord[3] == kB.m_ausWord[3] &&
        kA.m_ausWord[4] == kB.m_ausWord[4] && kA.m_ausWord[5] == kB.m_ausWord[5] &&
        kA.m_ausWord[6] == kB.m_ausWord[6] && kA.m_ausWord[7] < kB.m_ausWord[7])
        return true;
    return false;
}
