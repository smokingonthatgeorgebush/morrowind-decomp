// TES3::CriticalSection: the Win32 critical section as the game wraps it.
#include <windows.h>
#include <game/critical_section.h>

// NOT MATCHING YET (0x00693f00): the original reuses the argument slot and
// tail-jumps to EnterCriticalSection; VC6 emits push/call/ret here.
void CriticalSection::Enter(const char* pcOwner) {
    EnterCriticalSection((LPCRITICAL_SECTION)this);
}

void CriticalSection::Leave() {
    LeaveCriticalSection((LPCRITICAL_SECTION)this);
}
