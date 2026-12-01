// DataHandler load progress and Reference::GetActionReference.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <mw/common.h>

class NonDynamicData {
public:
    char m_pad0000[0xB376];
    bool m_bDescriptionsLoaded;   // +0xB376
};
class DataHandler {
public:
    void IncrementLoadedRecords(int iCount);
    float GetTotalLoadedRecordsFraction();
    NonDynamicData* m_pNonDynamicData;   // +0x0000
    char m_pad0004[0xB4F0 - 4];
    unsigned int m_uiTotalRecords;       // +0xB4F0
    unsigned int m_iLoadedRecords;       // +0xB4F4
    bool m_bLoadingDone;                 // +0xB4F8
};

void DataHandler::IncrementLoadedRecords(int iCount) {
    if (!m_bLoadingDone) m_iLoadedRecords += iCount;
}

float DataHandler::GetTotalLoadedRecordsFraction() {
    if (m_bLoadingDone || !m_uiTotalRecords) return -1.0f;
    float fFraction = (float)m_iLoadedRecords / m_uiTotalRecords;
    if (fFraction < 0.0f) return 0.0f;
    if (fFraction > 1.0f) return 1.0f;
    return fFraction;
}

class Attachment {
public:
    int m_iType;               // +0x00
    Attachment* m_pNext;       // +0x04
    char m_pad08[4];
    void* m_pData;             // +0x0C
};

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void* GetActionReference();
    char m_pad00[8];
    unsigned int m_uiFlags;    // +0x08: bit 11 = disabled
    char m_pad0C[0x44 - 0xC];
    Attachment* m_pAttachments;   // +0x44
};

void* Reference::GetActionReference() {
    Attachment* p = GetAttachment(9);
    if (!p) return 0;
    return p->m_pData;
}

