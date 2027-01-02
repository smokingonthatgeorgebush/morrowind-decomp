// Landscape::BlendTextureAt: blends the texture of a shape with those next to it.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/land_texture.h>
#include <game/landscape_geometry.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/tri_shape.h>

#define SHAPE_SIZE 512.0f

enum { SQUARES_PER_SIDE = 4, SHAPES_PER_SIDE = 4 };

// Landscape::GetTextureAt, expanded in place.
static inline LandTexture* TextureAt(Landscape* pLand, const LandPoint* pPoint) {
    int iTexture = pLand->m_aasTextures[pPoint->m_iSquare][pPoint->m_iShape];
    if (iTexture != -1) {
        IteratedList* pTextures = g_pDataHandler->GetNonDynamicData()->m_pLandTextures;
        LandTexture* pTexture = (LandTexture*)pTextures->GetAt(iTexture)->m_pData;
        return pTexture->GetDeleted() ? 0 : pTexture;
    }
    return 0;
}

static inline NiPoint3 Sum(const NiPoint3& kA, const NiPoint3& kB) {
    return NiPoint3(kA.x + kB.x, kA.y + kB.y, kA.z + kB.z);
}

static inline void RemoveFrom(PropertyList& kProperties, NiProperty* pProperty) { kProperties.Remove(pProperty); }

static inline void RemoveProperty(NiAVObject* pObject, NiProperty* pProperty) {
    RemoveFrom(NODE_PROPERTIES(pObject)->m_kProperties, pProperty);
}

// The texture at a position, or null outside the cell.
static inline LandTexture* TextureAtPosition(Landscape* pLand, const NiPoint3* pPosition) {
    LandPoint kPoint;
    if (!pLand->FindPoint(&kPoint, pPosition, false)) return 0;
    return TextureAt(pLand, &kPoint);
}

// The same where the original calls GetTextureAt.
static inline LandTexture* CallTextureAtPosition(Landscape* pLand, const NiPoint3* pPosition) {
    LandPoint kPoint;
    if (!pLand->FindPoint(&kPoint, pPosition, false)) return 0;
    return pLand->GetTextureAt(&kPoint);
}

void Landscape::BlendTextureAt(const LandPoint* pPoint, Landscape** ppNeighbours) {   // 0x004cd460
    if (!(m_uiDataFlags & LAND_HAS_SHAPES)) return;
    Landscape* pNorthLand = 0;
    Landscape* pWestLand = 0;
    Landscape* pNorthWestLand = 0;
    if (!ppNeighbours) {
        if (pPoint->m_iSquare >= LAND_SQUARES - SQUARES_PER_SIDE && pPoint->m_iShape >= LAND_SHAPES - SHAPES_PER_SIDE) {
            Cell* pCell = g_pDataHandler->GetNonDynamicData()->GetCellByGrid(m_iGridX, m_iGridY + 1);
            if (pCell) pNorthLand = pCell->GetOrCreateLandscape();
        }
        if (pPoint->m_iSquare % SQUARES_PER_SIDE == 0 && pPoint->m_iShape % SHAPES_PER_SIDE == 0) {
            Cell* pCell = g_pDataHandler->GetNonDynamicData()->GetCellByGrid(m_iGridX - 1, m_iGridY);
            if (pCell) pWestLand = pCell->GetOrCreateLandscape();
        }
        if (pNorthLand) {
            if (pWestLand) {
                Cell* pCell = g_pDataHandler->GetNonDynamicData()->GetCellByGrid(m_iGridX - 1, m_iGridY + 1);
                if (pCell) pNorthWestLand = pCell->GetOrCreateLandscape();
            } else {
                pNorthWestLand = pNorthLand;
            }
        } else if (pWestLand) {
            pNorthWestLand = pWestLand;
        }
    } else {
        if (pPoint->m_iSquare >= LAND_SQUARES - SQUARES_PER_SIDE && pPoint->m_iShape >= LAND_SHAPES - SHAPES_PER_SIDE) {
            pNorthLand = ppNeighbours[1];
        }
        if (pPoint->m_iSquare % SQUARES_PER_SIDE == 0 && pPoint->m_iShape % SHAPES_PER_SIDE == 0) pWestLand = ppNeighbours[3];
        if (pNorthLand) {
            if (pWestLand) {
                pNorthWestLand = ppNeighbours[0];
            } else {
                pNorthWestLand = pNorthLand;
            }
        } else if (pWestLand) {
            pNorthWestLand = pWestLand;
        }
    }

    NiPoint3 kLand;
    kLand = NODE_TRANSFORM(m_spSceneNode)->GetWorldPosition();
    NiPoint3 kNorth = Sum(kLand, NiPoint3(pPoint->m_fInCellX, pPoint->m_fInCellY + SHAPE_SIZE, 0.0f));
    NiPoint3 kWest = Sum(kLand, NiPoint3(pPoint->m_fInCellX - SHAPE_SIZE, pPoint->m_fInCellY, 0.0f));
    NiPoint3 kNorthWest = Sum(kLand, NiPoint3(pPoint->m_fInCellX - SHAPE_SIZE, pPoint->m_fInCellY + SHAPE_SIZE, 0.0f));

    LandTexture* pTexture = TextureAt(this, pPoint);
    LandTexture* pBlended = 0;
    TriShape* pShape = (TriShape*)NODE_CHILDREN(m_apSquareNodes[pPoint->m_iSquare])->GetAt(pPoint->m_iShape);
    TriShapeData* pData = pShape->m_pData;
    PackedColor* pColors = pData->m_pColors;

    LandTexture* pNorth = pNorthLand ? TextureAtPosition(pNorthLand, &kNorth) : TextureAtPosition(this, &kNorth);
    LandTexture* pWest = pWestLand ? CallTextureAtPosition(pWestLand, &kWest) : TextureAtPosition(this, &kWest);
    LandTexture* pNorthWest = pNorthWestLand ? CallTextureAtPosition(pNorthWestLand, &kNorthWest) : TextureAtPosition(this, &kNorthWest);

    // The alpha of a vertex says how much of the other texture shows there. The shape has 5x5 vertices: 20 to 24 are
    // its north edge, and every fifth one from 0 its west edge.
    for (int i = 0; i < LAND_SHAPE_VERTICES; i++) pColors[i].SetAlpha(0);
    bool bBlend = false;
    NiProperty* pProperty = pShape->GetProperty(PROPERTY_TEXTURING);
    while (pProperty) {
        RemoveProperty(pShape, pProperty);
        pProperty = pShape->GetProperty(PROPERTY_TEXTURING);
    }

    if (!pNorth && !pWest && !pNorthWest) {   // blended into the default texture
        if (!pTexture) return;
        bBlend = true;
        pColors[20].SetAlpha(255);
        pColors[21].SetAlpha(255);
        pColors[22].SetAlpha(255);
        pColors[23].SetAlpha(255);
        pColors[24].SetAlpha(255);
        pColors[19].SetAlpha(127);
        pColors[18].SetAlpha(127);
        pColors[17].SetAlpha(127);
        pColors[16].SetAlpha(255);
        pColors[11].SetAlpha(127);
        pColors[6].SetAlpha(127);
        pColors[1].SetAlpha(127);
        pColors[15].SetAlpha(255);
        pColors[10].SetAlpha(255);
        pColors[5].SetAlpha(255);
        pColors[0].SetAlpha(255);
    } else {
        if (pNorth != pTexture) {
            pBlended = pNorth;
            bBlend = true;
            pColors[20].SetAlpha(255);
            pColors[21].SetAlpha(255);
            pColors[22].SetAlpha(255);
            pColors[23].SetAlpha(255);
            pColors[24].SetAlpha(255);
            pColors[19].SetAlpha(127);
            pColors[18].SetAlpha(127);
            pColors[17].SetAlpha(127);
            pColors[16].SetAlpha(127);
            pColors[15].SetAlpha(127);
        }
        if (pWest != pTexture) {
            if (!bBlend) {
                pBlended = pWest;
                bBlend = true;
                pColors[0].SetAlpha(255);
                pColors[5].SetAlpha(255);
                pColors[10].SetAlpha(255);
                pColors[15].SetAlpha(255);
                pColors[20].SetAlpha(255);
                pColors[1].SetAlpha(127);
                pColors[6].SetAlpha(127);
                pColors[11].SetAlpha(127);
                pColors[16].SetAlpha(127);
                pColors[21].SetAlpha(127);
            } else if (pBlended == pWest) {
                pColors[0].SetAlpha(255);
                pColors[5].SetAlpha(255);
                pColors[10].SetAlpha(255);
                pColors[15].SetAlpha(255);
                pColors[20].SetAlpha(255);
                pColors[1].SetAlpha(127);
                pColors[6].SetAlpha(127);
                pColors[11].SetAlpha(127);
                pColors[16].SetAlpha(127);
                pColors[21].SetAlpha(255);
            } else {
                pColors[15].SetAlpha(0);
                pColors[20].SetAlpha(255);
                pColors[16].SetAlpha(127);
                pColors[21].SetAlpha(255);
            }
        }
        if (!bBlend && pNorthWest != pTexture) {
            pBlended = pNorthWest;
            bBlend = true;
            pColors[20].SetAlpha(255);
            pColors[21].SetAlpha(127);
            pColors[15].SetAlpha(127);
            pColors[16].SetAlpha(0);
        } else if (pBlended == pNorthWest) {
            if (pBlended == pWest && pBlended != pNorth) {
                pColors[20].SetAlpha(255);
                pColors[21].SetAlpha(127);
                pColors[15].SetAlpha(255);
                pColors[16].SetAlpha(127);
            } else if (pBlended != pWest && pBlended == pNorth) {
                pColors[20].SetAlpha(255);
                pColors[21].SetAlpha(255);
                pColors[15].SetAlpha(127);
                pColors[16].SetAlpha(127);
            } else if (pBlended == pWest && pBlended == pNorth) {
                pColors[20].SetAlpha(255);
                pColors[21].SetAlpha(255);
                pColors[15].SetAlpha(255);
                pColors[16].SetAlpha(127);
            }
        } else {
            if (pBlended == pWest && pBlended != pNorth) {
                pColors[20].SetAlpha(0);
                pColors[21].SetAlpha(0);
                pColors[15].SetAlpha(127);
                pColors[16].SetAlpha(0);
            } else if (pBlended != pWest && pBlended == pNorth) {
                pColors[20].SetAlpha(0);
                pColors[21].SetAlpha(127);
                pColors[15].SetAlpha(0);
                pColors[16].SetAlpha(0);
            } else if (pBlended == pWest && pBlended == pNorth) {
                if (pNorthWest == pTexture) {
                    pColors[20].SetAlpha(0);
                    pColors[21].SetAlpha(127);
                    pColors[15].SetAlpha(127);
                    pColors[16].SetAlpha(127);
                } else {
                    pColors[20].SetAlpha(127);
                    pColors[21].SetAlpha(127);
                    pColors[15].SetAlpha(127);
                    pColors[16].SetAlpha(127);
                }
            }
        }
    }

    if (bBlend) {
        if (!pTexture) pTexture = g_pDefaultLandTexture;
        if (!pBlended) pBlended = g_pDefaultLandTexture;
        if (!pBlended->GetDeleted()) NODE_PROPERTIES(pShape)->AttachProperty(pTexture->GetProperty(pBlended));
    } else if (pTexture && pTexture != g_pDefaultLandTexture) {
        NODE_PROPERTIES(pShape)->AttachProperty(pTexture->GetProperty(0));
    }
    pShape->UpdateProperties();
    pShape->UpdateEffects();
    pShape->m_pData->MarkChanged();
}
