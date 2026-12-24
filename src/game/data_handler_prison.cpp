// Finding the nearest prison marker and the stolen goods container of its cell.
// Function names are working names.
#include <limits.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/static.h>
#include <game/world_controller.h>
#include <game/reference.h>

void DataHandler::GetClosestPrisonReferences(Reference** ppMarker, Reference** ppContainer) {   // 0x0048ee30
    *ppMarker = 0;
    *ppContainer = 0;
    NiPoint3 kPosition = *g_pWorldController->GetMobilePlayer()->GetReferencePosition();
    if (m_pCurrentInteriorCell && m_iLastExteriorCellPositionX != 0x7FFFFFFF && m_iLastExteriorCellPositionY != 0x7FFFFFFF) {
        kPosition.x = (float)(m_iLastExteriorCellPositionX << 13);
        kPosition.y = (float)(m_iLastExteriorCellPositionY << 13);
    }
    Reference* pMarker = (Reference*)m_pNonDynamicData->FindNearestMarker(g_pPrisonMarker, &kPosition.x, 0, -1);
    if (pMarker && pMarker->GetAttachedTravelDestination()) {
        *ppMarker = pMarker;
        *ppContainer = ((TravelDestination*)pMarker->GetAttachedTravelDestination())->m_pCell->FindReferenceOfID("Stolen_Goods", true);
    }
}
