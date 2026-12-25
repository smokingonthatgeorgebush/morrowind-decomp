// MenuController's switches for the four player menus: the first time one is
// enabled it is built, hidden and pinned.
#include <game/ui.h>
#include <game/world_controller.h>

// UI_FindMenu, which the original inlines here.
static inline Element* FindMenu(UI_ID id) {
    if (g_pWorldController && g_pWorldController->m_pMenuController) {
        Element* pRoot = g_pUIMainRoot;
        for (Element** pp = pRoot->m_vChildren.begin(); pp != pRoot->m_vChildren.end(); pp++) {
            if ((*pp)->m_id == id) return *pp;
        }
    }
    return 0;
}

// Building a menu must not disturb the pending menu mode request.
#define BUILD_MENU(create, refresh) \
    UI_ID idRequest = g_pWorldController->m_pMenuController->m_idMenuModeRequest; \
    g_pWorldController->m_pMenuController->m_idMenuModeRequest = (UI_ID)0x80B4; \
    create(); \
    refresh(); \
    g_pWorldController->m_pMenuController->m_idMenuModeRequest = idRequest

static inline void SetPinned(Element* pMenu) {
    PropertyValue kValue;
    kValue.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_MENU_IS_HOME, kValue, UI_PROPERTY_TYPE_PROPERTY);
}

#define MENU_TOGGLE(Name, member, id, create, refresh) \
void MenuController::Name(bool bEnabled) { \
    if (!member && bEnabled) { \
        member = bEnabled; \
        BUILD_MENU(create, refresh); \
        Element* pMenu = FindMenu(id); \
        pMenu->TimingUpdate(); \
        SetPinned(pMenu); \
        pMenu->SetVisible(false); \
        pMenu->PerformLayout(1); \
    } \
    member = bEnabled; \
}

MENU_TOGGLE(SetInventoryMenuEnabled, m_bInventoryMenuEnabled, g_idMenuInventory, UI_CreateInventoryMenu, UI_RefreshInventoryMenu)
MENU_TOGGLE(SetStatsMenuEnabled, m_bStatsMenuEnabled, g_idMenuStat, UI_CreateStatsMenu, UI_RefreshStatsMenu)
MENU_TOGGLE(SetMagicMenuEnabled, m_bMagicMenuEnabled, g_idMenuMagic, UI_CreateMagicMenu, UI_RefreshMagicMenu)

void MenuController::SetMapMenuEnabled(bool bEnabled) {
    if (!m_bMapMenuEnabled && bEnabled) {
        m_bMapMenuEnabled = bEnabled;
        BUILD_MENU(UI_CreateMapMenu, UI_RefreshMapMenu);
        Element* pMenu = FindMenu(g_idMenuMap);
        pMenu->TimingUpdate();
        SetPinned(pMenu);
        pMenu->SetVisible(false);
        UI_UpdateMapMenu();
        UI_UpdateMapMarkers(0, 0);
    }
    m_bMapMenuEnabled = bEnabled;
}
