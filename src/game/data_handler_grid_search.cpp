// DataHandler: finding a grid cell by its loading state.
#include <game/data_handler.h>

// The order the background-load grid is visited in: the centre, its
// neighbours, then outwards. Each entry is an x, y grid position.
extern const int g_aaiBackgroundLoadOrder[25][2];   // 0x00789ff0

bool DataHandler::FindCellInLoadingState(int iState, int* piX, int* piY, bool bBackground) {
    if (bBackground) {
        for (int i = 0; i < 25; i++) {
            *piX = g_aaiBackgroundLoadOrder[i][0];
            *piY = g_aaiBackgroundLoadOrder[i][1];
            if (iState >= 2 && iState <= 4
                && m_apBackgroundLoadExteriorCellData[*piX * 5 + *piY]->m_iLoadingState == iState) return true;
            if (*piX > 0 && *piX <= 3 && *piY > 0 && *piY <= 3
                && m_apExteriorCellData[(*piX - 1) * 3 + *piY - 1]->m_iLoadingState == iState) return true;
        }
    } else {
        for (*piX = 0; *piX < 3; (*piX)++) {
            for (*piY = 0; *piY < 3; (*piY)++) {
                if (iState < 2 || iState > 4) return false;
                if (m_apExteriorCellData[*piX * 3 + *piY]->m_iLoadingState == iState) return true;
            }
        }
    }
    return false;
}
