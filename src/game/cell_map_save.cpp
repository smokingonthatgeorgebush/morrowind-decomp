// Saving a cell's map image.
#include <string.h>
#include <game/cell.h>
#include <game/tes3_file.h>
#include <game/world_controller.h>

void Cell::SaveMapImage(TES3File* pFile) {
    pFile->Reopen(1, false);
    CellMapImageHeader kHeader;
    memset(&kHeader, 0, sizeof(kHeader));
    kHeader.m_bInterior = m_uiCellFlags & 1;
    strcpy(kHeader.m_szName, GetObjectID());
    CellMapImage* pImage = m_pMapImage;
    if (pImage) {
        if (kHeader.m_bInterior) {
            kHeader.m_iCellX = pImage->m_usSegmentsX;
            kHeader.m_iCellY = pImage->m_usSegmentsY;
        } else {
            kHeader.m_iCellX = m_iGridX;
            kHeader.m_iCellY = m_iGridY;
        }
        kHeader.m_iImageX = pImage->m_iX;
        kHeader.m_iImageY = pImage->m_iY;
        pFile->WriteRecordHeader('PAMC');
        pFile->WriteChunkData('RDEH', &kHeader, sizeof(kHeader));
        if (kHeader.m_bInterior) {
            kHeader.m_bInterior = 0;
            kHeader.m_szName[0] = 0;
            for (IteratedList::Node* pNode = pImage->m_pSegments->GetFirst(); pNode; pNode = pImage->m_pSegments->GetNext()) {
                CellMapImage* pSegment = (CellMapImage*)pNode->m_pData;
                if (pSegment->m_pcPixels) {
                    kHeader.m_iImageX = pSegment->m_iX;
                    kHeader.m_iImageY = pSegment->m_iY;
                    pFile->WriteChunkData('RDEH', &kHeader, sizeof(kHeader));
                    pFile->WriteChunkData('ATAD', pSegment->m_pcPixels,
                        g_pWorldController->m_iMapImageHeight * g_pWorldController->m_iMapImageWidth / 2);
                }
            }
        } else if (pImage->m_pcPixels) {
            pFile->WriteChunkData('ATAD', pImage->m_pcPixels,
                g_pWorldController->m_iMapImageHeight * g_pWorldController->m_iMapImageWidth / 2);
        }
        pFile->EndRecord();
    }
    pFile->WriteRecordCount();
    pFile->Close();
}
