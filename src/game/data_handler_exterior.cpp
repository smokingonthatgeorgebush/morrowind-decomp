// DataHandler: finding an exterior cell near the player.
#include <stdlib.h>
#include <windows.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/critical_section.h>
#include <game/debug.h>
#include <game/util.h>
#include <game/water_controller.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/static.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

Cell* DataHandler::GetExteriorCell(int iX, int iY) {
    int iColumn = iX - m_iCentralGridX + 1;
    int iRow = iY - m_iCentralGridY + 1;
    if (iColumn < 3 && iRow < 3 && iColumn >= 0 && iRow >= 0) {
        ExteriorCellData* pData = m_apExteriorCellData[iColumn * 3 + iRow];
        if (pData) {
            Cell* pCell = pData->m_pCell;
            if (pCell) return pCell;
        }
    }
    return m_pNonDynamicData->GetCellByGrid(iX, iY);
}

bool DataHandler::IsExteriorCellBuffered(int iX, int iY) {
    for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
        Cell* pCell = m_ppExteriorCellBuffer[i];
        if (pCell && pCell->GetExteriorGridX() == iX && m_ppExteriorCellBuffer[i]->GetExteriorGridY() == iY) return true;
    }
    return false;
}

void DataHandler::ClearInteriorCellBuffer(bool bKeepCurrent) {
    for (unsigned int i = 0; i < g_uiInteriorCellBufferSize; i++) {
        Cell* pCell = m_ppInteriorCellBuffer[i];
        if (pCell) {
            if (bKeepCurrent && m_pCurrentInteriorCell && pCell == m_pCurrentInteriorCell) continue;
            m_pNonDynamicData->ReleaseCell(pCell);
            m_ppInteriorCellBuffer[i] = 0;
        }
    }
}

void DataHandler::WaitForBackgroundThread() {
    if (m_bBackgroundThreadRunning) {
        m_bStopBackgroundThread = true;
        while (m_bBackgroundThreadRunning) {
            if (m_bBackgroundThreadAbort) break;
            if (m_iThreadSleepTime == -1) Sleep(4); else Sleep(m_iThreadSleepTime);
        }
    }
}

void UI_DestroyLoadingMenu();

void DataHandler::SetTotalRecords(unsigned int uiTotal, bool bFlag) {
    unsigned int uiOld = m_uiTotalRecords;
    if (!uiOld || uiOld < m_uiLoadedRecords) m_uiLoadedRecords = 0;
    if (uiOld != 0 || uiTotal != 0) {
        m_uiTotalRecords = uiTotal;
        if (!m_hBackgroundThread || uiTotal == 0) {
            m_uiLoadedRecords = 0;
            if (uiTotal == 0 && bFlag) UI_DestroyLoadingMenu();
        }
    }
}

// NOT MATCHING YET (0x0048a180): moves a cell to the end of the used part of the
// exterior cell buffer (shifting the later ones down). The original walks the
// second loop with a separate pointer induction variable (`lea edi,[i*4+4]`,
// `add edi,4`) and keeps the cell in ebp; ours indexes [edx+eax*4+4] and is 12
// bytes shorter. Tried: while/for/do forms, a goto-to-found structure (the
// idiom that fixed AddInteriorCellToBuffer), a separate j index, a walking
// Cell** pointer in the first loop.
void DataHandler::MoveExteriorCellToBufferEnd(Cell* pCell) {
    if (pCell) {
        int iLast = g_uiExteriorCellBufferSize - 1;
        int i = 0;
        for (; i < iLast; i++) {
            Cell* pEntry = m_ppExteriorCellBuffer[i];
            if (pEntry == pCell) break;
            if (!pEntry) return;
        }
        if (i < iLast) {
            int j = i;
            while (j < iLast) {
                Cell* pNext = m_ppExteriorCellBuffer[j + 1];
                if (!pNext) break;
                m_ppExteriorCellBuffer[j] = pNext;
                j++;
            }
            m_ppExteriorCellBuffer[j] = pCell;
        }
    }
}

void DataHandler::AddInteriorCellToBuffer(Cell* pCell) {
    unsigned int i;
    int j;
    for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
        if (m_ppInteriorCellBuffer[i] == pCell) goto Found;
    }
    for (j = g_uiInteriorCellBufferSize - 1; j >= 0; j--) {
        if (j == (int)g_uiInteriorCellBufferSize - 1 && m_ppInteriorCellBuffer[j]) m_pNonDynamicData->ReleaseCell(m_ppInteriorCellBuffer[j]);
        if (j) m_ppInteriorCellBuffer[j] = m_ppInteriorCellBuffer[j - 1];
        else m_ppInteriorCellBuffer[j] = 0;
    }
    m_ppInteriorCellBuffer[0] = pCell;
    return;
Found:
    for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
        if (m_ppInteriorCellBuffer[i] == pCell) goto Move;
    }
    return;
Move:
    for (; i != 0; i--) m_ppInteriorCellBuffer[i] = m_ppInteriorCellBuffer[i - 1];
    m_ppInteriorCellBuffer[0] = pCell;
}

IteratedList* DataHandler::GetCollisionReferenceList(const float* pfPosition, int* piCellX, int* piCellY) {
    m_iCollisionCellX = (FloatToInt(pfPosition[0]) >> 11) - (m_iCollisionGridOriginX << 2) + 16;
    m_iCollisionCellY = (FloatToInt(pfPosition[1]) >> 11) - (m_iCollisionGridOriginY << 2) + 16;
    *piCellX = m_iCollisionCellX;
    *piCellY = m_iCollisionCellY;
    if (m_iCollisionCellX >= 0 && m_iCollisionCellX < 48 && m_iCollisionCellY >= 0 && m_iCollisionCellY < 48) {
        return &m_aakCollisionReferenceGrid[m_iCollisionCellX][m_iCollisionCellY];
    }
    DebugTrace("TES::GetCollideList : object is outside of collision grid (%f, %f) -> (%d, %d) - should be in [0, %d), centercollide (%d, %d)",
        pfPosition[0], pfPosition[1], *piCellX, *piCellY, 48, m_iCollisionGridOriginX, m_iCollisionGridOriginY);
    return 0;
}

void* DataHandler::FindLandRenderData(void* pOwner) {
    if (pOwner) {
        int i, j;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                void** ppData = (void**)m_apBackgroundLoadExteriorCellData[i * 5 + j]->m_pLandRenderData;
                if (ppData && *ppData == pOwner) return ppData;
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                void** ppData = (void**)m_apExteriorCellData[i * 3 + j]->m_pLandRenderData;
                if (ppData && *ppData == pOwner) return ppData;
            }
        }
    }
    return 0;
}

// NOT MATCHING YET (0x0048a1f0): releases buffered exterior cells that are not
// the current interior cell nor inside the 3x3 around the player. The original
// keeps a redundant `test edi,edi` before the keep checks and lays the interior
// branch out after the exterior one (180 bytes against our 176). Tried:
// nested and continue forms, a goto to the loop end, exterior-first ordering,
// min-corner locals.
// True when a buffered cell is still needed: the current interior cell, or an
// exterior cell in the 3x3 around the player while outside.
static inline bool IsBufferedCellNeeded(DataHandler* pHandler, Cell* pCell) {
    if (pCell) {
        if (!pCell->IsInterior()) {
            int iY = pCell->GetExteriorGridY();
            int iX = pCell->GetExteriorGridX();
            if (pHandler->m_pCurrentInteriorCell) return false;
            int iMinX = pHandler->m_iCentralGridX - 1;
            int iMinY = pHandler->m_iCentralGridY - 1;
            if (iX < iMinX) return false;
            if (iX >= iMinX + 3) return false;
            if (iY < iMinY) return false;
            if (iY >= iMinY + 3) return false;
            return true;
        }
        if (pHandler->m_pCurrentInteriorCell == pCell) return true;
    }
    return false;
}

void DataHandler::ReleaseBufferedExteriorCells(bool bKeepNeeded) {
    for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
        if (!m_ppExteriorCellBuffer[i]) continue;
        if (bKeepNeeded && IsBufferedCellNeeded(this, m_ppExteriorCellBuffer[i])) continue;
        m_pNonDynamicData->ReleaseCell(m_ppExteriorCellBuffer[i]);
        m_ppExteriorCellBuffer[i] = 0;
    }
}

void DataHandler::ClearCollisionReferenceGrid() {
    for (int i = 0; i < 48; i++) {
        for (int j = 0; j < 48; j++) {
            m_aakCollisionReferenceGrid[i][j].RemoveAll();
        }
    }
}

void DataHandler::UnloadLoadedExteriorCells() {
    if (m_pNonDynamicData) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                ExteriorCellData* pData = m_apExteriorCellData[i * 3 + j];
                if (pData->m_iLoadingState == 1) pData->Unload();
            }
        }
    }
}

// IsCellInMemory(pCell, true), with the grid test left as a call.
static inline bool CellInMemoryCurrent(DataHandler* pHandler, Cell* pCell) {
    if (pCell) {
        if (!pCell->IsInterior()) {
            return pHandler->IsExteriorGridInMemory(pCell->GetExteriorGridX(), pCell->GetExteriorGridY(), true);
        }
        if (pHandler->m_pCurrentInteriorCell == pCell) return true;
    }
    return false;
}

void DataHandler::UnloadCells(bool bKeepCurrent) {
    if (!bKeepCurrent || m_pCurrentInteriorCell) UnloadLoadedExteriorCells();
    unsigned int i;
    for (i = 0; i < g_uiExteriorCellBufferSize; i++) {
        if (!m_ppExteriorCellBuffer[i]) continue;
        if (bKeepCurrent && CellInMemoryCurrent(this, m_ppExteriorCellBuffer[i])) continue;
        m_pNonDynamicData->ReleaseCell(m_ppExteriorCellBuffer[i]);
        m_ppExteriorCellBuffer[i] = 0;
    }
    ClearBackgroundLoadGrid();
    if (m_pCurrentInteriorCell && !bKeepCurrent) {
        for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
            if (m_ppInteriorCellBuffer[i] == m_pCurrentInteriorCell) goto Buffered;
        }
        m_pNonDynamicData->ReleaseCell(m_pCurrentInteriorCell);
    }
Buffered:
    for (i = 0; i < g_uiInteriorCellBufferSize; i++) {
        Cell* pCell = m_ppInteriorCellBuffer[i];
        if (!pCell) continue;
        if (bKeepCurrent && m_pCurrentInteriorCell && pCell == m_pCurrentInteriorCell) continue;
        m_pNonDynamicData->ReleaseCell(pCell);
        m_ppInteriorCellBuffer[i] = 0;
    }
    if (!bKeepCurrent) m_pCurrentInteriorCell = 0;
    ClearCollisionReferenceGrid();
    m_bCellChanged = false;
    m_bUseCellTransitionFader = true;
}

void DataHandler::UnloadExteriorEdge(int iDirection) {
    int iRow = 0;
    int iColumn = 0;
    int iRowStep = 0;
    int iColumnStep = 0;
    switch (iDirection) {
    case 1:
        iRowStep = 1;
        break;
    case 2:
        iColumn = 2;
        iRowStep = 1;
        break;
    case 4:
        iColumnStep = 1;
        break;
    case 8:
        iRow = 2;
        iColumnStep = 1;
        break;
    }
    int iRowStart = iRow * 3;
    int iRowIncrement = iRowStep * 3;
    for (int i = 3; i != 0; i--) {
        ExteriorCellData* pData = m_apExteriorCellData[iRowStart + iColumn];
        if (pData->m_iLoadingState) pData->Unload();
        iRowStart += iRowIncrement;
        iColumn += iColumnStep;
    }
}

void DataHandler::UpdateCurrentCell() {
    if (m_pCurrentInteriorCell) {
        m_pCurrentCell = m_pCurrentInteriorCell;
        return;
    }
    if (!g_pWorldController->GetMobilePlayer()) {
        m_pCurrentCell = 0;
        return;
    }
    NiPoint3 kPosition = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
    int iY = FloatToInt(kPosition.y);
    int iX = FloatToInt(kPosition.x);
    m_pCurrentCell = m_pNonDynamicData->GetCellByGrid(iX >> 13, iY >> 13);
    if (!m_pNonDynamicData->m_bIsSavingOrLoading) m_pLastExteriorCell = m_pCurrentCell;
}

// NOT MATCHING YET (0x0048ef40): same size; 16 bytes differ. The original keeps
// the last-exterior X in eax and reuses esi (this) for Y; we use ecx/eax. The
// old `xor eax,eax` puzzle was the 0 return value. Tried: the bool flag, nested
// tests with int locals, both locals up front, `* 8192`, a whole NiPoint3
// assignment, direct returns instead of pResult.
Reference* DataHandler::FindMarkerNearPlayer(Static* pMarker) {
    Reference* pResult = 0;
    if (pMarker == g_pTempleMarker || pMarker == g_pDivineMarker) {
        NiPoint3 kPosition = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
        if (m_pCurrentInteriorCell && m_iLastExteriorCellPositionX != 0x7FFFFFFF && m_iLastExteriorCellPositionY != 0x7FFFFFFF) {
            kPosition.x = (float)(m_iLastExteriorCellPositionX << 13);
            kPosition.y = (float)(m_iLastExteriorCellPositionY << 13);
        }
        NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
        pResult = (Reference*)pData->FindNearestMarker(pMarker, &kPosition.x, 0, -1);
    }
    return pResult;
}

void DataHandler::SetCentralPosition(const float* pfPosition, bool bFlag) {
    if (m_pNonDynamicData && !m_pCurrentInteriorCell) {
        m_iCentralGridX = FloatToInt(pfPosition[0]) >> 13;
        m_iCentralGridY = FloatToInt(pfPosition[1]) >> 13;
        m_pWaterController->SetCentralGrid(m_iCentralGridX, m_iCentralGridY);
        LoadExteriorCells(bFlag);
    }
}

// Set while UpdateCentralPosition runs, so it does not run again from inside.
// Working name.
extern bool g_bUpdatingCentralPosition;   // 0x007c9c98

// NOT MATCHING YET (0x00485680): 24 bytes short. The original saves edi only in
// the valid-grid branch, so its two inlined SetCentralPosition bodies differ
// (one reads the position through edi, one through eax) and are both kept; ours
// saves edi at entry and VC6 merges the two copies (the early-return spill
// family). Tried: separate returns, nested ifs, a position local in the branch,
// the inverted neighbour test.
void DataHandler::UpdateCentralPosition(const float* pfPosition) {
    if (!m_pNonDynamicData || m_pCurrentInteriorCell || g_bUpdatingCentralPosition) return;
    g_bUpdatingCentralPosition = true;
    if (m_iCentralGridX != 0x7FFFFFFF && m_iCentralGridY != 0x7FFFFFFF) {
        int iX = FloatToInt(pfPosition[0]) >> 13;
        int iY = FloatToInt(pfPosition[1]) >> 13;
        if (m_iCentralGridX != iX || m_iCentralGridY != iY) {
            if (abs(iX - m_iCentralGridX) <= 1 && abs(iY - m_iCentralGridY) <= 1) {
                UpdateCellThreadLoader(pfPosition);
                g_bUpdatingCentralPosition = false;
                return;
            }
            SetCentralPosition(pfPosition, false);
        }
    } else {
        SetCentralPosition(pfPosition, false);
    }
    g_bUpdatingCentralPosition = false;
}

void DataHandler::ResumeBackgroundThread() {
    m_pCriticalSection->Enter("TES::Resume_Thread");
    if (!m_bBackgroundThreadRunning) {
        SetThreadPriority((HANDLE)m_hBackgroundThread, g_iBackgroundThreadPriority);
        DebugTrace("Resuming Background Thread %d\n", m_hBackgroundThread);
        m_bUnknownB518 = false;
        m_bBackgroundThreadRunning = true;
        m_pCriticalSection->Leave();
        ResumeThread((HANDLE)m_hBackgroundThread);
    } else {
        m_pCriticalSection->Leave();
    }
}

bool DataHandler::IsExteriorGridInMemory(int iX, int iY, bool bCurrentOnly) {
    if (bCurrentOnly) {
        if (m_pCurrentInteriorCell) return false;
    } else {
        for (unsigned int i = 0; i < g_uiExteriorCellBufferSize; i++) {
            if (m_ppExteriorCellBuffer[i] && m_ppExteriorCellBuffer[i]->GetExteriorGridX() == iX
                && m_ppExteriorCellBuffer[i]->GetExteriorGridY() == iY) return true;
        }
    }
    int iFirstX = m_iCentralGridX - 1;
    int iFirstY = m_iCentralGridY - 1;
    if (iX < iFirstX) return false;
    if (iX >= iFirstX + 3) return false;
    if (iY < iFirstY) return false;
    bool bIn = iY < iFirstY + 3;
    return bIn;
}

bool DataHandler::GetLandHeightAtPosition(const NiPoint3* pPoint, float* pfHeight) {
    int iX = FloatToInt(pPoint->x);
    int iY = FloatToInt(pPoint->y);
    if (iX % 8192 == 0 && iX > pPoint->x) iX--;
    if (iY % 8192 == 0 && iY > pPoint->y) iY--;
    *pfHeight = 0.0f;
    iX >>= 13;
    iY >>= 13;
    if (!g_pLandQueryCell || g_pLandQueryCell->GetExteriorGridX() != iX || g_pLandQueryCell->GetExteriorGridY() != iY) {
        g_pLandQueryCell = GetExteriorCell(iX, iY);
    }
    if (g_pLandQueryCell) {
        return g_pLandQueryCell->GetOrCreateLandscape()->GetHeightAtPosition(pPoint, pfHeight);
    }
    return false;
}

bool DataHandler::GetLandNormalAtPosition(const NiPoint3* pPoint, NiPoint3* pNormal) {
    int iX = FloatToInt(pPoint->x);
    int iY = FloatToInt(pPoint->y);
    if (iX % 8192 == 0 && iX > pPoint->x) iX--;
    if (iY % 8192 == 0 && iY > pPoint->y) iY--;
    pNormal->x = NiPoint3::ZERO.x;
    pNormal->y = NiPoint3::ZERO.y;
    pNormal->z = 1.0f;
    iX >>= 13;
    iY >>= 13;
    if (!g_pLandQueryCell || g_pLandQueryCell->GetExteriorGridX() != iX || g_pLandQueryCell->GetExteriorGridY() != iY) {
        g_pLandQueryCell = GetExteriorCell(iX, iY);
    }
    if (g_pLandQueryCell) {
        return g_pLandQueryCell->GetOrCreateLandscape()->GetNormalAtPosition(pPoint, pNormal);
    }
    return false;
}

NiTriShape* DataHandler::GetLandShapeAtPosition(const NiPoint3* pPoint) {
    int iX = FloatToInt(pPoint->x);
    int iY = FloatToInt(pPoint->y);
    if (iX % 8192 == 0 && iX > pPoint->x) iX--;
    if (iY % 8192 == 0 && iY > pPoint->y) iY--;
    iX >>= 13;
    iY >>= 13;
    if (!g_pLandQueryCell || g_pLandQueryCell->GetExteriorGridX() != iX || g_pLandQueryCell->GetExteriorGridY() != iY) {
        g_pLandQueryCell = GetExteriorCell(iX, iY);
    }
    if (g_pLandQueryCell && !g_pLandQueryCell->IsInterior()) {
        return g_pLandQueryCell->GetOrCreateLandscape()->GetShapeAtPosition(pPoint);
    }
    return 0;
}

void DataHandler::UpdateCollisionGroupsForActiveCells(bool bForce) {
    if (g_bChangingCells) {
        if (bForce) g_bCollisionUpdatePending = true;
        return;
    }
    if (!g_bCollisionUpdatePending) {
        if (!bForce && m_iCentralGridX == m_iCollisionGridOriginX && m_iCentralGridY == m_iCollisionGridOriginY) return;
    } else {
        g_pWorldController->m_pMobManager->m_pProcessManager->ResetCollisionGroup();
    }
    ClearCollisionReferenceGrid();
    m_iCollisionGridOriginX = m_iCentralGridX;
    m_iCollisionGridOriginY = m_iCentralGridY;
    if (m_pCurrentInteriorCell) {
        AddReferencesToCollisionGrid(&m_pCurrentInteriorCell->m_kPersistentRefs);
        AddReferencesToCollisionGrid(&m_pCurrentInteriorCell->m_kActors);
        AddReferencesToCollisionGrid(m_pCurrentInteriorCell->GetTemporaryRefs());
    } else {
        for (int x = 0; x < 3; x++) {
            for (int y = 0; y < 3; y++) {
                ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
                if (pData->m_iLoadingState == 1) {
                    Cell* pCell = pData->m_pCell;
                    if (pCell) {
                        AddReferencesToCollisionGrid(&pCell->m_kPersistentRefs);
                        AddReferencesToCollisionGrid(&pCell->m_kActors);
                        AddReferencesToCollisionGrid(pCell->GetTemporaryRefs());
                    }
                }
            }
        }
    }
    g_bCollisionUpdatePending = false;
}
