// TES3::CriticalSection: a Win32 CRITICAL_SECTION plus three ints. Enter
// takes the name of the code that holds it.
#ifndef GAME_CRITICAL_SECTION_H
#define GAME_CRITICAL_SECTION_H

#include <mw/common.h>

class CriticalSection {
public:
    CriticalSection();                 // 0x00693ed0
    ~CriticalSection();                // 0x00693ef0
    void Enter(const char* pcOwner);   // 0x00693f00
    void Leave();                      // 0x00693f10

    char m_acCriticalSection[0x18];    // +0x00: RTL_CRITICAL_SECTION
    int m_aiUnknown[3];                // +0x18
};
MW_ASSERT_SIZE(CriticalSection, 0x24);

#endif // GAME_CRITICAL_SECTION_H
