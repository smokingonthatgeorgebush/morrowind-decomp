// TES3::LoadScreenManager: the splash screens shown while loading, and the
// movies. Working names unless marked as MWSE's.
#ifndef GAME_LOAD_SCREEN_MANAGER_H
#define GAME_LOAD_SCREEN_MANAGER_H

#include <mw/common.h>
#include <ni/NiRefObject.h>
#include <game/debug.h>
#include <game/movie_player.h>

class ScreenPolygon;

// A picture in Data Files/Splash (MWSE LoadScreenManager::Path).
struct SplashScreen {
    // Both kinds are looked for as *.tga in this build, so every picture is in
    // the list twice.
    enum Kind { KIND_FIRST = 0, KIND_SECOND = 1 };

    char m_acFile[48];                       // +0x00
    unsigned char m_ucKind;                  // +0x30
};
MW_ASSERT_SIZE(SplashScreen, 0x31);

enum LoadScreenState {
    LOAD_SCREEN_BLACK = 0,
    LOAD_SCREEN_MOVIE = 1,
    LOAD_SCREEN_SPLASH = 2,
    LOAD_SCREEN_NONE = 3
};

// For PickSplash and m_iLastKind: 1 << SplashScreen::Kind.
enum SplashKindFlag {
    SPLASH_KIND_FLAG_FIRST = 1,
    SPLASH_KIND_FLAG_SECOND = 2,
    SPLASH_KIND_FLAG_ANY = 3
};

class LoadScreenManager {
public:
    LoadScreenManager();                     // 0x004586c0
    ~LoadScreenManager();                    // 0x00458770

    // Plays a movie from Data Files/Video; a black screen if it does not open.
    // bUseThread decodes it on a thread of its own, and bSplashAfter shows a
    // splash screen when it ends. MWSE name.
    void Open(const char* pcName, bool bCanSkip, bool bUnknown2, bool bUseThread, bool bSplashAfter, bool bUnknown5,
              bool bUnknown6);               // 0x004587e0
    // Draws the splash screen or the next frame of the movie. True if a movie
    // frame was decoded. MWSE name.
    bool Render(bool bDraw, bool bUnknown2, bool bDrawMenus);   // 0x00458910
    void ClearMovieState(bool bUnknown);     // 0x004599e0 (MWSE name)
    void StopMovie(bool bUnknown);           // 0x00458cc0
    bool IsBusy();                           // 0x00459c70: always false in this build
    // Sets the movie's field +0x88.
    void SetMovieUnknown(int iValue);        // 0x0050fc70
    bool IsMoviePlaying() {                  // 0x0050fc90 out of line; also true while paused
        return m_pMovie && (m_pMovie->GetState() == MOVIE_PLAYING || m_pMovie->GetState() == MOVIE_PAUSED);
    }

    // Finds the pictures there are.
    void ListSplashScreens();                // 0x00459a10
    // The path of a random picture, not the one shown last. "" if there are not
    // at least two. The kinds in iKinds (SPLASH_KIND_FLAG_*) take turns.
    void PickSplash(char* pcPath, int iKinds);   // 0x00459830
    void ShowSplash(const char* pcPath, bool bUnknown2, bool bUnknown3);   // 0x00458dd0
    // Changes the picture of the splash screen that is showing, or shows one.
    void SetSplashImage(const char* pcPath);     // 0x00459420
    void CloseSplash();                      // 0x004596c0

    // The movie's critical section, entered once however often it is locked.
    void LockMovie() {                       // 0x00458d70 out of line
        if (m_uiLockDepth) {
            m_uiLockDepth++;
            return;
        }
        m_uiLockDepth = 1;
        if (m_pMovie) m_pMovie->m_kCriticalSection.Enter("na");
    }
    void UnlockMovie() {                     // 0x00458da0 out of line
        if (m_uiLockDepth <= 0) {
            ReportWarning("Your MoviePlayer Critical Sections Are Screwed.");
            return;
        }
        m_uiLockDepth--;
        if (m_uiLockDepth == 0 && m_pMovie) m_pMovie->m_kCriticalSection.Leave();
    }

    int m_iState;                            // +0x00: LOAD_SCREEN_*
    MoviePlayer* m_pMovie;                   // +0x04
    bool m_bMovieThread;                     // +0x08: one is decoding the movie
    unsigned int m_uiLockDepth;              // +0x0C
    NiPointer<ScreenPolygon> m_spSplash;     // +0x10: the splash screen, while it shows
    unsigned int m_uiFirstKindCount;         // +0x14: in m_aSplashScreens
    unsigned int m_uiSecondKindCount;        // +0x18
    unsigned int m_uiLastFirstKind;          // +0x1C: the ones shown last; past the end for none
    unsigned int m_uiLastSecondKind;         // +0x20
    int m_iLastKind;                         // +0x24: SPLASH_KIND_FLAG_*, the other one is next
    bool m_bSplashAfterMovie;                // +0x28
    bool m_bSplashHidden;                    // +0x29: Render does not draw it
    SplashScreen* m_aSplashScreens;          // +0x2C
};
MW_ASSERT_OFFSET(LoadScreenManager, m_bSplashAfterMovie, 0x28);
MW_ASSERT_SIZE(LoadScreenManager, 0x30);

#endif // GAME_LOAD_SCREEN_MANAGER_H
