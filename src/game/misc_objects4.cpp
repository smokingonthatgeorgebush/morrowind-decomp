// References, the thread-safe string buffer and dialogue lookup.
#include <windows.h>
#include <stdlib.h>
#include <mw/common.h>

class Attachment {
public:
    int m_iType;           // +0x00
    Attachment* m_pNext;   // +0x04
    void* m_pData;         // +0x08
};
struct LightAttachmentData {
    void* m_pLight;   // +0x00
};
void FUN_004d3360(void* pLight);   // detach a dynamic light from the nodes it affects

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void DetachDynamicLightFromAffectedNodes();
    char m_pad00[0x44];
    Attachment* m_pAttachments;   // +0x44
};

void Reference::DetachDynamicLightFromAffectedNodes() {
    Attachment* p = GetAttachment(2);
    if (p) {
        void* pLight = ((LightAttachmentData*)p->m_pData)->m_pLight;
        if (pLight) FUN_004d3360(pLight);
    }
}

class Unknown51e150 {
public:
    void FUN_0051e150();
    void FUN_0051c1e0(void* pUnknown1, void* pUnknown2, float fUnknown1, float fUnknown2, int iUnknown);   // splash
};
class DataHandler {
public:
    char m_pad0000[0xB4EC];
    Unknown51e150* m_pB4EC;          // +0xB4EC
    char m_padB4F0[0xB4FC - 0xB4F0];
    DWORD m_dwLoadingThreadId;       // +0xB4FC
};
extern DataHandler* g_pDataHandler;

class ThreadSafeStringBuffer {
public:
    char* Get();
    char m_acMain[0x1400];
    char m_acLoading[0x1400];
};

// NOT MATCHING YET (0x004d51b0): only the registers differ (the original
// keeps this in esi and the thread id in edi).
char* ThreadSafeStringBuffer::Get() {
    DataHandler* pDH = g_pDataHandler;
    if (!pDH) return m_acMain;
    DWORD dwId = pDH->m_dwLoadingThreadId;
    if (GetCurrentThreadId() != dwId) return m_acMain;
    return m_acLoading;
}

struct DialogueEntry {
    void* m_pDialogue;
    int m_iUnknown;
};
extern int DAT_0079331c[];             // entries per dialogue type
extern DialogueEntry* DAT_00793328[];  // entries of each type

void* GetDialogue(int iType, int iIndex) {
    if (iType >= 1 && iType <= 3 && iIndex >= 0 && iIndex < DAT_0079331c[iType]) return DAT_00793328[iType][iIndex].m_pDialogue;
    return 0;
}
