// TES3::ItemData.
#include <game/item_data.h>
#include <game/world_controller.h>

ItemData::~ItemData() {
    if (m_pVariables) delete m_pVariables;
    if (g_pWorldController) g_pWorldController->FUN_00410740(this);
}
