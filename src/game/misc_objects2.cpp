// DataHandler, Reference, Birthsign, Skill, Race and Class accessors.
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
extern DataHandler* g_pDataHandler;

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

class BaseObject {
public:
    int FUN_004eee40();   // the object came from a file that can be reread
};

class Birthsign : public BaseObject {
public:
    const char* GetDescription();
    void FreeDescription();
    void FUN_004749b0();   // load the description
    char m_pad00[0x38];
    char* m_pcDescription;   // +0x38
    char m_pad3C[0x54 - 0x3C];
    void* m_pSourceFile;     // +0x54
};

void Birthsign::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Birthsign::GetDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004749b0();
    return m_pcDescription;
}

class Skill : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void FUN_004a8a80();
    char m_pad00[0x2C];
    char* m_pcDescription;   // +0x2C
    void* m_pSourceFile;     // +0x30
};

void Skill::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Skill::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a8a80();
    return m_pcDescription;
}

class Race : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void FUN_004a7ac0();
    char m_pad00[0xE0];
    char* m_pcDescription;   // +0xE0
    void* m_pSourceFile;     // +0xE4
};

void Race::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Race::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a7ac0();
    return m_pcDescription;
}

class Class : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void SetDescription(const char* pcDescription);
    void FUN_004a8280();
    char m_pad00[0x8C];
    char* m_pcDescription;   // +0x8C
    void* m_pSourceFile;     // +0x90
};

void Class::SetDescription(const char* pcDescription) {
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_pSourceFile = 0;
    if (pcDescription && strlen(pcDescription)) {
        m_pcDescription = (char*)malloc(strlen(pcDescription) + 1);
        strcpy(m_pcDescription, pcDescription);
    }
}

void Class::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Class::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a8280();
    return m_pcDescription;
}
