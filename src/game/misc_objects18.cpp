// Cells by grid, inventory weight and armour body parts.
#include <stdlib.h>
#include <string.h>
#include <mw/common.h>

class Cell {
public:
    bool FUN_004e22f0();        // is interior
    void* FUN_004dbab0(unsigned int uiSourceID, int iUnknown);   // find a reference by source id
    int GetExteriorGridX();
    int GetExteriorGridY();
};
struct CellListNode {
    Cell* m_pCell;
};
class CellList {
public:
    CellListNode* FUN_004f1ab0();                   // first
    CellListNode* FUN_004d4270(CellListNode* p);    // next
};

class NonDynamicData {
public:
    Cell* GetCellByGrid(int iX, int iY);
    void* ResolveReferenceBySourceID(unsigned int uiSourceID);
    char m_pad0000[0xB264];
    CellList* m_pCells;   // +0xB264
};

Cell* NonDynamicData::GetCellByGrid(int iX, int iY) {
    CellListNode* p;
    for (p = m_pCells->FUN_004f1ab0(); p; p = m_pCells->FUN_004d4270(p)) {
        Cell* pCell = p->m_pCell;
        if (!pCell->FUN_004e22f0() && pCell->GetExteriorGridX() == iX && pCell->GetExteriorGridY() == iY) break;
    }
    if (p && p->m_pCell) return p->m_pCell;
    return 0;
}

// NOT MATCHING YET (0x004b9180): this and the id are in swapped registers
// (ebx/edi).
void* NonDynamicData::ResolveReferenceBySourceID(unsigned int uiSourceID) {
    CellListNode* p;
    for (p = m_pCells->FUN_004f1ab0(); p; p = m_pCells->FUN_004d4270(p)) {
        void* pReference = p->m_pCell->FUN_004dbab0(uiSourceID, 1);
        if (pReference) return pReference;
    }
    for (p = m_pCells->FUN_004f1ab0(); p; p = m_pCells->FUN_004d4270(p)) {
        void* pReference = p->m_pCell->FUN_004dbab0(uiSourceID, 0);
        if (pReference) return pReference;
    }
    return 0;
}

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class ItemObject {
public:
    MW_VSLOT8(0)
    virtual const char* GetObjectID();   // vtable +0x20
    MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15) MW_VSLOT(16) MW_VSLOT(17)
    MW_VSLOT8(2) MW_VSLOT8(3)
    MW_VSLOT(40) MW_VSLOT(41) MW_VSLOT(42) MW_VSLOT(43) MW_VSLOT(44) MW_VSLOT(45) MW_VSLOT(46)
    virtual float GetWeight();   // vtable +0x9C
    char m_pad04[4];
    unsigned int m_uiFlags;      // +0x08
};
struct ItemStack {
    int m_iCount;            // +0x00
    ItemObject* m_pObject;   // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    ItemStack* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};

class Inventory {
public:
    float CalculateContainedWeight();
    ItemStack* FindItemStack(ItemObject* pObject);
    unsigned int m_uiFlags;   // +0x00: bit 0 = objects resolved (else ids)
    StlList m_kItems;         // +0x04
};

float Inventory::CalculateContainedWeight() {
    float fWeight = 0.0f;
    if (!(m_uiFlags & 1)) return 0.0f;
    for (ListNode* p = m_kItems.FUN_0047e710(); p; p = m_kItems.FUN_0047e720()) {
        ItemStack* pStack = p->m_pData;
        ItemObject* pObject = pStack->m_pObject;
        bool bUnknown = (pObject->m_uiFlags >> 5) & 1;
        if (!bUnknown) fWeight += pObject->GetWeight() * abs(pStack->m_iCount);
    }
    return fWeight;
}

ItemStack* Inventory::FindItemStack(ItemObject* pObject) {
    if (m_uiFlags & 1) {
        for (ListNode* p = m_kItems.FUN_0047e710(); p; p = m_kItems.FUN_0047e720()) {
            ItemStack* pStack = p->m_pData;
            if (pStack->m_pObject == pObject) return pStack;
        }
        return 0;
    }
    for (ListNode* p = m_kItems.FUN_0047e710(); p; p = m_kItems.FUN_0047e720()) {
        ItemStack* pStack = p->m_pData;
        if (!_stricmp((const char*)pStack->m_pObject, pObject->GetObjectID())) return pStack;
    }
    return 0;
}

class BodyPartManager {
public:
    void FUN_00472ea0(int iLayer, int iPart, int iUnknown1, int iUnknown2);   // remove a body part
    void FUN_00473cb0(void* pItem, int iPart, void* pBodyPart, int iUnknown);   // set a body part
};
struct ArmorPart {
    signed char m_cPart;   // +0x00 (-1 = unused)
    char m_pad01[3];
    void* m_pMale;         // +0x04
    void* m_pFemale;       // +0x08
};

class Armor {
public:
    void SetupBodyParts(BodyPartManager* pManager, int iFemale, int iUnknown);
    char m_pad00[0x54];
    ArmorPart m_aParts[7];   // +0x54
};

// NOT MATCHING YET (0x004a1280): the original keeps a second pointer (to the
// female part) in ebp and reloads the last argument each time round.
void Armor::SetupBodyParts(BodyPartManager* pManager, int iFemale, int iUnknown) {
    for (int i = 0; i < 7; i++) {
        ArmorPart* pPart = &m_aParts[i];
        if (pPart->m_cPart != -1) {
            if (pPart->m_cPart == 0) pManager->FUN_00472ea0(0, 1, 1, 0);
            void* pBodyPart = (iFemale == 1 && pPart->m_pFemale) ? pPart->m_pFemale : pPart->m_pMale;
            pManager->FUN_00473cb0(this, pPart->m_cPart, pBodyPart, iUnknown);
        }
    }
}
