// WaterController: letting go of the water surface and the ripples.
#include <game/node_transform.h>
#include <game/water_controller.h>
#include <ni/NiAVObject.h>

static inline void DeleteRipples(WaterController* pWater) {
    if (pWater->m_pRipples) {
        delete[] pWater->m_pRipples;
        pWater->m_pRipples = 0;
    }
}

// NOT MATCHING YET (0x0051b880): 416 bytes for 406. The original releases the water
// node inline and calls DecRefCount for the member after it; here it is the other
// way round. DeleteRipples being a function of its own gives the original's call to
// Ripple's vector destructor. Tried: helpers for each part, the parent taken in
// four ways, extra inline steps in three places.
WaterController::~WaterController() {
    delete m_pcSurfaceTexturePath;
    DeleteSurfaceTiles();
    delete m_pcRippleTexturePath;
    if (m_bUsePixelShader) {
        delete m_pShader;
        m_pShader = 0;
    } else {
        m_spFlipController = 0;
        DeleteRipples(this);
        m_spRippleNode = 0;
        m_spWaterAlpha = 0;
    }
    NiNode* pWaterNode = m_spWaterNode;
    if (pWaterNode) {
        NiNode* pParent = NODE_TRANSFORM(pWaterNode)->GetParent();
        if (pParent) pParent->DetachChild(pWaterNode);
        m_spWaterNode = 0;
    }
}

void WaterController::DeleteSurfaceTiles() {   // 0x0051e170
    if (!m_pSurfaceTiles) return;
    unsigned int uiCount = m_uiSurfaceTileCount * m_uiSurfaceTileCount;
    for (unsigned int i = 0; i < uiCount; i++) {
        NiAVObject* pTile = m_pSurfaceTiles[i];
        if (pTile) {
            NiNode* pParent = NODE_TRANSFORM(pTile)->GetParent();
            if (pParent) pParent->DetachChild(pTile);
            m_pSurfaceTiles[i] = 0;
        }
    }
    delete[] m_pSurfaceTiles;
    m_pSurfaceTiles = 0;
}
