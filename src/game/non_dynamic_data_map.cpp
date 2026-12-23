// TES3::NonDynamicData: the world map image, 512 pixels square with nine
// pixels to a cell.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/tes3_file.h>

// The parts of NiPixelData and NiSourceTexture the map uses, which ni/ does
// not lay out yet.
struct MapPixelData {
    unsigned char* GetPixels(int iLevel) { return m_pucPixels + m_puiOffsets[iLevel]; }

    char m_pad00[0x2C];
    unsigned char* m_pucPixels;    // +0x2C
    char m_pad30[8];
    unsigned int* m_puiOffsets;    // +0x38: of each mipmap level
    char m_pad3C[8];
    unsigned int m_uiRevision;     // +0x44: counted up so the renderer reloads it
};

struct MapTexture {
    char m_pad00[0x34];
    MapPixelData* m_pPixelData;    // +0x34
};

enum {
    MAP_SIZE = 512,
    MAP_CELL_SIZE = 9
};

// The MAPH subrecord.
struct MapImageHeader {
    int m_iSize;                   // +0x00
    int m_iCellSize;               // +0x04
};

static inline MapPixelData* GetMapPixelData(NonDynamicData* pData) {
    return ((MapTexture*)(NiSourceTexture*)pData->m_spMapTexture)->m_pPixelData;
}

bool NonDynamicData::SaveMapImage(TES3File* pFile) {
    MapPixelData* pPixelData;
    if (m_spMapTexture && (pPixelData = GetMapPixelData(this)) != 0) {
        unsigned char* pucPixels = pPixelData->GetPixels(0);
        MapImageHeader kHeader;
        kHeader.m_iSize = MAP_SIZE;
        kHeader.m_iCellSize = MAP_CELL_SIZE;
        if (g_pDataHandler->m_bUnknownB4DD) pFile->WriteRecordHeader(0x50414D58 /* XMAP */);
        else pFile->WriteRecordHeader(0x50414D46 /* FMAP */);
        pFile->WriteChunkData(0x4850414D /* MAPH */, &kHeader, sizeof(kHeader));
        pFile->WriteChunkData(0x4450414D /* MAPD */, pucPixels, MAP_SIZE * MAP_SIZE * 3);
        pFile->EndRecord();
    }
    return true;
}

bool NonDynamicData::LoadMapImage(TES3File* pFile, bool bSkipPixels) {
    MapImageHeader kHeader;
    unsigned int uiSubrecord = pFile->GetNextSubrecord();
    while (uiSubrecord) {
        switch (uiSubrecord) {
        case 0x4850414D /* MAPH */:
            pFile->ReadChunkData(&kHeader, sizeof(kHeader));
            if (kHeader.m_iSize != MAP_SIZE || kHeader.m_iCellSize != MAP_CELL_SIZE) return true;
            break;
        case 0x4450414D /* MAPD */:
            if (!bSkipPixels) {
                CreateMapTexture();
                pFile->ReadChunkData(GetMapPixelData(this)->GetPixels(0), MAP_SIZE * MAP_SIZE * 3);
                GetMapPixelData(this)->m_uiRevision++;
            }
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        uiSubrecord = pFile->GetNextSubrecord();
    }
    return true;
}

void NonDynamicData::DrawCellMapMarker(Cell* pCell, int iUnknown) {
    if (!pCell->IsInterior() && m_spMapTexture) {
        unsigned char* pucPixels = GetMapPixelData(this)->GetPixels(0);
        int iLeft = (int)(pCell->GetExteriorGridX() * MAP_CELL_SIZE + 256.0f);
        int iTop = (int)(256.0f - pCell->GetExteriorGridY() * MAP_CELL_SIZE);
        if (iLeft >= 0 && iLeft < MAP_SIZE && iTop >= 0 && iTop < MAP_SIZE) {
            for (int iX = 2; iX < 7; iX++) {
                for (int iY = 2; iY < 7; iY++) {
                    if (iX == 2 || iY == 2 || iX == 6 || iY == 6) {
                        int iPixel = ((iTop + iY) * MAP_SIZE + iX + iLeft) * 3;
                        pucPixels[iPixel] = 0xCA;
                        pucPixels[iPixel + 1] = 0xA5;
                        pucPixels[iPixel + 2] = 0x60;
                    }
                }
            }
            GetMapPixelData(this)->m_uiRevision++;
            *(unsigned char*)&pCell->m_uiCellFlags |= 0x20;
            pCell->SetObjectModified(true);
            pCell->SetObjectModified(true);   // the original calls it twice
        }
    }
}

void NonDynamicData::SetMapPixel(int iX, int iY, float fRed, float fGreen, float fBlue) {
    if (iX >= 0 && iY >= 0 && iX < MAP_SIZE && iY < MAP_SIZE) {
        unsigned char* pucPixels = GetMapPixelData(this)->GetPixels(0);
        int iPixel = (iY * MAP_SIZE + iX) * 3;
        pucPixels[iPixel] = (unsigned char)fRed;
        pucPixels[iPixel + 1] = (unsigned char)fGreen;
        pucPixels[iPixel + 2] = (unsigned char)fBlue;
    }
}
