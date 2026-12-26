// TES3::LeveledCreature and LeveledItem: leveled lists (MWSE layouts).
#ifndef GAME_LEVELED_LIST_H
#define GAME_LEVELED_LIST_H

#include <game/iterated_list.h>
#include <game/object.h>


// An entry; the lists keep them sorted by level.
struct LeveledListNode {
    BaseObject* m_pObject;           // +0x00
    unsigned short m_usLevel;        // +0x04: compared unsigned (MWSE: short)
};
MW_ASSERT_SIZE(LeveledListNode, 0x08);

// An entry as read from the file, before its id is resolved.
struct LeveledListLoadEntry {
    char m_szID[32];                 // +0x00
    unsigned short m_usLevel;        // +0x20
};
MW_ASSERT_SIZE(LeveledListLoadEntry, 0x22);

// Level 0xFFFF removes the object at any level.
class LeveledCreature : public SceneObject {
public:
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004cf420
    LeveledCreature();                 // 0x004cf1a0
    virtual ~LeveledCreature();        // 0x004cf250
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004cf310
    virtual void Copy(BaseObject* pFrom, int iUnused);              // 0x24 (override): 0x004cf5c0
    virtual void ResolveInternalIDs(NonDynamicData* pData);          // 0xE0 (override): 0x004cf770
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x004cfa90
    BaseObject* Resolve();             // 0x004cf870: a creature for the player's level
    bool RemoveEntry(BaseObject* pCreature, unsigned short usLevel);   // 0x004cfc40
    bool InsertEntry(BaseObject* pCreature, unsigned short usLevel);   // 0x004cfcc0

    IteratedList* GetItemList() { return m_pItemList; }
    int GetItemCount() { return m_iItemCount; }
    unsigned int GetListFlags() { return m_uiFlags; }
    signed char GetChanceForNothing() { return m_cChanceForNothing; }

    IteratedList* m_pItemList;       // +0x34: LeveledListNode*
    int m_iItemCount;                // +0x38
    unsigned int m_uiFlags;          // +0x3C
    signed char m_cChanceForNothing; // +0x40
};
MW_ASSERT_OFFSET(LeveledCreature, m_pItemList, 0x34);
MW_ASSERT_SIZE(LeveledCreature, 0x44);

class LeveledItem : public PhysicalObject {
public:
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004d0780
    LeveledItem();                     // 0x004d0500
    virtual ~LeveledItem();            // 0x004d05b0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004d0670
    virtual void Copy(BaseObject* pFrom, int iUnused);              // 0x24 (override): 0x004d0920
    virtual void ResolveInternalIDs(NonDynamicData* pData);          // 0xE0 (override): 0x004d0ad0
    // An item for the player's level, or 0. Working name.
    BaseObject* PickItem();                                             // 0x004d0bd0
    bool RemoveEntry(BaseObject* pItem, unsigned short usLevel);       // 0x004d0e60
    bool InsertEntry(BaseObject* pItem, unsigned short usLevel);       // 0x004d0ee0

    IteratedList* GetItemList() { return m_pItemList; }
    int GetItemCount() { return m_iItemCount; }
    unsigned int GetListFlags() { return m_uiFlags; }
    signed char GetChanceForNothing() { return m_cChanceForNothing; }

    IteratedList* m_pItemList;       // +0x30: LeveledListNode*
    int m_iItemCount;                // +0x34
    unsigned int m_uiFlags;          // +0x38
    signed char m_cChanceForNothing; // +0x3C
};
MW_ASSERT_OFFSET(LeveledItem, m_pItemList, 0x30);
MW_ASSERT_SIZE(LeveledItem, 0x40);

#endif // GAME_LEVELED_LIST_H
