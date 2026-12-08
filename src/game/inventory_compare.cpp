// The order of the inventory tiles: tiles with flag 4, then flag 8, then by
// kind of item, then by name.
#include <string.h>
#include <game/inventory_data.h>
#include <game/object.h>
#include <game/world_controller.h>

static inline int GetKind(BaseObject* pObject) {
    return pObject->m_kObjectType.Get();
}

// The argument order decides which kind VC6 fetches first.
static inline bool IsKindAfter(BaseObject* pOther, BaseObject* pObject) {
    return pObject->m_kObjectType.Get() > pOther->m_kObjectType.Get();
}

static inline bool IsKindBefore(BaseObject* pOther, BaseObject* pObject) {
    return pObject->m_kObjectType.Get() < pOther->m_kObjectType.Get();
}

bool CompareInventoryTiles(InventoryTile* pLeft, InventoryTile* pRight) {
    if ((pLeft->m_uiFlags & 4) && !(pRight->m_uiFlags & 4)) return true;
    if (!(pLeft->m_uiFlags & 4) && (pRight->m_uiFlags & 4)) return false;
    if ((pLeft->m_uiFlags & 8) && !(pRight->m_uiFlags & 8)) return true;
    if (!(pLeft->m_uiFlags & 8) && (pRight->m_uiFlags & 8)) return false;
    int iLeft = GetKind(pLeft->m_pItem);
    int iRight = GetKind(pRight->m_pItem);
    if (iLeft == 'PAEW' && iRight != 'PAEW') return true;
    if (iLeft != 'PAEW' && iRight == 'PAEW') return false;
    if (iLeft == 'OMMA' && iRight != 'OMMA') return true;
    if (iLeft != 'OMMA' && iRight == 'OMMA') return false;
    if (iLeft == 'OMRA' && iRight != 'OMRA') return true;
    if (iLeft != 'OMRA' && iRight == 'OMRA') return false;
    if (iLeft == 'TOLC' && iRight != 'TOLC') return true;
    if (iLeft != 'TOLC' && iRight == 'TOLC') return false;
    if (iLeft == 'HCNE' && iRight != 'HCNE') return true;
    if (iLeft != 'HCNE' && iRight == 'HCNE') return false;
    if (iLeft == 'HCLA' && iRight != 'HCLA') return true;
    if (iLeft != 'HCLA' && iRight == 'HCLA') return false;
    if (iLeft == 'RGNI' && iRight != 'RGNI') return true;
    if (iLeft != 'RGNI' && iRight == 'RGNI') return false;
    if (iLeft == 'APPA' && iRight != 'APPA') return true;
    if (iLeft != 'APPA' && iRight == 'APPA') return false;
    if (IsKindAfter(pRight->m_pItem, pLeft->m_pItem)) return true;
    if (IsKindBefore(pRight->m_pItem, pLeft->m_pItem)) return false;
    return strcmp(pLeft->m_pItem->GetName(), pRight->m_pItem->GetName()) < 0;
}

bool InventoryTile::IsSortedBefore(InventoryTile* pOther) {
    if ((m_uiFlags & 4) && !(pOther->m_uiFlags & 4)) return true;
    if (!(m_uiFlags & 4) && (pOther->m_uiFlags & 4)) return false;
    if ((m_uiFlags & 8) && !(pOther->m_uiFlags & 8)) return true;
    if (!(m_uiFlags & 8) && (pOther->m_uiFlags & 8)) return false;
    if (!pOther->m_pItem) {
        g_pWorldController->m_pInventoryData->RemoveTile(pOther, true);
        return false;
    }
    if (!m_pItem) {
        g_pWorldController->m_pInventoryData->RemoveTile(this, true);
        return false;
    }
    int iLeft = GetKind(m_pItem);
    int iRight = GetKind(pOther->m_pItem);
    if (iLeft == 'PAEW' && iRight != 'PAEW') return true;
    if (iLeft != 'PAEW' && iRight == 'PAEW') return false;
    if (iLeft == 'OMMA' && iRight != 'OMMA') return true;
    if (iLeft != 'OMMA' && iRight == 'OMMA') return false;
    if (iLeft == 'OMRA' && iRight != 'OMRA') return true;
    if (iLeft != 'OMRA' && iRight == 'OMRA') return false;
    if (iLeft == 'TOLC' && iRight != 'TOLC') return true;
    if (iLeft != 'TOLC' && iRight == 'TOLC') return false;
    if (iLeft == 'HCNE' && iRight != 'HCNE') return true;
    if (iLeft != 'HCNE' && iRight == 'HCNE') return false;
    if (iLeft == 'HCLA' && iRight != 'HCLA') return true;
    if (iLeft != 'HCLA' && iRight == 'HCLA') return false;
    if (iLeft == 'RGNI' && iRight != 'RGNI') return true;
    if (iLeft != 'RGNI' && iRight == 'RGNI') return false;
    if (iLeft == 'APPA' && iRight != 'APPA') return true;
    if (iLeft != 'APPA' && iRight == 'APPA') return false;
    if (IsKindAfter(pOther->m_pItem, m_pItem)) return true;
    if (IsKindBefore(pOther->m_pItem, m_pItem)) return false;
    return strcmp(m_pItem->GetName(), pOther->m_pItem->GetName()) < 0;
}
