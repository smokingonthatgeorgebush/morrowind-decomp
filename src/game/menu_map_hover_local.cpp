#include <game/ui_element_dimensions.h>
#include <game/world_controller.h>
#include <game/mouse_controller.h>
#include <game/menu_frame_calls.h>
#include <limits.h>

extern UI_ID g_idMenuMap_local, g_idMenuMap_world, g_idMenuMap_which_map;
extern UI_ID g_idMenuMap_world_player, g_idMenuMap_panel, g_idMenuMap_switch;
extern UI_ID g_idMenuMap_active_door, g_idMenuMap_last_door, g_idMenuMap_pane;
bool UI_MapUpdateCells(Element*);
bool UI_OnMapHoverWorld(Element*, int, int, int, Element*);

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

// 0x005ed850
bool UI_OnMapHoverLocal(Element*, Property event, int, int, Element* source)
{
    Element* menu = UI_FindMenu(g_idMenuMap);
    Element* local = menu->FindChild(g_idMenuMap_local);
    Element* world = menu->FindChild(g_idMenuMap_world);
    if (local->m_bVisibleAtLastUpdate && world->m_bVisibleAtLastUpdate)
        return true;
    PropertyValue value;
    value.m_eProperty = (Property)g_idMenuMap_local;
    menu->SetProperty((Property)g_idMenuMap_which_map, value, 16);
    bool dirty = menu->m_iUpdateReqTimestamp != 0;
    menu->TimingUpdate();
    world->SetVisible(false);
    local->SetVisible(true);

    Element** it = source->m_vChildren.end();
    Element** begin = source->m_vChildren.begin();
    for (; it != begin; --it) {
        if (it[-1]->m_id == g_idMenuMap_active_door &&
            it[-1]->GetProperty(*(PropertyKey*)&g_idMenuMap_active_door, 16, 0, 0).m_eProperty == UI_PROPERTY_TRUE &&
            it[-1]->m_bVisibleAtLastUpdate) {
            it[-1]->SetPaletteColour(UI_PROPERTY_NORMAL_COLOR);
            it[-1]->UpdateSceneColour();
            it[-1]->UpdateSceneNodeIfShown(false);
        }
    }

    Element* player = menu->FindChild(g_idMenuMap_world_player);
    player->SetVisible(true);
    UI_MapUpdateCells(menu);
    Element* button = menu->FindChild(g_idMenuMap_switch);
    if (button) {
        button->SetText((const char*)g_pWorldController->GetGameSettingValue(0x49));
        button->SetProperty(UI_PROPERTY_CLICK, (int)UI_OnMapHoverWorld, 32);
    }
    if (!dirty)
        menu->PerformLayout(true);
    if (event != UI_PROPERTY_UPDATE)
        UI_UpdateMapMarkers(0, 0);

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
    SetMapFlag(menu, g_idMenuMap_last_door, UI_PROPERTY_TRUE);
    Element* pane = menu->FindChild(g_idMenuMap_pane);
    SetMapFlag(menu, g_idMenuMap_last_door, UI_PROPERTY_TRUE);
    MouseController* mouse = g_pWorldController->m_pMouseController;
    UI_MapDragStep(menu, UI_PROPERTY_STILL_OVER, (int)mouse->m_fCursorX, (int)mouse->m_fCursorY, pane);
    return true;
}

#undef MIN_ALPHA
#undef LESSER
