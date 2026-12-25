// Reading a cell back from the plugins it came from, and unloading it.
#include <game/cell.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/static.h>
#include <game/tes3_file.h>

void Cell::SetLastModifyingFile(TES3File* pFile, int iUnused) {
    m_pLastModifyingFile = pFile;
    if (!pFile->IsOpen()) m_pLastModifyingFile->Reopen(0, false);
}

bool Cell::LoadAllReferences() {
    if (m_uiCellFlags & 0x10) return true;
    bool bResult = true;
    for (IteratedList::Node* pNode = m_kAllSourceMods.GetFirst(); pNode; pNode = m_kAllSourceMods.GetNext()) {
        if (!LoadReferences((CellSourceMod*)pNode->m_pData)) bResult = false;
    }
    *(unsigned char*)&m_uiCellFlags |= 0x10;
    return bResult;
}

bool Cell::LoadWaterLevel() {
    bool bResult = true;
    for (IteratedList::Node* pNode = m_kAllSourceMods.GetFirst(); pNode; pNode = m_kAllSourceMods.GetNext()) {
        CellSourceMod* pMod = (CellSourceMod*)pNode->m_pData;
        TES3File* pFile;
        if (pMod && (pFile = pMod->m_pFile) != 0 && pFile->Reopen(0, false) && pFile->SetFilePointer(pMod->m_uiFileOffset)
            && pFile->GetFirstSubrecord() == 'LLEC') {
            pFile->m_uiCellRecordOffset = pFile->m_uiFileOffsetNextForm;
            pFile->m_pCellOfRecord = this;
            pFile->m_uiCellSearchOffset = 0;
            bool bDone = false;
            do {
                switch ((int)pFile->GetNextSubrecord()) {
                case 'TGHW':
                    if (HasOwnWater()) pFile->ReadChunkData(&m_fWaterLevel, 0);
                    break;
                case 'VTNI':
                    if (HasOwnWater()) {
                        int iWaterLevel = 0;
                        pFile->ReadChunkData(&iWaterLevel, 0);
                        m_fWaterLevel = (float)iWaterLevel;
                    }
                    break;
                case 0:
                case 'RMRF':
                    bDone = true;
                    break;
                }
            } while (!bDone && pFile->HasNextSubrecord());
        } else {
            bResult = false;
        }
    nextMod:;
    }
    return bResult;
}
