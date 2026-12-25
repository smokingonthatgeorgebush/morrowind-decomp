// WorldControllerRenderTarget: drawing the fog of war of the map.
#include <game/game.h>
#include <game/render_target.h>
#include <game/screen_polygon.h>
#include <game/world_controller.h>
#include <ni/NiRenderer.h>

extern const NiColor g_kPaletteBlack;              // 0x007de804

// The next functions of NiRenderer.
struct BackgroundRenderer : public NiRenderer {
    virtual void VirtualSlot6C();
    virtual void GetBackgroundColor(NiColor& kColor);   // 0x70
};

// What WorldController::m_pMapController starts with.
class ToggleGroup {
public:
    void SaveAndEnableAll();                       // 0x00421450
    void RestoreAll();                             // 0x004214b0
};

// Out of line in the original too.
struct ScreenPolygonList {
    void AddFirstEmpty(const ScreenPolygonPointer& spPolygon);   // 0x00430fb0
};

static inline void AddScreenPolygon(NiCamera* pCamera, ScreenPolygon* pPolygon) {
    ((ScreenPolygonList*)&((DrawingCamera*)pCamera)->m_kScreenPolygons)->AddFirstEmpty(pPolygon);
}

static inline void UnlockMovie() {
    if (g_pGame->m_pLoadScreenManager) g_pGame->m_pLoadScreenManager->UnlockMovie();
}

#define CAMERA ((DrawingCamera*)(NiCamera*)m_kCameraData.GetCamera())

// A place is a sixteenth of the texture.
//
// NOT MATCHING YET (0x0042fa50): 518 bytes against 514. The original releases
// the temporary for the added polygon with a call, ours inline, and it stores
// fSize before it reads m_pScreenPolygon, not after. Tried: helpers for the
// camera, polygon and movie lock, and every mix of forms for the four corners.
void WorldControllerRenderTarget::DrawFogSquare(RenderedTexturePointer spTexture, short sX, short sY, float fSize) {
    if (g_pGame->m_pLoadScreenManager) g_pGame->m_pLoadScreenManager->LockMovie();
    m_spRenderer->SetRenderTarget((RenderedTexture*)spTexture);
    ScreenPolygon* pSquare = (ScreenPolygon*)m_pScreenPolygon;
    AddScreenPolygon(m_kCameraData.GetCamera(), pSquare);

    NiPoint3 kCorner;
    fSize *= 1.0f / 16.0f;
    float fHalf = fSize * 0.5f;
    NiPoint3* pVertices = ((ScreenPolygon*)m_pScreenPolygon)->m_pVertices;
    float fX = sX * (1.0f / 16.0f) - fHalf;
    float fY = sY * (1.0f / 16.0f) - fHalf;
    pVertices[0] = NiPoint3(fX, fY, 0.5f);
    pVertices[1] = NiPoint3(fX + fSize, fY, 0.5f);
    pVertices[2] = NiPoint3(fX + fSize, fY + fSize, 0.5f);
    kCorner = NiPoint3(fX, fY + fSize, 0.5f);
    pVertices[3] = kCorner;

    CAMERA->Click(false);
    ScreenPolygon* pDrawn = (ScreenPolygon*)m_pScreenPolygon;
    CAMERA->RemoveScreenPolygon(pDrawn);
    m_spRenderer->SetRenderTarget(0);
    UnlockMovie();
}

void WorldControllerRenderTarget::DrawFogOfWar(RenderedTexturePointer spTexture, const unsigned int* puiSeen,
    bool bSmallSquares) {   // 0x0042fc60
    if (g_pGame->m_pLoadScreenManager) g_pGame->m_pLoadScreenManager->LockMovie();
    m_spRenderer->SetRenderTarget((RenderedTexture*)spTexture);
    NiColor kOldBackground;
    ((BackgroundRenderer*)(NiRenderer*)m_spRenderer)->GetBackgroundColor(kOldBackground);
    m_spRenderer->SetBackgroundColor(g_kPaletteBlack);
    CAMERA->Clear(DrawingCamera::CLEAR_ALL);
    ((ToggleGroup*)g_pWorldController->m_pMapController)->SaveAndEnableAll();

    float fSize = 5.0f;
    if (bSmallSquares) fSize = 3.0f;
    if (puiSeen) {
        for (unsigned short usX = 0; usX < 16; usX++) {
            for (unsigned short usY = 0; usY < 16; usY++) {
                int iBit = usX + usY * 16;
                int iWord = iBit / 32;
                if (puiSeen[iWord] & (1 << (iBit - iWord * 32))) DrawFogSquare(spTexture, usX, usY, fSize);
            }
        }
    }

    ((ToggleGroup*)g_pWorldController->m_pMapController)->RestoreAll();
    m_spRenderer->SetBackgroundColor(kOldBackground);
    m_spRenderer->SetRenderTarget(0);
    if (g_pGame->m_pLoadScreenManager) g_pGame->m_pLoadScreenManager->UnlockMovie();
}
