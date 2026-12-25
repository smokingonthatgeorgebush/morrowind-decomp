// LoadScreenManager: starting, drawing and ending splash screens and movies.
// The functions these call are in splash_screens.cpp and
// splash_screen_show.cpp.
#include <windows.h>
#include <game/load_screen_manager.h>
#include <game/screen_polygon.h>
#include <game/world_controller.h>
#include <ni/NiRenderer.h>

// Decodes the movie's frames until it ends.
unsigned long __stdcall PlayMovieThread(MoviePlayer* pMovie);   // 0x004244a0

static inline HANDLE StartMovieThread(MoviePlayer* pMovie) {
    DWORD uiThreadID;
    return CreateThread(0, 0, (LPTHREAD_START_ROUTINE)PlayMovieThread, pMovie, 0, &uiThreadID);
}

LoadScreenManager::LoadScreenManager() {   // 0x004586c0
    m_pMovie = 0;
    m_bSplashHidden = false;
    m_pMovie = new MoviePlayer;
    m_pMovie->SetupSound();
    m_iState = LOAD_SCREEN_NONE;
    m_bMovieThread = false;
    m_uiLockDepth = 0;
    m_uiFirstKindCount = 0;
    m_uiSecondKindCount = 0;
    m_aSplashScreens = 0;
    m_iLastKind = SPLASH_KIND_FLAG_FIRST;
    ListSplashScreens();
    m_uiLastFirstKind = m_uiFirstKindCount + 1;
    m_bSplashAfterMovie = false;
    m_uiLastSecondKind = m_uiSecondKindCount + 1;
}

LoadScreenManager::~LoadScreenManager() {   // 0x00458770
    if (m_aSplashScreens) delete[] m_aSplashScreens;
    if (m_pMovie) delete m_pMovie;
}

// The colour of the whole screen while nothing is drawn.
extern const NiColor g_kPaletteBlack;                      // 0x007de804

// The camera the splash screens and movies are drawn with.
#define SPLASH_CAMERA \
    ((DrawingCamera*)(NiCamera*)g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera())

void LoadScreenManager::Open(const char* pcName, bool bCanSkip, bool bUnknown2, bool bUseThread, bool bSplashAfter,
    bool bUnknown5, bool bUnknown6) {   // 0x004587e0
    CloseSplash();
    SPLASH_CAMERA->Clear(DrawingCamera::CLEAR_ALL);
    m_bSplashAfterMovie = false;
    if (m_pMovie) m_pMovie->Open(pcName, bCanSkip, bUnknown2, bUnknown5, bUnknown6);
    if (IsMoviePlaying()) {
        m_bSplashAfterMovie = bSplashAfter;
        m_iState = LOAD_SCREEN_MOVIE;
        if (bUseThread && !m_bMovieThread) {
            m_bMovieThread = true;
            HANDLE hThread = StartMovieThread(m_pMovie);
            SetThreadPriority(hThread, THREAD_PRIORITY_NORMAL);
            CloseHandle(hThread);
        }
    } else {
        m_iState = LOAD_SCREEN_BLACK;
    }
}

void LoadScreenManager::ClearMovieState(bool bUnknown) {   // 0x004599e0
    StopMovie(bUnknown);
    CloseSplash();
    m_bSplashAfterMovie = false;
    m_iState = LOAD_SCREEN_NONE;
}

static inline void ClearCamera(NiCamera* pCamera) {
    ((DrawingCamera*)pCamera)->Clear(DrawingCamera::CLEAR_ALL);
}

static inline void ClickCamera(NiCamera* pCamera) {
    ((DrawingCamera*)pCamera)->Click(false);
}

static inline NiRenderer* GetRenderer() {
    return g_pWorldController->m_pRenderer;
}

// Must not come first in this file: VC6 then gives it two exits instead of one
// (docs/vc6-idioms.md).
bool LoadScreenManager::Render(bool bDraw, bool bUnknown2, bool bDrawMenus) {   // 0x00458910
    bool bDecoded = false;
    if (!g_pWorldController || !g_pWorldController->m_pRenderer) return false;
    switch (m_iState) {
    case LOAD_SCREEN_BLACK:
        g_pWorldController->m_pRenderer->SetBackgroundColor(g_kPaletteBlack);
        ClearCamera(g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera());
        if (bDraw) {
            ClickCamera(g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera());
            if (bDrawMenus) ClickCamera(g_pWorldController->m_kMenuCamera.m_kCameraData.GetCamera());
            GetRenderer()->SwapBuffers();
        }
        break;
    case LOAD_SCREEN_MOVIE: {
        MSG kMessage;
        while (PeekMessageA(&kMessage, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&kMessage);
            DispatchMessageA(&kMessage);
        }
        if (m_pMovie) bDecoded = m_pMovie->DecodeFrame(bDraw, bUnknown2);
        if (!IsMoviePlaying()) StopMovie(false);
        break;
    }
    case LOAD_SCREEN_SPLASH:
        if (!m_bSplashHidden) {
            ClearCamera(g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera());
            if (bDraw) {
                ClickCamera(g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera());
                if (bDrawMenus) ClickCamera(g_pWorldController->m_kMenuCamera.m_kCameraData.GetCamera());
                GetRenderer()->SwapBuffers();
            }
        }
        break;
    }
    if (!IsMoviePlaying()) {
        m_bMovieThread = false;
        if (m_bSplashAfterMovie) {
            m_bSplashAfterMovie = false;
            char acPath[MAX_PATH];
            PickSplash(acPath, SPLASH_KIND_FLAG_ANY);
            ShowSplash(acPath, true, true);
            Render(true, true, true);
        }
    }
    return bDecoded;
}
