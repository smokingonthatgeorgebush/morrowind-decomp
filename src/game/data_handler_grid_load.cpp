// DataHandler: loading one exterior cell into the 3x3 grid.
#include <game/cell.h>
#include <game/data_handler.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

// MWSE NiNode's children filledCount, which ni/NiNode.h does not declare yet.
struct NodeChildCount {
    char m_pad00[0xA0];
    unsigned int m_uiChildCount;     // +0xA0
};

// NonDynamicData::GetOrCreateExteriorCell takes its point by value, copied
// by the out-of-line constructor at 0x0040a7e0.
class PointArgument {
public:
    PointArgument(const NiPoint3& kPoint);   // 0x0040a7e0
    float x, y, z;
};
class ExteriorCellSource {
public:
    Cell* GetOrCreateExteriorCell(PointArgument kPosition, bool* pbCreated);   // 0x004c1730
};

void DataHandler::LoadCellIntoGrid(int iSlotX, int iSlotY, int iGridX, int iGridY) {
    ExteriorCellData** ppData = &m_apExteriorCellData[iSlotX * 3 + iSlotY];
    if ((*ppData)->m_iLoadingState == 1) return;
    Cell* pCell = m_pNonDynamicData->GetCellByGrid(iGridX, iGridY);
    if (pCell) {
        pCell->LoadAllReferences();
        NiNode* pStatics = pCell->GetOrCreateStaticObjectsRoot();
        m_pWorldObjectRoot->AttachChild(pStatics, true);
        NiNode* pPicks = pCell->GetOrCreatePickObjectsRoot();
        m_pWorldPickObjectRoot->AttachChild(pPicks, true);
        ExteriorCellData* pData = *ppData;
        pData->m_iLoadingState = 1;
        pData->m_pCell = pCell;
        Landscape* pLand = pCell->GetOrCreateLandscape();
        (*ppData)->m_pLandRenderData->SetLand(pLand);
        m_pWorldLandscapeRoot->AttachChild(pLand->m_pSceneNode, true);
        pLand->ShowBorders(m_bShowCellBorders);
        SetupCellReferences(pStatics, pPicks, pCell);
        PathGrid* pPathGrid = pCell->GetPathGrid();
        if (pPathGrid) pPathGrid->Load();
        pStatics->UpdateProperties();
        pStatics->UpdateEffects();
        AddExteriorCellToBuffer(pCell);
        pPicks->UpdateProperties();
        pPicks->UpdateEffects();
        if (!((NodeChildCount*)pStatics)->m_uiChildCount) pStatics->Update(0.0f, false, true);
        if (!((NodeChildCount*)pPicks)->m_uiChildCount) pPicks->Update(0.0f, false, true);
        return;
    }
    if (iGridY < 99999 && iGridY > -99999 && iGridX < 99999 && iGridX > -99999) {
        NiPoint3 kPosition;
        kPosition.x = (float)((iGridX << 13) + 1);
        kPosition.y = (float)((iGridY << 13) + 1);
        kPosition.z = 0.0f;
        bool bCreated;
        ((ExteriorCellSource*)g_pDataHandler->GetNonDynamicData())->GetOrCreateExteriorCell(kPosition, &bCreated);
        if (bCreated) LoadCellIntoGrid(iSlotX, iSlotY, iGridX, iGridY);
    }
}
