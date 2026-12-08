// Reading a script's compiled code again from its plugin.
#include <stdlib.h>
#include <string.h>
#include <game/debug.h>
#include <game/script.h>
#include <game/tes3_file.h>

// One subrecord each; false stops the reading.
static inline bool ReadScriptHeader(Script* pScript, TES3File* pFile, bool& bFound) {
    if (pFile->GetNextSubrecord() == 'DHCS') {
        ScriptHeader kHeader;
        pFile->ReadChunkData(&kHeader, sizeof(kHeader));
        if (_stricmp(kHeader.m_szName, pScript->GetObjectID())) return false;
        bFound = true;
    }
    return true;
}

static inline bool ReadScriptData(Script* pScript, TES3File* pFile, bool& bFound) {
    if (pFile->GetNextSubrecord() == 'TDCS') {
        unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
        if (pScript->m_pucMachineCode) free(pScript->m_pucMachineCode);
        pScript->m_pucMachineCode = (unsigned char*)calloc(1, uiSize);
        pFile->ReadChunkData(pScript->m_pucMachineCode, 0);
        bFound = true;
    }
    return true;
}

// NOT MATCHING YET (0x004ff9d0): 283 bytes against 320. Each reading loop in
// the original keeps a second, always-true flag in al and tests the found flag
// twice. Tried: break, a bool set in the body, an inline always-true function,
// and an inline reader for each subrecord.
// A bool tested in the loop condition (per loop or shared, with if or switch)
// gives 291 or 337 bytes.
bool Script::ReloadMachineCode() {
    if (!m_pucMachineCode) return true;
    TES3File* pFile = GetSourceMod();
    if (!pFile || !pFile->Reopen(0, false)) return false;
    bool bFound = false;
    do {
        if (pFile->GetFirstSubrecord() == 'TPCS') {
            do {
            } while (ReadScriptHeader(this, pFile, bFound) && !bFound && pFile->HasNextSubrecord());
        }
    } while (!bFound && pFile->NextRecord(true));
    if (bFound) {
        bFound = false;
        do {
        } while (ReadScriptData(this, pFile, bFound) && !bFound && pFile->HasNextSubrecord());
        if (!bFound) {
            ReportWarning("Unable to reload compiled data for script '%s'.\r\n", m_kHeader.m_szName);
            return false;
        }
        ResetEventsAndVars();
    }
    return bFound;
}
