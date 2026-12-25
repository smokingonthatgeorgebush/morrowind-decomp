// LoadScreenManager::ShowSplash: puts a picture over the whole screen.
#include <windows.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/load_screen_manager.h>
#include <game/screen_polygon.h>
#include <game/world_controller.h>

extern const NiPoint3 g_kPaletteWhite;                     // 0x007de818

// 1 if the file is there, with the path it was found at in pcFound.
int ResolveAssetPath(const char* pcPath, char* pcFound);   // 0x0047a960

#define SPLASH_CAMERA \
    ((DrawingCamera*)(NiCamera*)g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera())

// NOT MATCHING YET (0x00458dd0): 1647 bytes against 1610. The code is the
// same up to the z-buffer property, but EBX and EDI are swapped; there the
// original calls SetFlag and SetProperty, which ours inlines, so it had less
// inline budget left. Tried: getters and setters at every step, the array
// insert as one or two functions, by reference and by value.
//
// The last two arguments are never read. Without a path the screen goes black.
void LoadScreenManager::ShowSplash(const char* pcPath, bool bUnknown2, bool bUnknown3) {
    if (g_pDataHandler && g_pDataHandler->m_bUnknownB4DD) return;
    StopMovie(true);
    m_bSplashAfterMovie = false;
    if (m_iState == LOAD_SCREEN_SPLASH) {
        SetSplashImage(pcPath);
        return;
    }
    if (pcPath && *pcPath) {
        if (!m_spSplash) {
            m_iState = LOAD_SCREEN_SPLASH;
            m_spSplash = 0;
            NiPoint3 akVertices[4];
            TexturePoint akTexture[4];
            PackedColor akColors[4];
            akVertices[0].x = 0.0f;
            akVertices[0].y = 0.0f;
            akVertices[0].z = 0.5f;
            akVertices[1].x = 1.0f;
            akVertices[1].y = 0.0f;
            akVertices[1].z = 0.5f;
            akVertices[2].x = 1.0f;
            akVertices[2].y = 1.0f;
            akVertices[2].z = 0.5f;
            akVertices[3].x = 0.0f;
            akVertices[3].y = 1.0f;
            akVertices[3].z = 0.5f;
            akTexture[0].m_fU = 0.0f;
            akTexture[0].m_fV = 1.0f;
            akTexture[1].m_fU = 1.0f;
            akTexture[1].m_fV = 1.0f;
            akTexture[2].m_fU = 1.0f;
            akTexture[2].m_fV = 0.0f;
            akTexture[3].m_fU = 0.0f;
            akTexture[3].m_fV = 0.0f;
            PackedColor kWhite(1.0f, 1.0f, 1.0f, 1.0f);
            akColors[0] = kWhite;
            akColors[1] = kWhite;
            akColors[2] = kWhite;
            akColors[3] = kWhite;
            m_spSplash = new ScreenPolygon(4, akVertices, akTexture, akColors);
            {
                NiPointer<MaterialProperty> spMaterial = new MaterialProperty;
                spMaterial->SetEmittance(g_kPaletteWhite);
                spMaterial->SetAlpha(1.0f);
                m_spSplash->SetProperty(spMaterial);
                spMaterial = 0;
                AlphaProperty* pAlpha = new AlphaProperty;
                pAlpha->SetBlending(false);
                m_spSplash->SetProperty(pAlpha);
            }
            char acFound[MAX_PATH];
            if (ResolveAssetPath(pcPath, acFound)) {
                TextureFormatPreferences kPreferences = { 1, 0, 0 };
                TexturingProperty* pTexturing = new TexturingProperty;
                m_spSplash->SetProperty(pTexturing);
                Texture* pTexture = CreateSourceTexture(acFound, &kPreferences);
                if (pTexture) {
                    pTexturing->SetBaseTexture(pTexture);
                } else {
                    m_iState = LOAD_SCREEN_BLACK;
                    m_spSplash = 0;
                    return;
                }
            } else {
                ReportWarning("Splash screen image %s not found.", pcPath);
            }
            NiPointer<ZBufferProperty> spZBuffer = new ZBufferProperty;
            spZBuffer->SetTesting(true);
            spZBuffer->SetWriting(false);
            m_spSplash->SetProperty(spZBuffer);
            spZBuffer = 0;
        }
        if (g_pWorldController && &g_pWorldController->m_kSplashscreenCamera.m_kCameraData &&
            (NiCamera*)g_pWorldController->m_kSplashscreenCamera.m_kCameraData.GetCamera() && m_spSplash) {
            SPLASH_CAMERA->m_kScreenPolygons.AddFirstEmpty(m_spSplash);
        }
    } else {
        m_iState = LOAD_SCREEN_BLACK;
        m_spSplash = 0;
    }
}
