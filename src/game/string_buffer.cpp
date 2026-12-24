// The shared string buffer: the loading thread gets a buffer of its own.
#include <game/data_handler.h>
#include <game/string_buffer.h>

char* ThreadSafeStringBuffer::Get() {
    DataHandler* pDataHandler = g_pDataHandler;
    if (!pDataHandler) return m_acMain;
    DWORD dwID = pDataHandler->m_iBackgroundThreadID;
    return GetCurrentThreadId() != dwID ? m_acMain : m_acLoading;
}

char* ThreadSafeStringBuffer::GetSecondary() {
    DataHandler* pDataHandler = g_pDataHandler;
    if (!pDataHandler) return m_acMain + 0x200;
    DWORD dwID = pDataHandler->m_iBackgroundThreadID;
    return GetCurrentThreadId() != dwID ? m_acMain + 0x200 : m_acLoading + 0x200;
}

char* ThreadSafeStringBuffer::GetTertiary() {
    DataHandler* pDataHandler = g_pDataHandler;
    if (!pDataHandler) return m_acMain + 0x400;
    DWORD dwID = pDataHandler->m_iBackgroundThreadID;
    return GetCurrentThreadId() != dwID ? m_acMain + 0x400 : m_acLoading + 0x400;
}
