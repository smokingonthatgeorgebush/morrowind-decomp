// TES3::BodyPart: construction.
#include <windows.h>
#include <game/tes3_file.h>
#include <string.h>
#include <game/body_part.h>
#include <game/util.h>
#include <ni/NiNode.h>

BodyPart::BodyPart() {
    m_pcFileName = 0;
    m_pcRaceName = 0;
    TES3_SetStringSlot(&m_pcFileName, 0);
    TES3_SetStringSlot(&m_pcRaceName, 0);
    memset(&m_cPart, 0, 4);   // part, vampiric, flags, part type
    m_spMirroredNode = 0;
    m_kObjectType.m_iType = 0x59444F42;   // BODY
}

// BYDT is the part, vampire flag, flags and part type.
bool BodyPart::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->WriteChunkData('MANF', GetRaceID(), lstrlenA(GetRaceID()) + 1);
    pFile->WriteChunkData('TDYB', &m_cPart, 4);
    pFile->EndRecord();
    return true;
}

void BodyPart::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'YDOB') {
        TES3_SetStringSlot(&m_pcRaceName, pFrom->GetRaceID());
        SetModelPath(pFrom->GetModelPath());
        *(int*)&m_cPart = *(int*)&((BodyPart*)pFrom)->m_cPart;
    }
}
