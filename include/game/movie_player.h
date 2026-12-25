// The Bink movie player. Working names throughout.
#ifndef GAME_MOVIE_PLAYER_H
#define GAME_MOVIE_PLAYER_H

#include <mw/common.h>
#include <game/critical_section.h>

enum {
    MOVIE_READY = 1,
    MOVIE_PLAYING = 2,
    MOVIE_PAUSED = 3,
    MOVIE_FINISHED = 5
};

// Slots after MWSE's CutscenePlayer.
class MoviePlayer {
public:
    MoviePlayer();                     // 0x00424c00
    virtual ~MoviePlayer();            // 0x00: 0x00424c30 deletes
    virtual bool DecodeFrame(bool bDraw, bool bUnknown2);   // 0x04
    virtual void SetupSound();         // 0x08: 0x00424cb0
    virtual void Open(const char* pcName, bool bCanSkip, bool bUnknown2, bool bUnknown3, bool bUnknown4);   // 0x0C
    virtual void TogglePause();        // 0x10: 0x00424fb0
    virtual void Close(bool bUnknown); // 0x14

    int GetState();                    // 0x006b6e20 (folded): m_iState

    CriticalSection m_kCriticalSection;   // +0x04
    CriticalSection m_kCriticalSection2;  // +0x28
    int m_iState;                      // +0x4C: MOVIE_*
    void* m_hBink;                     // +0x50
    char m_pad54[0xA4 - 0x54];
};
MW_ASSERT_OFFSET(MoviePlayer, m_iState, 0x4C);
MW_ASSERT_SIZE(MoviePlayer, 0xA4);

#endif // GAME_MOVIE_PLAYER_H
