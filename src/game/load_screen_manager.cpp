// The loading screen and the intro movies it plays.
#include <game/load_screen_manager.h>

void LoadScreenManager::ClearMovieState(int iUnknown) {
    FUN_00458cc0(iUnknown);
    FUN_004596c0();
    m_bMoviePlaying = false;
    m_iState = 3;
}
