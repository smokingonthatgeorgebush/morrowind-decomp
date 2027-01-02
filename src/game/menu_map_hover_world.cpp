#include <game/ui_element_dimensions.h>
#include <game/world_controller.h>
#include <game/mouse_controller.h>
#include <game/menu_frame_calls.h>
#include <limits.h>

extern UI_ID g_idMenuMap_local, g_idMenuMap_world, g_idMenuMap_which_map;
extern UI_ID g_idMenuMap_world_player, g_idMenuMap_panel, g_idMenuMap_switch;
extern UI_ID g_idMenuMap_first_world, g_idMenuMap_last_door, g_idMenuMap_world_pane;
bool UI_MapUpdateCells(Element*);
bool UI_OnMapHoverLocal(Element*, Property, int, int, Element*);

static inline void SetMapFlag(Element* p, UI_ID id, int flag)
{
    PropertyValue value;
    value.m_iInteger = flag;
    p->SetProperty((Property)id, value, 16);
}

static inline float Alpha(Element* p) { return p->m_fAlpha; }
static inline void SetAlpha(Element* p, float alpha)
{
    p->m_bFlagColourChanged = true;
    p->m_fAlpha = alpha;
}
#define MIN_ALPHA(a,b) ((a) < (b) ? player->m_fAlpha : (b))
#define LESSER(a,b) ((a) < (b) ? (a) : (b))

// 0x005ed310
bool UI_OnMapHoverWorld(Element*, int, int, int, Element*)
{
    Element* menu = UI_FindMenu(g_idMenuMap);
    Element* local = menu->FindChild(g_idMenuMap_local);
    Element* world = menu->FindChild(g_idMenuMap_world);
    PropertyValue value;
    value.m_eProperty = (Property)g_idMenuMap_world;
    menu->SetProperty((Property)g_idMenuMap_which_map, value, 16);
    bool dirty = menu->m_iUpdateReqTimestamp != 0;
    menu->TimingUpdate();
    world->SetVisible(true);
    local->SetVisible(false);

    Element* player = menu->FindChild(g_idMenuMap_world_player);
    Element* panel = menu->FindChild(g_idMenuMap_panel);
    int posX = player->m_iPositionX;
    int x = (panel->m_iChildOffsetX == INT_MAX ? 0 : panel->m_iChildOffsetX) + posX;
    int posY = player->m_iPositionY;
    int y = (panel->m_iChildOffsetY == INT_MAX ? 0 : panel->m_iChildOffsetY) + posY;
    if (x < 32 || y > -32 || x > UI_GetWidth(panel) - 32 || y < 32 - UI_GetHeight(panel))
        player->SetVisible(false);
    else if (x >= 48 && y <= -48 && x <= UI_GetWidth(panel) - 80 && y >= 80 - UI_GetHeight(panel))
        player->SetVisible(true);
    else {
        player->SetVisible(true);
        player->SetMenuAlpha(1.0f);
        if (x < 48)
            player->SetMenuAlpha(LESSER(Alpha(player), x / 47.0f));
        if (y > -48)
            player->SetMenuAlpha(LESSER(Alpha(player), y / -47.0f));
        if (x > UI_GetWidth(panel) - 48)
            player->SetMenuAlpha(LESSER(Alpha(player), (x - UI_GetWidth(panel) + 32) / -48.0f));
        if (y < 48 - UI_GetHeight(panel))
            SetAlpha(player, MIN_ALPHA(Alpha(player), (y + UI_GetHeight(panel) - 32) * 0.125f));
    }
    UI_MapUpdateCells(menu);
    Element* button = menu->FindChild(g_idMenuMap_switch);
    if (button) {
        button->SetText((const char*)g_pWorldController->GetGameSettingValue(0x33d));
        button->SetProperty(UI_PROPERTY_CLICK, (int)UI_OnMapHoverLocal, 32);
    }
    PropertyKey key = *(PropertyKey*)&g_idMenuMap_first_world;
    if (menu->GetProperty(key, 16, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
        SetMapFlag(menu, g_idMenuMap_first_world, UI_PROPERTY_FALSE);
        if (!dirty)
            menu->PerformLayout(true);
        UI_UpdateMapMarkers(0, 0);
        if (!dirty)
            menu->PerformLayout(true);
    } else {
        UI_UpdateMapMarkers(0, 0);
        if (!dirty)
            menu->PerformLayout(true);
    }
    SetMapFlag(menu, g_idMenuMap_last_door, UI_PROPERTY_TRUE);
    Element* pane = menu->FindChild(g_idMenuMap_world_pane);
    SetMapFlag(menu, g_idMenuMap_last_door, UI_PROPERTY_TRUE);
    MouseController* mouse = g_pWorldController->m_pMouseController;
    UI_MapDragStep(menu, UI_PROPERTY_STILL_OVER, (int)mouse->m_fCursorX, (int)mouse->m_fCursorY, pane);
    return true;
}

#undef LESSER
