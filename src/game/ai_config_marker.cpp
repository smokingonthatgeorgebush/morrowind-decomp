// Making a travel destination and its marker reference.
#include <string.h>
#include <game/activator.h>
#include <game/ai_config.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/reference.h>
#include <ni/NiNode.h>

TravelDestination* CreateTravelDestination(Cell* pCell, const NiPoint3* pPosition, const NiPoint3* pOrientation) {
    TravelDestination* pDestination = 0;
    if (!g_pTravelMarkerObject) {
        g_pTravelMarkerObject = (PhysicalObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject("TravelMarker");
    }
    if (g_pTravelMarkerObject) {
        pDestination = new TravelDestination;
        memset(pDestination, 0, sizeof(TravelDestination));
        pDestination->m_pCell = pCell;
        g_pcAnimGroupListName = "TravelMarker";
        Reference* pMarker = new Reference;
        pDestination->m_pMarker = pMarker;
        NiPoint3* pMarkerPosition = &pMarker->m_kPosition;
        *pMarkerPosition = *pPosition;
        NiPoint3* pMarkerOrientation = &pMarker->m_kOrientation;
        *pMarkerOrientation = *pOrientation;
        if (pCell) pCell->m_kPersistentRefs.PushBack(pDestination->m_pMarker);
        bool bResult;
        g_pDataHandler->m_pNonDynamicData->PlaceReference(g_pTravelMarkerObject, pMarkerPosition,
            pMarkerOrientation, bResult, pDestination->m_pMarker, pDestination->m_pCell);
        pDestination->m_pMarker->SetID("TravelMarker");
        if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters
            && !g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
            NiNode* pNode = pDestination->m_pMarker->GetSceneGraphNode();
            if (!pNode) {
                ReportWarning("Teleport marker has no 3D model.");
            } else {
                pNode->UpdateProperties();
                pNode->UpdateEffects();
            }
        }
    }
    return pDestination;
}

TravelDestination* CreateTravelMarker(const NiPoint3* pPosition, const NiPoint3* pOrientation) {
    TravelDestination* pDestination = 0;
    if (!g_pTravelMarkerObject) {
        g_pTravelMarkerObject = (PhysicalObject*)g_pDataHandler->m_pNonDynamicData->ResolveObject("TravelMarker");
    }
    if (g_pTravelMarkerObject) {
        pDestination = new TravelDestination;
        memset(pDestination, 0, sizeof(TravelDestination));
        pDestination->m_pCell = 0;
        pDestination->m_pcCellName = 0;
        g_pcAnimGroupListName = "TravelMarker";
        Reference* pMarker = new Reference;
        pDestination->m_pMarker = pMarker;
        pMarker->m_kPosition = *pPosition;
        pMarker->m_kOrientation = *pOrientation;
        pMarker->m_pBaseObject = g_pTravelMarkerObject;
        pDestination->m_pMarker->SetID("TravelMarker");
    }
    return pDestination;
}
