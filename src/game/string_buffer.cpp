// The shared string buffer: the loading thread gets a buffer of its own.
#include <game/data_handler.h>
#include <game/string_buffer.h>

// NOT MATCHING YET (0x004d51b0): only the registers differ (the original
// keeps this in esi and the thread id in edi).
char* ThreadSafeStringBuffer::Get() {
    DataHandler* pDataHandler = g_pDataHandler;
    if (!pDataHandler) return m_acMain;
    DWORD dwID = pDataHandler->m_iBackgroundThreadID;
    if (GetCurrentThreadId() != dwID) return m_acMain;
    return m_acLoading;
}
