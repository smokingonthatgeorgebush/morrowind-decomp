// The local map's tiles when the player enters another cell.
#include <game/map_texture_manager.h>

// Every tile takes over the one that lies the shift away, and is emptied if
// there is none. The order of the loops makes sure that a tile is read before
// it is overwritten.
void MapTextureManager::ShiftCells(short sShiftX, short sShiftY) {   // 0x0041e100
    int i = 0;
    int j = 0;
    if (sShiftX > 0) {
        for (i = 0; i < m_usWidth; i++) {
            if (sShiftY > 0) {
                for (j = 0; j < m_usHeight; j++) {
                    if (i + sShiftX >= 0 && i + sShiftX < m_usWidth && j + sShiftY >= 0 && j + sShiftY < m_usHeight) {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_spMap = m_vecTiles[i + sShiftX][j + sShiftY].m_spMap;
                        m_vecTiles[i][j].m_spFog = m_vecTiles[i + sShiftX][j + sShiftY].m_spFog;
                        m_vecTiles[i][j].m_fX = m_vecTiles[i + sShiftX][j + sShiftY].m_fX;
                        m_vecTiles[i][j].m_fY = m_vecTiles[i + sShiftX][j + sShiftY].m_fY;
                        m_vecTiles[i][j].m_pCell = m_vecTiles[i + sShiftX][j + sShiftY].m_pCell;
                        m_vecTiles[i][j].m_vecDoors = m_vecTiles[i + sShiftX][j + sShiftY].m_vecDoors;
                    } else {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_fX = 0.0f;
                        m_vecTiles[i][j].m_fY = 0.0f;
                        m_vecTiles[i][j].m_pCell = 0;
                        m_vecTiles[i][j].m_vecDoors.clear();
                    }
                }
            } else {
                for (j = m_usHeight - 1; j >= 0; j--) {
                    if (i + sShiftX >= 0 && i + sShiftX < m_usWidth && j + sShiftY >= 0 && j + sShiftY < m_usHeight) {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_spMap = m_vecTiles[i + sShiftX][j + sShiftY].m_spMap;
                        m_vecTiles[i][j].m_spFog = m_vecTiles[i + sShiftX][j + sShiftY].m_spFog;
                        m_vecTiles[i][j].m_fX = m_vecTiles[i + sShiftX][j + sShiftY].m_fX;
                        m_vecTiles[i][j].m_fY = m_vecTiles[i + sShiftX][j + sShiftY].m_fY;
                        m_vecTiles[i][j].m_pCell = m_vecTiles[i + sShiftX][j + sShiftY].m_pCell;
                        m_vecTiles[i][j].m_vecDoors = m_vecTiles[i + sShiftX][j + sShiftY].m_vecDoors;
                    } else {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_fX = 0.0f;
                        m_vecTiles[i][j].m_fY = 0.0f;
                        m_vecTiles[i][j].m_pCell = 0;
                        m_vecTiles[i][j].m_vecDoors.clear();
                    }
                }
            }
        }
    } else {
        for (i = m_usWidth - 1; i >= 0; i--) {
            if (sShiftY > 0) {
                for (j = 0; j < m_usHeight; j++) {
                    if (i + sShiftX >= 0 && i + sShiftX < m_usWidth && j + sShiftY >= 0 && j + sShiftY < m_usHeight) {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_spMap = m_vecTiles[i + sShiftX][j + sShiftY].m_spMap;
                        m_vecTiles[i][j].m_spFog = m_vecTiles[i + sShiftX][j + sShiftY].m_spFog;
                        m_vecTiles[i][j].m_fX = m_vecTiles[i + sShiftX][j + sShiftY].m_fX;
                        m_vecTiles[i][j].m_fY = m_vecTiles[i + sShiftX][j + sShiftY].m_fY;
                        m_vecTiles[i][j].m_pCell = m_vecTiles[i + sShiftX][j + sShiftY].m_pCell;
                        m_vecTiles[i][j].m_vecDoors = m_vecTiles[i + sShiftX][j + sShiftY].m_vecDoors;
                    } else {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_fX = 0.0f;
                        m_vecTiles[i][j].m_fY = 0.0f;
                        m_vecTiles[i][j].m_pCell = 0;
                        m_vecTiles[i][j].m_vecDoors.clear();
                    }
                }
            } else {
                for (j = m_usHeight - 1; j >= 0; j--) {
                    if (i + sShiftX >= 0 && i + sShiftX < m_usWidth && j + sShiftY >= 0 && j + sShiftY < m_usHeight) {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_spMap = m_vecTiles[i + sShiftX][j + sShiftY].m_spMap;
                        m_vecTiles[i][j].m_spFog = m_vecTiles[i + sShiftX][j + sShiftY].m_spFog;
                        m_vecTiles[i][j].m_fX = m_vecTiles[i + sShiftX][j + sShiftY].m_fX;
                        m_vecTiles[i][j].m_fY = m_vecTiles[i + sShiftX][j + sShiftY].m_fY;
                        m_vecTiles[i][j].m_pCell = m_vecTiles[i + sShiftX][j + sShiftY].m_pCell;
                        m_vecTiles[i][j].m_vecDoors = m_vecTiles[i + sShiftX][j + sShiftY].m_vecDoors;
                    } else {
                        m_vecTiles[i][j].m_spMap = 0;
                        m_vecTiles[i][j].m_spFog = 0;
                        m_vecTiles[i][j].m_fX = 0.0f;
                        m_vecTiles[i][j].m_fY = 0.0f;
                        m_vecTiles[i][j].m_pCell = 0;
                        m_vecTiles[i][j].m_vecDoors.clear();
                    }
                }
            }
        }
    }
}
