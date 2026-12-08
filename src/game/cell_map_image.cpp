// Deleting a cell's map image.
#include <game/cell.h>

void Cell::DeleteMapImage(CellMapImage* pImage) {
    if (!pImage) {
        pImage = m_pMapImage;
        m_pMapImage = 0;
        if (!pImage) return;
    }
    PurgeMapTextures(pImage);
    if (m_uiCellFlags & 1) {
        for (IteratedList::Node* pNode = pImage->m_pSegments->GetFirst(); pNode; pNode = pImage->m_pSegments->GetNext()) {
            CellMapImage* pSegment = (CellMapImage*)pNode->m_pData;
            if (pSegment->m_pcPixels) delete pSegment->m_pcPixels;
            pSegment->m_spTexture = 0;
            pImage->m_pSegments->RemoveData(pSegment);
            delete pSegment;
        }
        delete pImage->m_pSegments;
    } else {
        if (pImage->m_pcPixels) delete pImage->m_pcPixels;
        pImage->m_spTexture = 0;
    }
    delete pImage;
}
