// Inventory tiles and game settings.
#include <stdlib.h>
#include <mw/common.h>

class InventoryTile {
public:
    void* m_pItem;            // +0x00
    char m_pad04[0x18 - 4];
    unsigned int m_uiFlags;   // +0x18
    char m_pad1C[0x3C - 0x1C];
    int m_iType;              // +0x3C
};

class InventoryData {
public:
    InventoryTile* FindTile(void* pItem);
    char m_pad00[4];
    InventoryTile** m_ppTilesBegin;   // +0x04
    InventoryTile** m_ppTilesEnd;     // +0x08
};

InventoryTile* InventoryData::FindTile(void* pItem) {
    for (InventoryTile** pp = m_ppTilesBegin; pp != m_ppTilesEnd; pp++) {
        if ((*pp)->m_pItem == pItem && ((*pp)->m_uiFlags & 8) && (*pp)->m_iType == 2) return *pp;
    }
    return 0;
}

struct GameSettingInfo {
    const char* m_pcName;
    char m_pad04[0x10];
};
extern GameSettingInfo DAT_00794800[];

class BaseObject {
public:
    virtual ~BaseObject();
    char m_pad04[0x10 - 4];
};

class GameSetting : public BaseObject {
public:
    virtual ~GameSetting();
    char* m_pcValue;   // +0x10
    int m_iIndex;      // +0x14
};

GameSetting::~GameSetting() {
    if (DAT_00794800[m_iIndex].m_pcName[0] == 's' && m_pcValue) free(m_pcValue);
}

