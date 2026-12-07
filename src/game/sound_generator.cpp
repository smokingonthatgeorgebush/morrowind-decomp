// TES3::SoundGenerator: saving.
#include <string.h>
#include <windows.h>
#include <game/debug.h>
#include <game/sound.h>
#include <game/sound_generator.h>
#include <game/tes3_file.h>

// A generator without a sound is only written to record its deletion.
bool SoundGenerator::SaveRecordSpecific(TES3File* pFile) {
    if (!m_pSound && !GetDeleted()) {
        ReportWarning("SoundGen '%s' has no TES3Sound!", m_szID);
        return false;
    }
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('ATAD', &m_iType, 4);
    if (m_pCreature) pFile->WriteChunkData('MANC', m_pCreature->GetObjectID(), strlen(m_pCreature->GetObjectID()) + 1);
    if (m_pSound) pFile->WriteChunkData('MANS', m_pSound->m_szID, strlen(m_pSound->m_szID) + 1);
    if (GetDeleted()) {
        int iDeleted = 0;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->EndRecord();
    return true;
}
