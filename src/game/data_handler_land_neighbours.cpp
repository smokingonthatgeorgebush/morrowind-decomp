// DataHandler: telling each landscape of the 3x3 grid about its neighbours.
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <ni/NiNode.h>

// NOT MATCHING YET (0x0048e150): 484 bytes against 500. The original
// recomputes x * 3 + y for every access (lea ebx,[x*3] per row, [ebx+esi]
// per use, shl 5 for the neighbour array) and keeps x spilled; VC6 strength-
// reduces ours into running pointers into both arrays. Tried a [3][3][8]
// array, direct indexing without the data local, and an index local.
void DataHandler::UpdateLandscapeNeighbours() {
    if (!m_pNonDynamicData || m_pCurrentInteriorCell) return;
    Landscape* aapNeighbours[9][8];
    memset(aapNeighbours, 0, sizeof(aapNeighbours));
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            ExteriorCellData* pData = m_apExteriorCellData[x * 3 + y];
            if (!pData->m_iLoadingState || !pData->m_pCell) continue;
            Landscape* pLand = pData->m_pCell->GetOrCreateLandscape();
            if (!pLand) continue;
            Cell* pCell;
            if (x != 0) {
                pCell = m_apExteriorCellData[x * 3 + y - 3]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][3] = pCell->GetOrCreateLandscape();
            }
            if (x != 2) {
                pCell = m_apExteriorCellData[x * 3 + y + 3]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][4] = pCell->GetOrCreateLandscape();
            }
            if (y != 2) {
                pCell = m_apExteriorCellData[x * 3 + y + 1]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][1] = pCell->GetOrCreateLandscape();
            }
            if (y != 0) {
                pCell = m_apExteriorCellData[x * 3 + y - 1]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][6] = pCell->GetOrCreateLandscape();
            }
            if (aapNeighbours[x * 3 + y][1] && aapNeighbours[x * 3 + y][3]) {
                pCell = m_apExteriorCellData[x * 3 + y - 2]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][0] = pCell->GetOrCreateLandscape();
            }
            if (aapNeighbours[x * 3 + y][1] && aapNeighbours[x * 3 + y][4]) {
                pCell = m_apExteriorCellData[x * 3 + y + 4]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][2] = pCell->GetOrCreateLandscape();
            }
            if (aapNeighbours[x * 3 + y][6] && aapNeighbours[x * 3 + y][3]) {
                pCell = m_apExteriorCellData[x * 3 + y - 4]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][5] = pCell->GetOrCreateLandscape();
            }
            if (aapNeighbours[x * 3 + y][6] && aapNeighbours[x * 3 + y][4]) {
                pCell = m_apExteriorCellData[(x + 1) * 3 + y - 1]->m_pCell;
                if (pCell) aapNeighbours[x * 3 + y][7] = pCell->GetOrCreateLandscape();
            }
            pLand->SetNeighbours(aapNeighbours[x * 3 + y]);
        }
    }
    m_pWorldLandscapeRoot->UpdateEffects();
    m_pWorldLandscapeRoot->UpdateProperties();
    m_pWorldLandscapeRoot->Update(0.0f, false, true);
}
