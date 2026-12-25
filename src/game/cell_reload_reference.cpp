// Cell::ReloadReference: one reference again, as its plugin has it.
#include <game/actor.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

void DebugTrace(const char* pcFormat, ...);     // 0x006e9a00

struct CellGrid { int x, y; };

static inline CellSourceMod* FindSourceMod(IteratedList* pSourceMods, TES3File* pFile) {
    for (IteratedList::Node* pNode = pSourceMods->GetFirst(); pNode; pNode = pSourceMods->GetNext()) {
        CellSourceMod* pMod = (CellSourceMod*)pNode->m_pData;
        if (pMod && pMod->m_pFile == pFile) return pMod;
    }
    return 0;
}

// Moves the file to the cell's record, which it may be at already.
static inline bool SeekToCell(TES3File* pFile, Cell* pCell) {
    if (pFile->m_uiCellRecordOffset && pCell == pFile->m_pCellOfRecord) {
        pFile->SetFilePointer(pFile->m_uiCellRecordOffset);
        return true;
    }
    CellSourceMod* pMod = FindSourceMod(&pCell->m_kAllSourceMods, pFile);
    if (!pMod || !pFile->SetFilePointer(pMod->m_uiFileOffset) || pFile->GetFirstSubrecord() != 'LLEC') return false;
    pFile->m_uiCellRecordOffset = pFile->m_uiFileOffsetNextForm;
    pFile->m_pCellOfRecord = pCell;
    pFile->m_uiCellSearchOffset = 0;
    return true;
}

// The file may number the reference with a master index in the top byte.
static inline bool IsSameID(unsigned int uiFound, unsigned int uiWanted, TES3File* pFile) {
    if (uiFound == uiWanted) return true;
    if ((uiFound & 0xffffff) != uiWanted) return false;
    DebugTrace("ReloadReference looking for index %i in file %s found matching lower bits in index %i.", uiWanted,
        pFile->m_szFileName, uiFound);
    return true;
}

// Takes a reference that is in use back to the state before it was read.
static inline void PrepareForReload(Reference* pReference) {
    if (!pReference->m_pBaseObject) return;
    pReference->m_pBaseObject->VirtualSlot12C();
    pReference->RemoveAllAttachments();
    pReference->SetDisabled(false);
    pReference->SetDeleted(false);
    pReference->SetScale(1.0f, true);
    pReference->SetEmptyInventory(false);
}

static inline void MoveToCell(Reference* pReference, Cell* pCell) {
    if (pReference->GetOwningCollection()) pReference->GetOwningCollection()->Remove(pReference);
    if (!pReference->m_pBaseObject) return;
    switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
    case 'AERC':
    case 'CERC':
    case '_CPN':
    case 'CCPN':
        pCell->m_kActors.PushBack(pReference);
        break;
    default:
        pCell->m_kPersistentRefs.PushBack(pReference);
        break;
    }
}

// A reference that has moved is found by its source id, after the record of
// the move, which names the cell it is in now.
bool Cell::ReloadReference(TES3File* pFile, Reference* pResult, unsigned int uiReferenceID) {   // 0x004e0ab0
    bool bFound = false;
    if (!pFile || !pFile->Reopen(0, false)) return false;
    if (!SeekToCell(pFile, this)) return false;

    unsigned int uiCellOffset = pFile->m_uiFileOffsetNextForm;
    unsigned int uiSearchOffset = pFile->m_uiCellSearchOffset;
    if (uiSearchOffset) pFile->SetFilePointer(uiSearchOffset);
    bool bStartedOver = false;
    bool bHasMoved = (pResult->m_uiObjectFlags >> 8) & 1;
    bool bAtMove = false;
    unsigned int uiSourceID = pResult->m_uiSourceID;
    Cell* pNewCell = 0;
    unsigned int uiID;
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'FRVM':
            if (bHasMoved) {
                pFile->ReadChunkData(&uiID, 0);
                if (uiID == uiSourceID) bAtMove = true;
            }
            break;
        case 'MANC':
            if (bHasMoved && bAtMove) {
                char* pcName = g_kThreadSafeStringBuffer.Get();
                pFile->ReadChunkData(pcName, 260);
                pNewCell = g_pDataHandler->m_pNonDynamicData->GetCellByName(pcName);
                if (!pNewCell) {
                    ReportWarning("Unable to locate cell '%s' in moved reference reload.", pcName);
                    return false;
                }
            }
            break;
        case 'TDNC':
            if (bHasMoved && bAtMove) {
                CellGrid kGrid;
                pFile->ReadChunkData(&kGrid, sizeof(kGrid));
                NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
                pNewCell = pData->GetCellByGrid(kGrid.x, kGrid.y);
                if (!pNewCell) {
                    ReportWarning("Unable to locate cell (%d, %d) in moved reference reload.", kGrid.x, kGrid.y);
                    return false;
                }
            }
            break;
        case 'RMRF':
            if (bHasMoved && (!bAtMove || !pNewCell)) break;
            pFile->ReadChunkData(&uiID, 0);
            if ((bHasMoved && uiID == uiSourceID) || (!bHasMoved && IsSameID(uiID, uiReferenceID, pFile))) {
                bFound = true;
                PrepareForReload(pResult);
                if (LoadReference(pResult, pFile, false, false, this) && bHasMoved) MoveToCell(pResult, pNewCell);
            }
            break;
        }
        if (!pFile->HasNextSubrecord() && !bFound) {
            if (bStartedOver || !uiSearchOffset) return false;
            bStartedOver = true;
            pFile->SetFilePointer(uiCellOffset);
        }
    } while (!bFound);
    return true;
}
