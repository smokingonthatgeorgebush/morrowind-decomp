// TES3::WorldControllerRenderTarget: a camera that draws into a texture (MWSE
// layout). There are two in the world controller: the picture of the player in
// the inventory menu (+0x1A8) and the map (+0x22C).
#ifndef GAME_RENDER_TARGET_H
#define GAME_RENDER_TARGET_H

#include <game/d3d8_view.h>
#include <game/iterated_list.h>
#include <game/render_properties.h>
#include <game/texture.h>
#include <game/world_controller.h>
#include <mw/common.h>

// Passed by value to the functions that draw the fog of war.
struct RenderedTexturePointer : public NiPointer<RenderedTexture> {
    RenderedTexturePointer(RenderedTexture* pTexture) : NiPointer<RenderedTexture>(pTexture) {}
    RenderedTexturePointer(const RenderedTexturePointer& spOther);   // 0x0049bc80 (folded)
};

class WorldControllerRenderTarget : public WorldControllerRenderCamera {
public:
    // Copies a texture to memory; null for this target's own. MWSE names.
    D3DLockedRect* LockRenderTarget(NiPointer<RenderedTexture> spTexture);            // 0x0042f3f0
    void UnlockRenderTarget(D3DLockedRect* pLocked, bool bWriteBack);                 // 0x0042f620
    unsigned char GetFogOfWarPixel(NiPointer<RenderedTexture> spTexture, float fX, float fY);   // 0x0042fe20
    // Working names from here on. Clears a fog texture and draws a white square
    // for every bit that is set in puiSeen, a map of 16 by 16 places.
    void DrawFogOfWar(RenderedTexturePointer spTexture, const unsigned int* puiSeen, bool bSmallSquares);   // 0x0042fc60
    // fSize is in places; the square is centred on its place.
    void DrawFogSquare(RenderedTexturePointer spTexture, short sX, short sY, float fSize);   // 0x0042fa50
    // Reads the picture back into m_spReadbackTexture.
    void UpdateReadback(bool bSkip);                                                  // 0x0042f6f0
    void CopyToReadback(D3DLockedRect* pLocked);                                      // 0x0042f830
    NiPointer<RenderedTexture> CreateFogTexture();                                    // 0x0042f9d0

    // The inventory picture is also drawn with a different alpha for every body
    // part, so that the pixel under the mouse tells which part it is.
    void InitPicking();                                                               // 0x0042ff50
    void BeginPicking();                                                              // 0x00430130
    void EndPicking();                                                                // 0x00430540
    void SetPickAlpha(NiAVObject* pObject, float fAlpha);                             // 0x00430220
    void RestoreProperties(NiAVObject* pObject);                                      // 0x00430640
    short GetPickedPart(float fY, float fX);                                          // 0x00430890

    NiPointer<RenderedTexture> m_spRenderedTexture;  // +0x2C
    NiPointer<SourceTexture> m_spReadbackTexture;    // +0x30
    NiPointer<RenderedTexture> GetRenderedTexture(); // 0x0042eb10 (folded)
    int m_iUnknown34;                                // +0x34
    unsigned int m_uiRendererWidth;                  // +0x38
    unsigned int m_uiRendererHeight;                 // +0x3C
    int m_iWidth;                                    // +0x40
    int m_iHeight;                                   // +0x44
    int m_iUnknown48;                                // +0x48
    NiPointer<ZBufferProperty> m_spZBuffer;          // +0x4C
    Direct3DSurface* m_pMemorySurface;               // +0x50: set while locked
    Direct3DSurface* m_pTextureSurface;              // +0x54
    int m_aiUnknown58[4];                            // +0x58
    void* m_pScreenPolygon;                          // +0x68
    bool m_bPickingReady;                            // +0x6C
    unsigned char* m_pucPickPixels;                  // +0x70
    IteratedList* m_pSavedMaterials;                 // +0x74: what the parts have otherwise
    IteratedList* m_pSavedAlphas;                    // +0x78
    NiPointer<AlphaProperty> m_spPickAlpha;          // +0x7C
    NiPointer<VertexColorProperty> m_spPickVertexColor;   // +0x80
};
MW_ASSERT_OFFSET(WorldControllerRenderTarget, m_spRenderedTexture, 0x2C);
MW_ASSERT_SIZE(WorldControllerRenderTarget, 0x84);

#endif // GAME_RENDER_TARGET_H
