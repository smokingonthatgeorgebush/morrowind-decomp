// Saving a script's record: its header, variables and global target.
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>

bool Script::SaveRecordSpecific(TES3File* pFile) {
    if (!m_pucMachineCode) return true;
    WriteFileHeader(pFile);
    pFile->WriteChunkData('DHCS', &m_kHeader, sizeof(m_kHeader));
    m_kVarValues.Save(pFile, &m_kHeader);
    if (g_pWorldController->IsGlobalScriptRunning(this)) {
        int iTarget = g_pWorldController->GetGlobalScriptTarget(this);
        pFile->WriteChunkData('MANR', &iTarget, sizeof(iTarget));
    }
    pFile->EndRecord();
    return true;
}
