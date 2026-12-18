// A string buffer for the main thread and one for the loading thread (MWSE:
// TES3_getThreadSafeStringBuffer).
#ifndef GAME_STRING_BUFFER_H
#define GAME_STRING_BUFFER_H

#include <windows.h>
#include <mw/common.h>

class ThreadSafeStringBuffer {
public:
    char* Get();                       // 0x004d51b0
    char* GetForThread();                           // 0x004d5220
    char* GetSecondary();              // 0x004d51e0: the second pair of buffers

    char m_acMain[0x1400];             // +0x0000
    char m_acLoading[0x1400];          // +0x1400
};

extern ThreadSafeStringBuffer g_kThreadSafeStringBuffer;   // 0x007cb478

#endif // GAME_STRING_BUFFER_H
