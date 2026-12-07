// TES3::Cell and the reference lists it keeps.
#ifndef GAME_CELL_H
#define GAME_CELL_H

#include <game/iterated_list.h>
#include <game/object.h>

class Cell;
class Reference;
class Region;

// An intrusive list: the references link through Object's
// m_pPreviousInCollection/m_pNextInCollection and point back at the list
// through m_pOwningCollection. NonDynamicData's list of every object uses the
// same functions.
class ReferenceList {
public:
    void Remove(Reference* pReference);                       // 0x004f19a0
    void InsertAfter(Reference* pAfter, Reference* pReference);   // 0x004f19f0
    void PushBack(Reference* pReference);                     // 0x004f1a40
    void Clear();                                             // 0x004f1a60
    Reference* GetNext(Reference* pReference);                // 0x004f1aa0
    Reference* GetHead();                                     // 0x004f1ab0

    int m_iCount;            // +0x00
    Reference* m_pHead;      // +0x04
    Reference* m_pTail;      // +0x08
    Cell* m_pCell;           // +0x0C: the cell that owns the list
};
MW_ASSERT_SIZE(ReferenceList, 0x10);

// What Cell::FUN_004e2790 returns; it draws the cell's border lines. Not
// identified yet.
class CellBorderHost {
public:
    void FUN_004ce0e0(unsigned char ucShow);   // shows or hides the borders
};

class Cell : public BaseObject {
public:
    void FUN_004dc030(Reference* pReference);   // 0x004dc030
    CellBorderHost* FUN_004e2790();
    void FUN_004e3550(void* pUnknown);
    void SetModified(bool bModified);                         // 0x004e1cf0: flag 0x8
    bool IsInterior();                                        // 0x004e22f0
    // The first persistent, temporary or actor reference.
    Reference* GetFirstReference();                           // 0x004dbb80
    // Searches the actor, persistent and temporary lists; with bSkipDeleted
    // a match flagged deleted is passed over.
    Reference* GetReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted);   // 0x004dbab0
    virtual void SetName(const char* pcName);                 // 0x10C (override): 0x004e25e0
    // Working name: the region of an exterior cell (and of an interior cell
    // flagged to behave like one).
    Region* GetRegion();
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
    IteratedList m_kAllSourceMods;     // +0x68
    void* m_pFogOfWarData;             // +0x7C
    TES3File* m_pLastModifyingFile;    // +0x80
    void* m_pMappingVisuals;           // +0x84
    IteratedList* m_pMapNotes;         // +0x88
    void* m_pPathGrid;                 // +0x8C
    union {
        float m_fWaterLevel;           // interiors
        Region* m_pRegion;             // exteriors
    };                                 // +0x90
};
MW_ASSERT_OFFSET(Cell, m_uiCellFlags, 0x18);
MW_ASSERT_OFFSET(Cell, m_iGridX, 0x24);
MW_ASSERT_OFFSET(Cell, m_kActors, 0x30);
MW_ASSERT_OFFSET(Cell, m_kPersistentRefs, 0x40);
MW_ASSERT_OFFSET(Cell, m_kTemporaryRefs, 0x58);
MW_ASSERT_OFFSET(Cell, m_pMapNotes, 0x88);
MW_ASSERT_SIZE(Cell, 0x94);

#endif // GAME_CELL_H
