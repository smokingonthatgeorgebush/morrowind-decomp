// MenuController: whether the inventory, stats and magic menus can be used. The
// character generation state keeps them closed while it is not below zero.
#include <game/ui.h>
#include <game/global_variable.h>
#include <game/world_controller.h>

int MenuController::IsInventoryMenuUsable() {
    if (m_bInventoryMenuEnabled) return true;
    GlobalVariable* pState = g_pWorldController->m_pGvarCharGenState;
    if (pState && pState->m_fValue >= 0.0f) return false;
    return true;
}

int MenuController::IsStatsMenuUsable() {
    if (m_bStatsMenuEnabled) return true;
    GlobalVariable* pState = g_pWorldController->m_pGvarCharGenState;
    if (pState && pState->m_fValue >= 0.0f) return false;
    return true;
}

int MenuController::IsMagicMenuUsable() {
    if (m_bMagicMenuEnabled) return true;
    GlobalVariable* pState = g_pWorldController->m_pGvarCharGenState;
    if (pState && pState->m_fValue >= 0.0f) return false;
    return true;
}

int MenuController::IsMapMenuUsable() {
    if (m_bMapMenuEnabled) return true;
    GlobalVariable* pState = g_pWorldController->m_pGvarCharGenState;
    if (pState && pState->m_fValue >= 0.0f) return false;
    return true;
}
