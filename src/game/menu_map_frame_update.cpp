// The map's per-frame update: scrolling to the player on the map menu and on
// the HUD. Function names are working names.
#include <stdlib.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMap;                           // 0x007d46b0
extern UI_ID g_idMenuMulti;                         // 0x007d4ab0
extern UI_ID g_idMenuMap_local_player;              // 0x007d4642

bool __cdecl UI_MapUpdateCells(Element* pMenu);     // 0x005ec250: working name
bool __cdecl UI_MapUpdatePlayer(Element* pMenu);    // 0x005eb8c0: working name

static inline int UI_Width(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iWidth == (int)0xFFFF80CD) return pElement->m_pParent->GetInheritedWidth();
    return abs(pElement->m_iWidth);
}
static inline int UI_Height(Element* pElement) {
    if (pElement->m_pParent && pElement->m_iHeight == (int)0xFFFF80CD) return pElement->m_pParent->GetInheritedHeight();
    return abs(pElement->m_iHeight);
}

static inline void UI_MoveX(Element* p, int i) {
    if (p->m_iPositionX != i) p->m_bFlagPosChanged = true;
    p->m_iUnknown094 += i - p->m_iPositionX;
    p->m_iPositionX = i;
}
static inline void UI_MoveY(Element* p, int i) {
    if (p->m_iPositionY != i) p->m_bFlagPosChanged = true;
    p->m_iUnknown098 += i - p->m_iPositionY;
    p->m_iPositionY = i;
}

bool __cdecl UI_MapFrameUpdateMenu(Element* pMenu) {   // 0x005eb760
    if (!pMenu) {
        pMenu = UI_FindMenu(g_idMenuMap);
        if (!pMenu) return false;
    }
    bool bChanged = false;
    if (!g_pWorldController->m_bFlagMenuMode) {
        UI_MapUpdateCells(pMenu);
        UI_MapUpdatePlayer(pMenu);
    }
    pMenu = UI_FindMenu(g_idMenuMulti);
    if (!g_pWorldController->m_bFlagMenuMode && pMenu) {
        pMenu->TimingUpdate();
        bChanged = UI_MapUpdateCells(pMenu);
        bChanged |= UI_MapUpdatePlayer(pMenu);
        bChanged |= UI_UpdateMapMarkers(pMenu, 0);
        Element* pPlayer = pMenu->FindChild(g_idMenuMap_local_player);
        UI_MoveX(pPlayer, UI_Width(pPlayer->m_pParent) / 2);
        UI_MoveY(pPlayer, -(UI_Height(pPlayer->m_pParent) / 2));
        pPlayer->SetFlag57F2(1);
    }
    return bChanged;
}
