// TES3::Cell and the reference lists it keeps.
#ifndef GAME_CELL_H
#define GAME_CELL_H

#include <game/object.h>

class Cell;
class Reference;

class ReferenceList {
public:
    void FUN_004f1a40(Reference* pReference);   // adds a reference

    int m_iCount;            // +0x00
    Reference* m_pHead;      // +0x04
    Reference* m_pTail;      // +0x08
    Cell* m_pCell;           // +0x0C: the cell that owns the list
};
MW_ASSERT_SIZE(ReferenceList, 0x10);

class Cell : public BaseObject {
public:
    int GetExteriorGridX();
    void SetGridX(int iX);
    int GetExteriorGridY();
    void SetGridY(int iY);
    void InsertReference(Reference* pReference);

    char* m_pcName;                    // +0x10
    NiNode* m_pPickObjectsRoot;        // +0x14
    unsigned int m_uiCellFlags;        // +0x18: bit 0 interior, bit 1 has water
    // +0x1C..+0x2B: exterior cells keep these; interior cells reuse the
    // bytes for their ambient/sun/fog colours and fog density.
    unsigned int m_uiRegionMapColor;   // +0x1C
    void* m_pLandscape;                // +0x20
    int m_iGridX;                      // +0x24
    int m_iGridY;                      // +0x28
    NiNode* m_pStaticObjectsRoot;      // +0x2C
    ReferenceList m_kActors;           // +0x30
    ReferenceList m_kPersistentRefs;   // +0x40
    void* m_pMovedReferences;          // +0x50
    void* m_pMoveRefSourceIDs;         // +0x54
    ReferenceList m_kTemporaryRefs;    // +0x58
};
MW_ASSERT_OFFSET(Cell, m_uiCellFlags, 0x18);
MW_ASSERT_OFFSET(Cell, m_iGridX, 0x24);
MW_ASSERT_OFFSET(Cell, m_kActors, 0x30);
MW_ASSERT_OFFSET(Cell, m_kPersistentRefs, 0x40);
MW_ASSERT_OFFSET(Cell, m_kTemporaryRefs, 0x58);

#endif // GAME_CELL_H
