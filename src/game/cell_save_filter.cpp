// Choosing the references a cell saves.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/reference.h>
#include <game/static.h>

bool Cell::ShouldSaveReference(bool bChangesOnly, Reference* pReference, TES3File* pFile,
    bool bKeepLeveled, bool bKeepMoved) {
    int iType = pReference->m_pBaseObject->m_kObjectType.Get();
    if (iType == 'CVEL' && !pReference->m_spSceneNode && !pReference->GetLeveledBaseReference()) return false;
    bool bResult;
    if (bChangesOnly) {
        if (!pReference->GetModified()) goto fail;
        if (pReference->m_pBaseObject == (PhysicalObject*)g_pDoorMarker) goto fail;
        if (pReference->m_pBaseObject == (PhysicalObject*)g_pTravelMarker) goto fail;
        if (pReference->GetDeleted() && !pReference->GetFromMaster()) goto fail;
    } else {
        if (pReference->GetDeleted()) goto fail;
        if (pReference->GetSourceMod() && pReference->GetSourceMod() != pFile && !pReference->GetModified()) goto fail;
        if (pReference->m_pBaseObject == (PhysicalObject*)g_pDoorMarker) goto fail;
        if (pReference->m_pBaseObject == (PhysicalObject*)g_pTravelMarker) goto fail;
    }
    bResult = true;
    if (!bKeepMoved && pReference->GetMovedReference() && !g_pDataHandler->m_pNonDynamicData->m_cUnknownB374) 
        bResult = false;
    if (!bKeepLeveled && (iType == 'AERC' || iType == '_CPN') && pReference->GetLeveledBaseReference()) {
    fail:
        bResult = false;
    }
    return bResult;
}
