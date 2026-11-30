// TES3::ItemData.
#include <game/item_data.h>
#include <game/world_controller.h>

ItemData::ItemData() {
    m_iCount = 1;
    m_pOwner = 0;
    m_pRequirement = 0;
    m_iUnknown0C = 0;
    m_fCondition = -1.0f;
    m_pScript = 0;
    m_pVariables = 0;
}

ItemData::~ItemData() {
    if (m_pVariables) delete m_pVariables;
    if (g_pWorldController) g_pWorldController->FUN_00410740(this);
}
