// TES3::BodyPartManager.
#include <game/body_part_manager.h>
#include <game/data_handler.h>

void BodyPartManager::SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson) {
    NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
    SetBodyPartForItem(pItem, iIndex, (BodyPart*)pNDD->ResolveObject(pcBodyPartID), bFirstPerson);
}
