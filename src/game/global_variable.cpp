// TES3::GlobalVariable: a script global.
#include <windows.h>
#include <game/global_variable.h>
#include <game/tes3_file.h>

// NAME, the one-letter type as FNAM and the value as FLTV.
bool GlobalVariable::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('MANF', &m_cValueType, 1);
    pFile->WriteChunkData('VTLF', &m_fValue, 4);
    pFile->EndRecord();
    return true;
}
