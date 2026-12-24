// LoadLeveledReference: reads the record of the creature a leveled list spawned,
// which follows the list's own reference in the file. Working name.
#include <stdlib.h>
#include <string.h>
#include <game/cell.h>
#include <game/cell_moved_references.h>
#include <game/iterated_list.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

extern ThreadSafeStringBuffer g_kThreadSafeStringBuffer;   // 0x007cb478

bool LoadLeveledReference(Reference* pReference, Reference* pLeveled, TES3File* pFile, bool bMustBeInMaster,
    bool bAddToCell, Cell* pCell, int* piNextTag) {
    bool bLoaded = false;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    CellMovedReference* pMoved = 0;
    while (true) {
        if (!pFile->HasNextSubrecord()) goto failed;
        int iTag = pFile->GetNextSubrecord();
        switch (iTag) {
        case 'FRVM': {   // it has moved to another cell
            pMoved = new CellMovedReference;
            pMoved->m_ucFlags |= 2;
            pFile->ReadChunkData(&pMoved->m_uiSourceID, 4);
            CellMovedReference* pOld = FindMovedReferenceBySourceIDInline(pCell, pMoved->m_uiSourceID);
            if (pOld) {
                RemoveMovedReferenceInline(pCell, pOld);
                delete pOld;
            }
            if (pMoved) {
                if (!pCell->m_pMovedReferences) pCell->m_pMovedReferences = new IteratedList;
                pCell->m_pMovedReferences->AddTail(pMoved);
            }
            break;
        }
        case 'MANC':   // the interior cell it moved to
            if (pMoved) {
                pMoved->m_ucFlags |= 4;
                pFile->ReadChunkData(pcBuffer, 260);
                char* pcName = (char*)malloc(strlen(pcBuffer) + 1);
                strcpy(pcName, pcBuffer);
                pMoved->m_pcUnknown0C = pcName;
            }
            break;
        case 'TDNC':   // or the grid position of the exterior cell
            if (pMoved) {
                void* pGrid = malloc(8);
                pFile->ReadChunkData(pGrid, 8);
                pMoved->m_pUnknown0C = pGrid;
            }
            break;
        case 'RMRF':   // the reference itself
            pFile->ReadChunkData(pcBuffer, 32);
            if (Cell::LoadReference(pLeveled, pFile, bMustBeInMaster, bAddToCell, pCell)) {
                pLeveled->SetLeveledBaseReference(pReference, true);
                if (!pReference->GetDeleted()) pReference->SetLeveledBaseReference(pLeveled, true);
                if (pMoved) {
                    pMoved->m_pReference = pLeveled;
                    if (pMoved->m_pUnknown0C) {
                        bLoaded = true;
                        goto done;
                    }
                } else {
                    bLoaded = true;
                    goto done;
                }
            } else {
                pReference->SetLeveledBaseReference(0, true);
            }
            goto failed;
        }
    }
failed:
    // Without a reference and a place the entry must not stay in the list.
    if (pMoved) {
        RemoveMovedReferenceInline(pCell, pMoved);
        delete pMoved;
    }
done:
    *piNextTag = pFile->GetNextSubrecord();
    return bLoaded;
}
