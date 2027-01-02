// TES3::CriticalSection: the Win32 critical section as the game wraps it.
// Built with the Processor Pack: Enter puts the section in its argument's
// place and jumps to the import, where plain VC6 pushes it and calls.
#include <windows.h>
#include <game/critical_section.h>

void CriticalSection::Enter(const char* pcOwner) {   // 0x00693f00
    EnterCriticalSection((LPCRITICAL_SECTION)this);
}

void CriticalSection::Leave() {   // 0x00693f10
    LeaveCriticalSection((LPCRITICAL_SECTION)this);
}
