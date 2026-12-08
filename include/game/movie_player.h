// The Bink movie player. Working names throughout.
#ifndef GAME_MOVIE_PLAYER_H
#define GAME_MOVIE_PLAYER_H

#include <mw/common.h>

enum {
    MOVIE_READY = 1,
    MOVIE_PLAYING = 2,
    MOVIE_PAUSED = 3,
    MOVIE_FINISHED = 5
};

class MoviePlayer {
public:
    virtual ~MoviePlayer();            // 0x00: 0x00424c30 deletes
    virtual void VirtualSlot04();      // 0x04
    virtual void SetupSound();         // 0x08: 0x00424cb0
    virtual void VirtualSlot0C();      // 0x0C
    virtual void TogglePause();        // 0x10: 0x00424fb0

    char m_pad04[0x4C - 0x04];
    int m_iState;                      // +0x4C: MOVIE_*
    void* m_hBink;                     // +0x50
};
MW_ASSERT_OFFSET(MoviePlayer, m_iState, 0x4C);

#endif // GAME_MOVIE_PLAYER_H
