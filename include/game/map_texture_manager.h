// The local map: a tile of map and fog texture for each cell around the
// player, or for each part of an interior. The game's messages name the class
// MapTextureManager; the other names are working names.
#ifndef GAME_MAP_TEXTURE_MANAGER_H
#define GAME_MAP_TEXTURE_MANAGER_H

#include <vector>
#include <ni/NiRefObject.h>
#include <mw/common.h>

class Cell;
class Reference;

// NiPointer with the assignment from another pointer of its kind.
class MapTexturePointer : public NiPointer<NiRefObject> {
public:
    MapTexturePointer& operator=(NiRefObject* pTexture) {
        if (m_pObject != pTexture) {
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = pTexture;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }
    MapTexturePointer& operator=(const MapTexturePointer& spOther) {
        if (m_pObject != spOther.m_pObject) {
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = spOther.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }
};

struct MapTile {
    MapTexturePointer m_spMap;            // +0x00
    MapTexturePointer m_spFog;            // +0x04
    float m_fX;                           // +0x08: where the tile's picture was taken
    float m_fY;                           // +0x0C
    Cell* m_pCell;                        // +0x10
    std::vector<Reference*> m_vecDoors;   // +0x14
};
MW_ASSERT_SIZE(MapTile, 0x24);

class MapTextureManager {
public:
    void ShiftCells(short sShiftX, short sShiftY);   // 0x0041e100

    std::vector<std::vector<MapTile> > m_vecTiles;   // +0x00: by column, then by row
    unsigned short m_usWidth;                        // +0x10
    unsigned short m_usHeight;                       // +0x12
};
MW_ASSERT_OFFSET(MapTextureManager, m_usWidth, 0x10);

#endif // GAME_MAP_TEXTURE_MANAGER_H
