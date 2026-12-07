// TES3::GlobalVariable: a script global.
#include <windows.h>
#include <game/global_variable.h>
#include <game/tes3_file.h>
#include <string.h>

// NAME, the one-letter type as FNAM and the value as FLTV.
bool GlobalVariable::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('MANF', &m_cValueType, 1);
    pFile->WriteChunkData('VTLF', &m_fValue, 4);
    pFile->EndRecord();
    return true;
}

GlobalVariable::GlobalVariable() {
    memset(m_szName, 0, sizeof(m_szName));
    m_fValue = 0.0f;
    m_cValueType = 's';
    m_kObjectType.m_iType = 'BOLG';
}

void GlobalVariable::CopyFrom(GlobalVariable* pFrom) {
    if (pFrom) {
        strcpy(m_szName, pFrom->GetObjectID());
        m_cValueType = pFrom->m_cValueType;
        m_fValue = pFrom->GetFloatValue();
    }
}
