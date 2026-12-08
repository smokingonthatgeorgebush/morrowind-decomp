// The Bink movie player's sound setup and pause. Working names.
#include <game/movie_player.h>

extern "C" {
__declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned long ulParam);
__declspec(dllimport) int __stdcall BinkSetSoundSystem(void* (__stdcall* pfnOpen)(unsigned long), unsigned long ulParam);
__declspec(dllimport) int __stdcall BinkPause(void* hBink, int iPause);
}

void MoviePlayer::SetupSound() {
    BinkSetSoundSystem(BinkOpenDirectSound, 0);
    m_iState = MOVIE_READY;
}

void MoviePlayer::TogglePause() {
    if (m_iState == MOVIE_FINISHED) return;
    if (m_iState == MOVIE_PLAYING) {
        BinkPause(m_hBink, 1);
        m_iState = MOVIE_PAUSED;
    } else if (m_iState == MOVIE_PAUSED) {
        BinkPause(m_hBink, 0);
        m_iState = MOVIE_PLAYING;
    }
}
