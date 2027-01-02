#include "menu_map_projection.h"
#include <game/ui_element_dimensions.h>
#include <game/world_controller.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <limits.h>

extern const NiMatrix3 g_kIdentityMatrix;
extern UI_ID g_idMenuMap_world_player, g_idMenuMap_local_player;
extern UI_ID g_idMenuMap_world, g_idMenuMap_local;
extern UI_ID g_idMenuMap_world_panel, g_idMenuMap_panel;

extern Cell* g_pMapInterior;
extern Cell* g_pMapExit;
extern NiPoint3 g_kMapExitPosition;
void AdjustMapPosition(float*, int);

struct MarkerRotation {
    NiMatrix3* m_pMatrix;
    void Assign(const NiMatrix3& rotation);
};

struct MarkerNode {
    char m_pad00[0x2c];
    MarkerRotation m_rotation;
    NiPoint3 m_position;
};

MW_ASSERT_OFFSET(MarkerNode, m_rotation, 0x2c);
MW_ASSERT_OFFSET(MarkerNode, m_position, 0x30);

static inline void MoveX(Element* p, int x)
{
    if (p->m_iPositionX != x)
        p->m_bFlagPosChanged = true;
    p->m_iCachedOffsetX += x - p->m_iPositionX;
    p->m_iPositionX = x;
}

static inline void MoveY(Element* p, int y)
{
    if (p->m_iPositionY != y)
        p->m_bFlagPosChanged = true;
    p->m_iCachedOffsetY += y - p->m_iPositionY;
    p->m_iPositionY = y;
}

// 0x005ec250
bool UI_MapUpdateCells(Element* menu)
{
    if (!menu) {
        menu = UI_FindMenu(g_idMenuMap);
        if (!menu)
            return false;
    }
    Element* worldPlayer = menu->FindChild(g_idMenuMap_world_player);
    Element* localPlayer = menu->FindChild(g_idMenuMap_local_player);
    if (!localPlayer)
        return false;

    NiMatrix3 rotation(g_kIdentityMatrix);
    ActorAnimationController* controller = g_pWorldController->GetMobilePlayer()->GetAnimationController();
    if (controller) {
        MobilePlayer* player = g_pWorldController->GetMobilePlayer();
        NiMatrix3 adjusted = player->m_pReference->GetAdjustedRotation(rotation, true);
        NiMatrix3 facing = controller->ActorAnimationController::GetRotation() * adjusted;
        rotation.m_pEntry[0][0] = facing.GetEntry(0, 0);
        rotation.m_pEntry[0][2] = facing.GetEntry(0, 1);
        rotation.m_pEntry[2][0] = facing.GetEntry(1, 0);
        rotation.m_pEntry[2][2] = facing.GetEntry(1, 1);
    }
    NiMatrix3 north;
    north.MakeYRotation(((MapOrientation*)g_pWorldController->m_pMapController)->m_fNorthDegrees * 0.01745328f);
    rotation = rotation * north;
    NiAVObject* node = localPlayer->m_pSceneNode;
    int count = worldPlayer ? 2 : 1;
    for (int i = 0; i < count; ++i) {
        if (!node)
            return false;
        ((MarkerNode*)node)->m_rotation.Assign(rotation);
        if (worldPlayer)
            node = worldPlayer->m_pSceneNode;
    }

    bool dirty = menu->m_iUpdateReqTimestamp != 0;
    NiPoint3 pos = NiPoint3::ZERO;
    Element* world = menu->FindChild(g_idMenuMap_world);
    if (worldPlayer && world && world->m_bVisibleAtLastUpdate) {
        node = worldPlayer->m_pSceneNode;
        if (g_pDataHandler->m_pCurrentInteriorCell) {
            NiPoint3 exitPosition;
            Cell* exitCell;
            if (g_pDataHandler->m_pCurrentInteriorCell != g_pMapInterior) {
                exitCell = g_pDataHandler->GetNonDynamicData()->FindExteriorExit(g_pDataHandler->m_pCurrentInteriorCell, &exitPosition);
                g_pMapInterior = g_pDataHandler->m_pCurrentInteriorCell;
                g_pMapExit = exitCell;
                g_kMapExitPosition = exitPosition;
            } else {
                exitCell = g_pMapExit;
                exitPosition = g_kMapExitPosition;
            }
            if (exitCell) {
                pos.x = exitPosition.x * (18.0f / 8192) + 512.0f;
                pos.z = (exitPosition.y * (9.0f / 8192) - 9.0f) * 2 - 512.0f;
                g_pDataHandler->m_pLastExteriorCell = exitCell;
            } else if (g_pDataHandler->m_pLastExteriorCell) {
                pos.x = g_pDataHandler->m_pLastExteriorCell->GetExteriorGridX() * 9 * 2.0f + 521.0f;
                pos.z = (g_pDataHandler->m_pLastExteriorCell->GetExteriorGridY() * 9 - 9) * 2.0f - 503.0f;
            }
        } else {
            pos.x = g_pWorldController->GetMobilePlayer()->m_pReference->m_kPosition.x * (18.0f / 8192) + 512.0f;
            pos.z = (g_pWorldController->GetMobilePlayer()->m_pReference->m_kPosition.y * (9.0f / 8192) - 9.0f) * 2 - 512.0f;
        }
        Element* panel = menu->FindChild(g_idMenuMap_world_panel);
        int posX = worldPlayer->m_iPositionX;
        int offX = (panel->m_iChildOffsetX == INT_MAX ? 0 : panel->m_iChildOffsetX);
        int posY = worldPlayer->m_iPositionY;
        int x = offX + posX;
        int y = (panel->m_iChildOffsetY == INT_MAX ? 0 : panel->m_iChildOffsetY) + posY;
        if (x >= 32 && y <= -32 && x <= UI_GetWidth(panel) - 32 && y >= 32 - UI_GetHeight(panel)) {
            if (!worldPlayer->m_bVisibleAtLastUpdate) {
                menu->TimingUpdate();
                worldPlayer->SetVisible(true);
            }
        } else if (worldPlayer->m_bVisibleAtLastUpdate) {
            menu->TimingUpdate();
            worldPlayer->SetVisible(false);
        }
        if (worldPlayer->m_fAlpha < 1.0f) {
            menu->TimingUpdate();
            worldPlayer->SetMenuAlpha(1.0f);
        }
        if (pos.x != 0 || pos.z != 0) {
            if (worldPlayer->m_iPositionX != (int)pos.x) {
                menu->TimingUpdate();
                MoveX(worldPlayer, (int)pos.x);
            }
            if (worldPlayer->m_iPositionY != (int)pos.z) {
                menu->TimingUpdate();
                MoveY(worldPlayer, (int)pos.z);
            }
        }
        if (!menu->m_iUpdateReqTimestamp) {
            ((MarkerNode*)node)->m_position = pos;
            node->Update(0, false, true);
        }
    }
    Element* local = menu->FindChild(g_idMenuMap_local);
    if (local && local->m_bVisibleAtLastUpdate) {
        node = localPlayer->m_pSceneNode;
        pos.x = g_pWorldController->GetMobilePlayer()->m_pReference->m_kPosition.x;
        pos.y = g_pWorldController->GetMobilePlayer()->m_pReference->m_kPosition.y;
        Element* panel = menu->FindChild(g_idMenuMap_panel);
        int posX = localPlayer->m_iPositionX;
        int x = (panel->m_iChildOffsetX == INT_MAX ? 0 : panel->m_iChildOffsetX) + posX;
        int posY = localPlayer->m_iPositionY;
        int y = (panel->m_iChildOffsetY == INT_MAX ? 0 : panel->m_iChildOffsetY) + posY;
        if (x >= 32 && y <= -32 && x <= UI_GetWidth(panel) - 32 && y >= 32 - UI_GetHeight(panel)) {
            if (!localPlayer->m_bVisibleAtLastUpdate) {
                menu->TimingUpdate();
                localPlayer->SetVisible(true);
            }
        } else if (localPlayer->m_bVisibleAtLastUpdate) {
            menu->TimingUpdate();
            localPlayer->SetVisible(false);
        }
        if (localPlayer->m_fAlpha < 1.0f) {
            menu->TimingUpdate();
            localPlayer->SetMenuAlpha(1.0f);
        }
        AdjustMapPosition(&pos.x, 512);
        if (localPlayer->m_iPositionX != (int)pos.x) {
            menu->TimingUpdate();
            MoveX(localPlayer, (int)pos.x);
        }
        if (localPlayer->m_iPositionY != (int)pos.y) {
            menu->TimingUpdate();
            MoveY(localPlayer, (int)pos.y);
        }
        if (!menu->m_iUpdateReqTimestamp) {
            pos.z = pos.y;
            pos.y = 0;
            ((MarkerNode*)node)->m_position = pos;
            node->Update(0, false, true);
        }
    }
    return dirty && menu->m_iUpdateReqTimestamp;
}
