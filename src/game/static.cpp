// TES3::Static: construction and destruction.
#include <windows.h>
#include <game/static.h>
#include <game/tes3_file.h>
#include <game/util.h>

Static::Static() {
    m_pcModel = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    m_kObjectType.m_iType = 0x54415453;   // STAT
}

Static::~Static() {
    TES3_SetStringSlot(&m_pcModel, 0);
}

// The id is read through PhysicalObject's version directly, the model
// through the virtual.
bool Static::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->EndRecord();
    return true;
}
