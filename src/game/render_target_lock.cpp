// WorldControllerRenderTarget: copying a texture to memory and back.
#include <game/debug.h>
#include <game/node_cast.h>
#include <game/render_target.h>
#include <ni/NiClasses.h>
#include <ni/NiRenderer.h>

void WorldControllerRenderTarget::UnlockRenderTarget(D3DLockedRect* pLocked, bool bWriteBack) {   // 0x0042f620
    NiRenderer* pRenderer = m_spRenderer;
    Direct3DDevice* pDevice =
        ((DX8RendererView*)(pRenderer ? (IsKindOf(pRenderer, &NiDX8Renderer::m_RTTI) ? pRenderer : 0) : 0))->m_pDevice;
    if (m_pMemorySurface) {
        if (m_pMemorySurface->UnlockRect()) DebugTrace("OffscreenSceneGraph error: Could not unlock local rect");
        if (bWriteBack) {
            if (pDevice->CopyRects(m_pMemorySurface, 0, 0, m_pTextureSurface, 0)) {
                DebugTrace("OffscreenSceneGraph error: Could not copy to texture memory");
            }
        }
        if (m_pMemorySurface->Release()) DebugTrace("OffscreenSceneGraph error: local surface was released but not freed!");
    }
    m_pMemorySurface = 0;
    m_pTextureSurface->Release();
    delete pLocked;
}

// NiPointer's assignment from another NiPointer, which ni/NiRefObject.h does not
// declare. It reads the pointer from the other one each time.
template <class T> static inline void Assign(NiPointer<T>& spTarget, const NiPointer<T>& spSource) {
    if (spTarget.m_pObject != spSource.m_pObject) {
        if (spTarget.m_pObject) spTarget.m_pObject->DecRefCount();
        spTarget.m_pObject = spSource.m_pObject;
        if (spTarget.m_pObject) spTarget.m_pObject->IncRefCount();
    }
}

// Must not come first in this file: VC6 then gives it several exits instead of
// one (docs/vc6-idioms.md).
D3DLockedRect* WorldControllerRenderTarget::LockRenderTarget(NiPointer<RenderedTexture> spTexture) {   // 0x0042f3f0
    if (!spTexture) Assign(spTexture, m_spRenderedTexture);
    unsigned int uiWidth = spTexture->GetWidth();
    unsigned int uiHeight = spTexture->GetHeight();
    NiRenderer* pRenderer = m_spRenderer;
    Direct3DDevice* pDevice =
        ((DX8RendererView*)(pRenderer ? (IsKindOf(pRenderer, &NiDX8Renderer::m_RTTI) ? pRenderer : 0) : 0))->m_pDevice;

    TextureRendererData* pData = spTexture->GetRendererData();
    if (!pData) {
        DebugTrace("OffscreenSceneGraph error: OffscreenImage has no RendererData");
        return 0;
    }
    TextureRendererData* pRenderedData = pData->AsRenderedTextureData();
    if (!pRenderedData) {
        DebugTrace("OffscreenSceneGraph error: Unable to get dx8 rendered texture data");
        return 0;
    }
    Direct3DTexture* pTexture = pRenderedData->GetD3DTexture();
    if (!pTexture) {
        DebugTrace("OffscreenSceneGraph error: Unable to get dx8 texture");
        return 0;
    }

    D3DSurfaceDescription kDescription;
    pTexture->GetLevelDesc(0, &kDescription);
    if (pTexture->GetSurfaceLevel(0, &m_pTextureSurface)) {
        DebugTrace("OffscreenSceneGraph error: unable to get the surface for the texture");
        return 0;
    }
    if (pDevice->CreateImageSurface(uiWidth, uiHeight, kDescription.Format, &m_pMemorySurface)) {
        DebugTrace("OffscreenSceneGraph error: Could not create local image surface");
        m_pTextureSurface->Release();
        return 0;
    }
    if (pDevice->CopyRects(m_pTextureSurface, 0, 0, m_pMemorySurface, 0)) {
        DebugTrace("OffscreenSceneGraph error: Could not copy to local memory");
        m_pTextureSurface->Release();
        return 0;
    }
    D3DLockedRect* pLocked = new D3DLockedRect;
    if (m_pMemorySurface->LockRect(pLocked, 0, 0x800)) {   // D3DLOCK_NOSYSLOCK
        DebugTrace("OffscreenSceneGraph error: Cannot lock map texture");
        m_pTextureSurface->Release();
        return 0;
    }
    return pLocked;
}
