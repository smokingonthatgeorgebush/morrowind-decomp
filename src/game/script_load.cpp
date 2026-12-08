// Reading a script's record: its header, code, names and saved variables.
#include <stdlib.h>
#include <game/debug.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x004ff700): 665 bytes against 679. The original keeps
// calloc's import in ebx and bReset on the stack; ours holds a zero in ebx.
// Tried: for/while/do-while loops, memset, a constructor and assignments for the
// counts (memset drops the zero register but bReset then takes ebx), the order
// of the declarations, and separate bodies for the paired tags.
bool Script::LoadObjectSpecific(TES3File* pFile) {
    bool bReset = true;
    if (pFile->GetFirstSubrecord() != 'TPCS') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'DHCA':
        case 'DHCS':
            pFile->ReadChunkData(&m_kHeader, 0);
            break;
        case 'RVCA':
        case 'RVCS':
            m_pcVarNames = (char*)calloc(1, pFile->m_kCurrentChunkHeader.m_uiSize);
            pFile->ReadChunkData(m_pcVarNames, 0);
            break;
        case 'TDCA':
        case 'TDCS':
            m_pucMachineCode = (unsigned char*)calloc(1, pFile->m_kCurrentChunkHeader.m_uiSize);
            pFile->ReadChunkData(m_pucMachineCode, 0);
            break;
        case 'SCLS': {
            unsigned int auiCounts[3] = { 0, 0, 0 };
            bReset = false;
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize == sizeof(auiCounts)) {
                pFile->ReadChunkData(auiCounts, 0);
            } else if (uiSize == sizeof(unsigned int) * 4) {
                unsigned int auiOld[4];
                pFile->ReadChunkData(auiOld, 0);
                auiCounts[0] = auiOld[0];
                auiCounts[1] = auiOld[1];
                auiCounts[2] = auiOld[2];
            } else {
                ReportWarning("Invalid local count data found in script '%s'.", m_kHeader.m_szName);
                break;
            }
            if (auiCounts[0] != m_kHeader.m_uiShortCount || auiCounts[1] != m_kHeader.m_uiLongCount
                || auiCounts[2] != m_kHeader.m_uiFloatCount) {
                if (auiCounts[0] > m_kHeader.m_uiShortCount || auiCounts[1] > m_kHeader.m_uiLongCount
                    || auiCounts[2] > m_kHeader.m_uiFloatCount) {
                    ReportWarning("Local count for script '%s' differs from saved local count. Variables will be reinitialized.\r\n", m_kHeader.m_szName);
                    bReset = true;
                } else {
                    ReportWarning("Local count for script '%s' differs from saved local count.\r\n", m_kHeader.m_szName);
                    ResetEventsAndVars();
                }
            }
            break;
        }
        case 'DSLS':
            if (m_kVarValues.m_psShortValues && !bReset) {
                pFile->ReadChunkData(m_kVarValues.m_psShortValues, m_kHeader.m_uiShortCount * sizeof(short));
            }
            break;
        case 'DLLS':
            if (m_kVarValues.m_plLongValues && !bReset) {
                pFile->ReadChunkData(m_kVarValues.m_plLongValues, m_kHeader.m_uiLongCount * sizeof(long));
            }
            break;
        case 'DFLS':
            if (m_kVarValues.m_pfFloatValues && !bReset) {
                pFile->ReadChunkData(m_kVarValues.m_pfFloatValues, m_kHeader.m_uiFloatCount * sizeof(float));
            }
            break;
        case 'MANR': {
            Reference* pReference;
            pFile->ReadChunkData(&pReference, sizeof(pReference));
            g_pWorldController->AddGlobalScript(this, pReference);
            break;
        }
        case 'ELED':
            SetDeleted(true);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    if (!m_pucMachineCode) {
        ReportWarning("Script '%s' in file '%s' has not been compiled.\r\n", m_kHeader.m_szName, pFile->m_szFileName);
    }
    if (bReset) ResetEventsAndVars();
    return true;
}
