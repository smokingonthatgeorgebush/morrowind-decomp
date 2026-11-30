// The loading screen and the intro movies it plays.
#ifndef GAME_LOAD_SCREEN_MANAGER_H
#define GAME_LOAD_SCREEN_MANAGER_H

#include <mw/common.h>

class LoadScreenManager {
public:
    void FUN_00458cc0(int iUnknown);
    void FUN_004596c0();
    void ClearMovieState(int iUnknown);   // 0x004599e0

    int m_iState;                         // +0x00
    char m_pad04[0x28 - 4];
    bool m_bMoviePlaying;                 // +0x28
};
MW_ASSERT_OFFSET(LoadScreenManager, m_bMoviePlaying, 0x28);

#endif // GAME_LOAD_SCREEN_MANAGER_H
