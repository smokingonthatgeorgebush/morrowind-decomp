// Landscape: what is at a point of the land.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/land_texture.h>
#include <game/node_children.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

NiTriShape* Landscape::GetShapeAtPosition(const NiPoint3* pPoint) {   // 0x004cd000
    LandPoint kPoint;
    if (!FindPoint(&kPoint, pPoint, 0)) return 0;
    return (NiTriShape*)NODE_CHILDREN(m_apSquareNodes[kPoint.m_iSquare])->GetAt(kPoint.m_iShape);
}

bool Landscape::GetHeightAtPosition(const NiPoint3* pPoint, float* pfHeight) {   // 0x004cd060
    LandPoint kPoint;
    if (!FindPoint(&kPoint, pPoint, 0)) return false;
    return GetHeightAt(&kPoint, pfHeight);
}

void Landscape::BlendTextureAtPosition(const NiPoint3* pPoint, int iUnknown) {   // 0x004cd420
    LandPoint kPoint;
    if (FindPoint(&kPoint, pPoint, 0)) BlendTextureAt(&kPoint, iUnknown);
}

LandTexture* Landscape::GetTextureAt(const LandPoint* pPoint) {   // 0x004ccfb0
    int iTexture = m_aasTextures[pPoint->m_iSquare][pPoint->m_iShape];
    if (iTexture != -1) {
        IteratedList* pTextures = g_pDataHandler->m_pNonDynamicData->m_pLandTextures;
        LandTexture* pTexture = (LandTexture*)pTextures->GetAt(iTexture)->m_pData;
        return pTexture->GetDeleted() ? 0 : pTexture;
    }
    return 0;
}
