// DataHandler: putting a reference's scene node under its cell's roots.
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/light.h>
#include <game/object.h>
#include <game/reference.h>
#include <ni/NiNode.h>

void UI_SetLoadingBarPosition(float fPercent);   // 0x004c7d90

// NiAVObject's parent node, which ni/NiAVObject.h does not lay out yet.
struct SceneNodeParentView {
    char m_pad00[0x18];
    NiNode* m_pParent;   // +0x18
};

// GetTotalLoadedRecordsFraction, inlined here.
static inline float GetLoadedFraction(DataHandler* pDataHandler) {
    if (pDataHandler->m_bLoadingDone || !pDataHandler->m_uiTotalRecords) return -1.0f;
    float fFraction = (float)pDataHandler->m_uiLoadedRecords / pDataHandler->m_uiTotalRecords;
    if (fFraction < 0.0f) return 0.0f;
    if (fFraction > 1.0f) return 1.0f;
    return fFraction;
}

// Items, actors, doors and lights that can be carried go under the pick root.
static inline bool IsPickObject(Reference* pReference, int iType) {
    switch (iType) {
    case 'KOOB': case 'CSIM': case 'APPA': case 'AERC': case 'APER': case 'BORP':
    case 'ITCA': case 'HCLA': case 'KCOL': case 'ROOD': case 'PAEW': case 'OMMA':
    case 'OMRA': case 'RGNI': case 'TNOC': case 'TOLC': case '_CPN':
        return true;
    case 'HGIL':
        if (((Light*)pReference->m_pBaseObject)->m_uiFlags & 2) return true;
        break;
    }
    return false;
}

void DataHandler::AttachReferenceToCellRoots(Reference* pReference, NiNode* pStatics, NiNode* pPicks, int iMode) {
    if (!pReference) return;
    if (iMode != 2 && !m_bLoadingDone) m_uiLoadedRecords++;
    if (pReference->m_kObjectType.Get() != 'RFER') {
        ReportWarning("Trying to attach an object (%s) that is not a reference object.\r\n", pReference->GetObjectID());
        return;
    }
    if (iMode != 2) {
        float fPercent = GetLoadedFraction(g_pDataHandler) * 100.0f;
        if (fPercent >= 0.0f && iMode == 0) UI_SetLoadingBarPosition(fPercent);
    }
    int iType = pReference->m_pBaseObject->m_kObjectType.Get();
    if (pReference->GetDeleted()) return;
    if (iType != 'HGIL' && iType != 'ITCA' && pReference->IsLocationMarker()) return;
    NiNode* pNode = pReference->GetSceneGraphNode();
    if (!pNode || iMode == 1) return;
    if (iType == 'CVEL') {
        NiNode* pParent = ((SceneNodeParentView*)pNode)->m_pParent;
        if (pParent) pParent->DetachChild(pNode);
        return;
    }
    if (IsPickObject(pReference, iType) && pPicks) pPicks->AttachChild(pNode, true);
    else pStatics->AttachChild(pNode, true);
    pNode->UpdateProperties();
    pNode->UpdateEffects();
    SetupReferenceInCell(pReference);
    if (iType == 'HGIL') ((Light*)pReference->m_pBaseObject)->Unknown402eb0(&pReference->m_kOrientation);
    pReference->FUN_004e7050();
}
