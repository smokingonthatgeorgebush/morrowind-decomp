// LoadScreenManager: the list of splash screen pictures, choosing one, and the
// steps the load screen is made of.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <game/debug.h>
#include <game/load_screen_manager.h>
#include <game/screen_polygon.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiRenderer.h>

// The colour of the whole screen while nothing is drawn.
extern const NiColor g_kPaletteBlack;                      // 0x007de804

static inline bool HasCamera(WorldControllerRenderCamera& kCamera) {
    return &kCamera.m_kCameraData && (NiCamera*)kCamera.m_kCameraData.GetCamera();
}

void LoadScreenManager::StopMovie(bool bUnknown) {   // 0x00458cc0
    if (m_iState != LOAD_SCREEN_MOVIE) return;
    m_iState = m_bSplashAfterMovie ? LOAD_SCREEN_BLACK : LOAD_SCREEN_NONE;
    if (m_pMovie) m_pMovie->Close(bUnknown);
    if (!IsMoviePlaying()) m_bMovieThread = false;
    if (g_pWorldController && &g_pWorldController->m_kWorldCamera.m_kCameraData &&
        (NiCamera*)g_pWorldController->m_kWorldCamera.m_kCameraData.GetCamera()) {
        g_pWorldController->m_pRenderer->SetBackgroundColor(g_kPaletteBlack);
    }
}

void LoadScreenManager::LockMovie() {   // 0x00458d70
    if (m_uiLockDepth) {
        m_uiLockDepth++;
        return;
    }
    m_uiLockDepth = 1;
    if (m_pMovie) m_pMovie->m_kCriticalSection.Enter("na");
}

void LoadScreenManager::UnlockMovie() {   // 0x00458da0
    if (m_uiLockDepth <= 0) {
        ReportWarning("Your MoviePlayer Critical Sections Are Screwed.");
        return;
    }
    m_uiLockDepth--;
    if (m_uiLockDepth == 0 && m_pMovie) m_pMovie->m_kCriticalSection.Leave();
}

// Every movie and picture is drawn with this camera.
#define SPLASH_CAMERA \
    ((DrawingCamera*)(NiCamera*)g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera())

void LoadScreenManager::CloseSplash() {   // 0x004596c0
    if (m_iState != LOAD_SCREEN_SPLASH) return;
    if (g_pWorldController && HasCamera(g_pWorldController->m_kSplashscreenCamera) && m_spSplash) {
        SPLASH_CAMERA->RemoveScreenPolygon(m_spSplash);
        SPLASH_CAMERA->Clear(DrawingCamera::CLEAR_ALL);
    }
    m_spSplash = 0;
    m_iState = LOAD_SCREEN_NONE;
    m_uiLastFirstKind = m_uiFirstKindCount + 1;
    m_uiLastSecondKind = m_uiSecondKindCount + 1;
}

// 1 if the file is there, with the path it was found at in pcFound.
int ResolveAssetPath(const char* pcPath, char* pcFound);   // 0x0047a960

void LoadScreenManager::SetSplashImage(const char* pcPath) {   // 0x00459420
    if (!pcPath || !*pcPath) return;
    LockMovie();
    if (m_iState != LOAD_SCREEN_SPLASH) {
        ShowSplash(pcPath, true, true);
        UnlockMovie();
        return;
    }
    char acFound[MAX_PATH];
    if (ResolveAssetPath(pcPath, acFound)) {
        TextureFormatPreferences kPreferences = { 1, 0, 0 };
        TexturingProperty* pTexturing = new TexturingProperty;
        m_spSplash->m_spPropertyState->SetProperty(pTexturing);
        Texture* pTexture = CreateSourceTexture(acFound, &kPreferences);
        if (pTexture) {
            pTexturing->SetBaseTexture(pTexture);
        } else {
            DebugTrace("Could not find splashscreen %s", pcPath);
        }
    } else {
        ReportWarning("Splash screen image %s not found.", pcPath);
    }
    UnlockMovie();
}

void LoadScreenManager::PickSplash(char* pcPath, int iKinds) {   // 0x00459830
    if (!pcPath) return;
    if (!m_uiFirstKindCount && !m_uiSecondKindCount) {
        *pcPath = 0;
        return;
    }
    unsigned int uiPick = 0;
    bool bFound = false;
    unsigned int uiCount = m_uiFirstKindCount + m_uiSecondKindCount;
    time_t lTime = time(0);
    if (uiCount <= 1) {
        *pcPath = 0;
        return;
    }
    do {
        switch (m_iLastKind) {
        case SPLASH_KIND_FLAG_FIRST:
            m_iLastKind = SPLASH_KIND_FLAG_SECOND;
            if (m_uiSecondKindCount > 1 && (iKinds & SPLASH_KIND_FLAG_SECOND)) {
                unsigned int uiTries = 0;
                for (;;) {
                    uiPick = (unsigned int)(TES3_Rand(0) * lTime) % uiCount;
                    bFound = false;
                    if ((1 << m_aSplashScreens[uiPick].m_ucKind) == SPLASH_KIND_FLAG_SECOND) bFound = true;
                    uiTries++;
                    if (bFound && uiPick != m_uiLastSecondKind) break;
                    if (uiTries > uiCount * 2) {
                        uiPick = (m_uiLastSecondKind + 1) % uiCount;
                        bFound = true;
                        break;
                    }
                }
                m_uiLastSecondKind = uiPick;
            }
            break;
        case SPLASH_KIND_FLAG_SECOND:
            m_iLastKind = SPLASH_KIND_FLAG_FIRST;
            if (m_uiFirstKindCount > 1 && (iKinds & SPLASH_KIND_FLAG_FIRST)) {
                unsigned int uiTries = 0;
                for (;;) {
                    uiPick = (unsigned int)(TES3_Rand(0) * lTime) % uiCount;
                    bFound = false;
                    if ((1 << m_aSplashScreens[uiPick].m_ucKind) == SPLASH_KIND_FLAG_FIRST) bFound = true;
                    uiTries++;
                    if (bFound && uiPick != m_uiLastFirstKind) break;
                    if (uiTries > uiCount * 2) {
                        uiPick = (m_uiLastFirstKind + 1) % uiCount;
                        bFound = true;
                        break;
                    }
                }
                m_uiLastFirstKind = uiPick;
            }
            break;
        }
    } while (!bFound);
    sprintf(pcPath, "Data Files/Splash/%s", m_aSplashScreens[uiPick].m_acFile);
}

// The first two loops count, the other two fill the list.
void LoadScreenManager::ListSplashScreens() {   // 0x00459a10
    m_uiFirstKindCount = 0;
    m_uiSecondKindCount = 0;

    WIN32_FIND_DATAA kFile;
    HANDLE hFind = FindFirstFileA("Data Files/Splash/*.tga", &kFile);
    if (hFind != INVALID_HANDLE_VALUE) {
        m_uiFirstKindCount++;
        while (FindNextFileA(hFind, &kFile)) m_uiFirstKindCount++;
        FindClose(hFind);
    }
    hFind = FindFirstFileA("Data Files/Splash/*.tga", &kFile);
    if (hFind != INVALID_HANDLE_VALUE) {
        m_uiSecondKindCount++;
        while (FindNextFileA(hFind, &kFile)) m_uiSecondKindCount++;
        FindClose(hFind);
    }

    m_aSplashScreens = new SplashScreen[m_uiFirstKindCount + m_uiSecondKindCount];
    int i = 0;
    hFind = FindFirstFileA("Data Files/Splash/*.tga", &kFile);
    if (hFind != INVALID_HANDLE_VALUE) {
        strcpy(m_aSplashScreens[i].m_acFile, kFile.cFileName);
        m_aSplashScreens[i].m_ucKind = SplashScreen::KIND_FIRST;
        i++;
        while (FindNextFileA(hFind, &kFile)) {
            strcpy(m_aSplashScreens[i].m_acFile, kFile.cFileName);
            m_aSplashScreens[i].m_ucKind = SplashScreen::KIND_FIRST;
            i++;
        }
        FindClose(hFind);
    }
    hFind = FindFirstFileA("Data Files/Splash/*.tga", &kFile);
    if (hFind != INVALID_HANDLE_VALUE) {
        strcpy(m_aSplashScreens[i].m_acFile, kFile.cFileName);
        m_aSplashScreens[i].m_ucKind = SplashScreen::KIND_SECOND;
        i++;
        while (FindNextFileA(hFind, &kFile)) {
            strcpy(m_aSplashScreens[i].m_acFile, kFile.cFileName);
            m_aSplashScreens[i].m_ucKind = SplashScreen::KIND_SECOND;
            i++;
        }
        FindClose(hFind);
    }
}
