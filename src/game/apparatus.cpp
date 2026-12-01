// TES3::Apparatus: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/apparatus.h>
#include <game/script.h>
#include <game/tes3_file.h>

Apparatus::Apparatus() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    memset(&m_iType, 0, 16);   // type, quality, weight, value
    m_pcScript = 0;
    m_kObjectType.m_iType = 0x41505041;   // APPA
    SetSharedStrings(true);
}

Apparatus::~Apparatus() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

// The icon is left out while it is the "Inventory Image" placeholder.
bool Apparatus::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', m_szModel, lstrlenA(m_szModel) + 1);
    pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    pFile->WriteChunkData('TDAA', &m_iType, 0x10);
    if (m_szIcon[0] && _stricmp("Inventory Image", m_szIcon)) pFile->WriteChunkData('XETI', m_szIcon, lstrlenA(m_szIcon) + 1);
    pFile->EndRecord();
    return true;
}
