// TES3::GlobalVariable: a script global.
#include <float.h>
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

bool GlobalVariable::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'BOLG') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(m_szName, 32);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'MANF':
            pFile->ReadChunkData(&m_cValueType, 0);
            break;
        case 'VTLF':
            pFile->ReadChunkData(&m_fValue, 0);
            if (_isnan(m_fValue)) m_fValue = 0.0f;
            if (!_finite(m_fValue)) m_fValue = 0.0f;
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}
