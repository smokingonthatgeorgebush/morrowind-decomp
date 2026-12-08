// Releasing a cell's map textures from the renderer.
#include <game/cell.h>
#include <game/map_renderer.h>
#include <game/world_controller.h>

void Cell::PurgeMapTextures(CellMapImage* pImage) {
    MapRenderer* pRenderer = (MapRenderer*)g_pWorldController->m_pRenderer;
    if (!pImage) pImage = m_pMapImage;
    if (!pImage || !pRenderer) return;
    if (m_uiCellFlags & 1) {
        for (IteratedList::Node* pNode = pImage->m_pSegments->GetFirst(); pNode; pNode = pImage->m_pSegments->GetNext()) {
            CellMapImage* pSegment = (CellMapImage*)pNode->m_pData;
            if (pSegment->m_spTexture) pRenderer->PurgeTexture(pSegment->m_spTexture);
        }
    } else {
        if (pImage->m_spTexture) pRenderer->PurgeTexture(pImage->m_spTexture);
    }
}
