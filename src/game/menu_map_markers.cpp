#include "menu_map_projection.h"
#include <game/ui_element_dimensions.h>
#include <game/mobile.h>
#include <limits.h>

extern UI_ID g_idMenuMap_panel, g_idMenuMap_local_player;
extern UI_ID g_idMenuMap_world_panel, g_idMenuMap_world_player;
bool UI_MapUpdateCells(Element*);

// 0x005ebca0
bool UI_UpdateMapMarkers(Element* menu, int force)
{
    bool opening = false;
    bool update = !g_pWorldController->m_bFlagMenuMode || (char)force;
    if (!g_pWorldController->m_bFlagMenuMode && g_pWorldController->m_bFlagEventMenuModeOn) {
        update = true;
        opening = true;
    }
    if (!menu) {
        menu = UI_FindMenu(g_idMenuMap);
        update = true;
    }
    Element* panel = menu->FindChild(g_idMenuMap_panel);
    menu->FindChild(g_idMenuMap_local_player);
    if (!g_pWorldController->GetMobilePlayer())
        return true;
    menu->TimingUpdate();
    bool changed = false;
    int scale = 512;
    if (menu == UI_FindMenu(g_idMenuMulti))
        scale = 256;
    NiPoint3 pos = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    PropertyKey key;
    key.m_id = g_idMenuMap_origin_left;
    int left = pMenu->GetProperty(key, 1, 0, 0).m_iInteger;
    PropertyKey yKey = *(PropertyKey*)&g_idMenuMap_origin_top;
    int top = pMenu->GetProperty(yKey, 1, 0, 0).m_iInteger + 8192;
    float degrees = ((MapOrientation*)g_pWorldController->m_pMapController)->m_fNorthDegrees;
    int x, y;
    if (degrees == 0.0f) {
        x = (int)floor((float)scale * ((pos.x - left) * (1.0f / 8192)) + 0.5f);
        y = (int)floor((float)scale * ((top - pos.y) * (1.0f / 8192)) + 0.5f);
    } else {
        float angle = degrees * 0.01745328f;
        top -= 8192;
        NiPoint3 offset;
        offset.x = sin(angle) * 8192.0;
        offset.y = cos(angle) * 8192.0;
        NiPoint3 origin(left + offset.x, top + offset.y, 0.0f);
        // Snap the rotated origin to whole world units before scaling.
        top = (int)floor(origin.y);
        left = (int)floor(origin.x);
        NiMatrix3 rotation(g_kIdentityMatrix);
        rotation.FromEulerAnglesXYZ(0, 0, angle);
        NiPoint3 point = AddOffset(origin, NiPoint3(pos.x - origin.x, pos.y - origin.y, pos.z - origin.z) * rotation);
        x = (int)floor((float)scale * ((point.x - left) * (1.0f / 8192)) + 0.5f);
        y = (int)floor((float)scale * ((top - point.y) * (1.0f / 8192)) + 0.5f);
    }
    int offsetX = UI_GetWidth(panel) / 2 - x;
    int offsetY = y - UI_GetHeight(panel) / 2;
    if (update) {
        Element* player = menu->FindChild(g_idMenuMap_local_player);
        int oldX = panel->m_iChildOffsetX == INT_MAX ? 0 : panel->m_iChildOffsetX;
        int oldY = panel->m_iChildOffsetY == INT_MAX ? 0 : panel->m_iChildOffsetY;
        if (oldX != offsetX || oldY != offsetY || opening) {
            panel->SetChildOffsetX(offsetX);
            panel->SetChildOffsetY(offsetY);
            player->SetVisible(true);
            player->SetMenuAlpha(1.0f);
            changed = true;
        }
        if (menu->m_id != g_idMenuMulti) {
            Element* worldPlayer = menu->FindChild(g_idMenuMap_world_player);
            Element* world = menu->FindChild(g_idMenuMap_world_panel);
            int worldWidth = UI_GetWidth(world);
            int worldX = worldWidth / 2 - (world->m_iChildOffsetX == INT_MAX ? 0 : world->m_iChildOffsetX);
            int worldHeight = UI_GetHeight(world);
            int worldY = worldHeight / 2 - (world->m_iChildOffsetY == INT_MAX ? 0 : world->m_iChildOffsetY);
            int playerX = worldPlayer->m_iPositionX;
            if (worldX != playerX || worldY != worldPlayer->m_iPositionY) {
                world->SetChildOffsetX(UI_GetWidth(world) / 2 - playerX);
                int playerY = worldPlayer->m_iPositionY;
                world->SetChildOffsetY(-playerY - UI_GetHeight(world) / 2);
                worldPlayer->SetVisible(true);
                worldPlayer->SetMenuAlpha(1.0f);
                changed = true;
            }
        }
    }
    changed |= UI_MapUpdateCells(menu);
    return changed;
}
