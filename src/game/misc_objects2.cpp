// DataHandler load progress.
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
