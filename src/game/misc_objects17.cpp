// Heap string slots, temporary sounds, cell borders, leveled lists and spell
// projectiles hitting terrain.
#include <string.h>
#include <mw/common.h>

void TES3_SetStringSlot(char** ppcSlot, const char* pcValue) {
    if (*ppcSlot == pcValue) return;
    if (*ppcSlot) delete *ppcSlot;
    if (pcValue && *pcValue) {
        *ppcSlot = new char[strlen(pcValue) + 1];
        strcpy(*ppcSlot, pcValue);
    } else {
        *ppcSlot = 0;
    }
}

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
class Reference {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};
class Sound;
class NonDynamicData {
public:
    Sound* FUN_004ba7a0(const char* pcId);   // find a sound
};
void FUN_00477400(const char* pcFormat, ...);   // log

class CellNode {
public:
    void FUN_004ce0e0(unsigned char ucShow);   // show or hide the cell border
};
class CellObject {
public:
    CellNode* FUN_004e2790();   // the cell's scene node
};
struct ExteriorCellData {
    int m_iLoaded;          // +0x00
    CellObject* m_pCell;    // +0x04
};

class DataHandler {
public:
    Sound* AddSoundById(const char* pcId, Reference* pReference, int iUnknown1, int iUnknown2, int iUnknown3, int iUnused);
    void FUN_0048bd40(Sound* pSound, Reference* pReference, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5);
    void SetDisplayCellBorders(bool bShow);
    NonDynamicData* m_pNonDynamicData;       // +0x0000
    ExteriorCellData* m_apExteriorCells[9];  // +0x0004
    char m_pad0028[0xAC - 0x28];
    void* m_pInteriorCell;                   // +0x00AC
    char m_pad00B0[0xB4E4 - 0xB0];
    bool m_bShowCellBorders;                 // +0xB4E4
};
extern DataHandler* g_pDataHandler;

Sound* DataHandler::AddSoundById(const char* pcId, Reference* pReference, int iUnknown1, int iUnknown2, int iUnknown3, int) {
    if (pReference && pReference->m_kType.FUN_004ee8b0() != 0x52464552 /* REFR */) {
        FUN_00477400("Trying to AddTmpSound with invalid reference!");
        return 0;
    }
    NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
    Sound* pSound = pNDD->FUN_004ba7a0(pcId);
    if (pSound) FUN_0048bd40(pSound, pReference, iUnknown1, iUnknown2, iUnknown3, 0, 0);
    return pSound;
}

void DataHandler::SetDisplayCellBorders(bool bShow) {
    if (m_bShowCellBorders != bShow) {
        m_bShowCellBorders = bShow;
        if (m_pNonDynamicData && !m_pInteriorCell) {
            for (int y = 0; y < 3; y++) {
                for (int x = 0; x < 3; x++) {
                    ExteriorCellData* pData = m_apExteriorCells[y * 3 + x];
                    if (pData->m_iLoaded == 1 && pData->m_pCell) {
                        CellNode* pNode = pData->m_pCell->FUN_004e2790();
                        if (pNode) pNode->FUN_004ce0e0(m_bShowCellBorders);
                    }
                }
            }
        }
    }
}

struct LeveledEntry {
    void* m_pObject;           // +0x00
    unsigned short m_usLevel;  // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    LeveledEntry* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
    void FUN_0047e4d0(LeveledEntry* pEntry, int iIndex);   // insert at
    void FUN_0047e610(ListNode* pNode);   // remove
};

class LeveledCreature {
public:
    bool InsertEntry(void* pCreature, unsigned short usLevel);
    bool RemoveEntry(void* pCreature, unsigned short usLevel);
    char m_pad00[0x34];
    StlList* m_pEntries;   // +0x34
};

bool LeveledCreature::RemoveEntry(void* pCreature, unsigned short usLevel) {
    bool bRemoved = false;
    bool bAnyLevel = (usLevel == 0xFFFF);
    for (ListNode* p = m_pEntries->FUN_0047e710(); p; p = m_pEntries->FUN_0047e720()) {
        LeveledEntry* pEntry = p->m_pData;
        if ((pEntry->m_usLevel == usLevel || bAnyLevel) && pEntry->m_pObject == pCreature) {
            delete pEntry;
            m_pEntries->FUN_0047e610(p);
            bRemoved = true;
        }
        if (pEntry->m_usLevel > usLevel && !bAnyLevel) break;
    }
    return bRemoved;
}

bool LeveledCreature::InsertEntry(void* pCreature, unsigned short usLevel) {
    int iIndex = 0;
    for (ListNode* p = m_pEntries->FUN_0047e710(); p; p = m_pEntries->FUN_0047e720()) {
        LeveledEntry* pEntry = p->m_pData;
        if (pEntry->m_usLevel == usLevel && pEntry->m_pObject == pCreature) return false;
        if (pEntry->m_usLevel > usLevel) break;
        iIndex++;
    }
    LeveledEntry* pEntry = new LeveledEntry;
    pEntry->m_usLevel = usLevel;
    pEntry->m_pObject = pCreature;
    m_pEntries->FUN_0047e4d0(pEntry, iIndex);
    return true;
}

class LeveledItem {
public:
    bool InsertEntry(void* pItem, unsigned short usLevel);
    bool RemoveEntry(void* pItem, unsigned short usLevel);
    char m_pad00[0x30];
    StlList* m_pEntries;   // +0x30
};

bool LeveledItem::RemoveEntry(void* pItem, unsigned short usLevel) {
    bool bRemoved = false;
    bool bAnyLevel = (usLevel == 0xFFFF);
    for (ListNode* p = m_pEntries->FUN_0047e710(); p; p = m_pEntries->FUN_0047e720()) {
        LeveledEntry* pEntry = p->m_pData;
        if ((pEntry->m_usLevel == usLevel || bAnyLevel) && pEntry->m_pObject == pItem) {
            delete pEntry;
            m_pEntries->FUN_0047e610(p);
            bRemoved = true;
        }
        if (pEntry->m_usLevel > usLevel && !bAnyLevel) break;
    }
    return bRemoved;
}

bool LeveledItem::InsertEntry(void* pItem, unsigned short usLevel) {
    int iIndex = 0;
    for (ListNode* p = m_pEntries->FUN_0047e710(); p; p = m_pEntries->FUN_0047e720()) {
        LeveledEntry* pEntry = p->m_pData;
        if (pEntry->m_usLevel == usLevel && pEntry->m_pObject == pItem) return false;
        if (pEntry->m_usLevel > usLevel) break;
        iIndex++;
    }
    LeveledEntry* pEntry = new LeveledEntry;
    pEntry->m_usLevel = usLevel;
    pEntry->m_pObject = pItem;
    m_pEntries->FUN_0047e4d0(pEntry, iIndex);
    return true;
}

struct CollisionData {
    char m_ac[0x40];
};
struct MagicSourceInstance {
    void FUN_005175c0(CollisionData* pCollision);   // the projectile hit something
};
class MagicInstanceController {
public:
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);
};
class WorldController {
public:
    char m_pad00[0x70];
    MagicInstanceController* m_pMagicInstances;   // +0x70
};
extern WorldController* g_pWorldController;

class FlagsReference {
public:
    char m_pad00[8];
    unsigned int m_uiFlags;   // +0x08
};

#define MW_VSLOT(n) virtual void V##n();
class SpellProjectile {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27)
    virtual void V28(int iUnknown);   // vtable +0x70
    bool IsActive() {
        bool bActive = (m_uiActorFlags >> 2) & 1;
        if (bActive && m_pReference) {
            bool bDisabled = (m_pReference->m_uiFlags >> 11) & 1;
            if (bDisabled) bActive = false;
        }
        return bActive;
    }
    bool OnTerrainCollision(int iCollision);
    char m_pad04[0x10 - 4];
    unsigned int m_uiActorFlags;    // +0x10
    FlagsReference* m_pReference;   // +0x14
    CollisionData* m_pCollisions;   // +0x18
    char m_pad1C[0x88 - 0x1C];
    bool m_bExpire;                 // +0x88
    char m_pad89[0xAC - 0x89];
    unsigned int m_uiSerial;        // +0xAC
};

// NOT MATCHING YET (0x00574e40): the inlined IsActive keeps its flag in al and
// tests it again after the reference check; ours spills it to the stack.
bool SpellProjectile::OnTerrainCollision(int iCollision) {
    if (!IsActive()) return false;
    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstances->GetInstanceFromSerial(m_uiSerial);
    if (pInstance) pInstance->FUN_005175c0(&m_pCollisions[iCollision]);
    V28(0);
    m_bExpire = true;
    return true;
}
