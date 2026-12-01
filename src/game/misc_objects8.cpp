// Inventory tiles and dialogue text.
#include <stdlib.h>
#include <mw/common.h>

class InventoryTile {
public:
    void* m_pItem;            // +0x00
    void* m_pItemData;        // +0x04
    char m_pad08[0x3C - 8];
    int m_iType;              // +0x3C
};

class InventoryData {
public:
    InventoryTile* FindTileExact(void* pItem, void* pItemData, int iType);
    char m_pad00[4];
    InventoryTile** m_ppTilesBegin;   // +0x04
    InventoryTile** m_ppTilesEnd;     // +0x08
};

InventoryTile* InventoryData::FindTileExact(void* pItem, void* pItemData, int iType) {
    for (InventoryTile** pp = m_ppTilesBegin; pp != m_ppTilesEnd; pp++) {
        if ((*pp)->m_pItem == pItem && (*pp)->m_pItemData == pItemData && (*pp)->m_iType == iType) return *pp;
    }
    return 0;
}

struct DialogueText {
    char* m_pcText;
    int m_iUnknown4;
    int m_iUnknown8;
};

class DialogueInfo {
public:
    void UnloadId();
    char m_pad00[0x10];
    DialogueText* m_pText;   // +0x10
};

void DialogueInfo::UnloadId() {
    if (m_pText) {
        free(m_pText->m_pcText);
        m_pText->m_pcText = 0;
        m_pText->m_iUnknown4 = 0;
        m_pText->m_iUnknown8 = 0;
        delete m_pText;
        m_pText = 0;
    }
}
