// UI menu lookup, inventory tiles, skill exercise,
// race body parts, dialogue text, reference lists, weapons and leveled
// references.
#include <stdlib.h>
#include <mw/common.h>
#include <game/ui_id.h>

class Element {
public:
    ~Element();
    Element* CreateChild();
    void FUN_00589680(UI_ID id);   // make this a menu with the given id
    char m_pad00[0x14];
    UI_ID m_id;                  // +0x14
    char m_pad16[0x1C - 0x16];
    Element** m_ppChildrenBegin; // +0x1C
    Element** m_ppChildrenEnd;   // +0x20
};
extern Element* DAT_007d1c28;   // the main menu root

class MenuController;
class WorldController {
public:
    char m_pad000[0x2E4];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;

Element* UI_FindMenu(UI_ID id) {
    if (g_pWorldController && g_pWorldController->m_pMenuController) {
        Element* pRoot = DAT_007d1c28;
        for (Element** pp = pRoot->m_ppChildrenBegin; pp != pRoot->m_ppChildrenEnd; pp++) {
            if ((*pp)->m_id == id) return *pp;
        }
    }
    return 0;
}

Element* UI_CreateMenu(UI_ID id) {
    UI_FindMenu(id);
    Element* pMenu = DAT_007d1c28->CreateChild();
    pMenu->FUN_00589680(id);
    return pMenu;
}

class InventoryTile {
public:
    void* m_pItem;            // +0x00
    void* m_pItemData;        // +0x04
    char m_pad08[0x3C - 8];
    int m_iType;              // +0x3C
};

class InventoryData {
public:
    InventoryTile* FindTileExact(void* pItem, void* pItemData, int iType);
    char m_pad00[4];
    InventoryTile** m_ppTilesBegin;   // +0x04
    InventoryTile** m_ppTilesEnd;     // +0x08
};

InventoryTile* InventoryData::FindTileExact(void* pItem, void* pItemData, int iType) {
    for (InventoryTile** pp = m_ppTilesBegin; pp != m_ppTilesEnd; pp++) {
        if ((*pp)->m_pItem == pItem && (*pp)->m_pItemData == pItemData && (*pp)->m_iType == iType) return *pp;
    }
    return 0;
}

class MobilePlayer {
public:
    void ExerciseSkill(int iSkill, float fProgress);
    void FUN_0056bbe0(int iSkill);   // raise the skill when it has progressed enough
    char m_pad000[0x10];
    unsigned int m_uiActorFlags;   // +0x10
    char m_pad014[0x5F4 - 0x14];
    float m_afSkillProgress[27];   // +0x5F4
};

void MobilePlayer::ExerciseSkill(int iSkill, float fProgress) {
    bool bUnknown = (m_uiActorFlags >> 10) & 1;
    if (!bUnknown) {
        m_afSkillProgress[iSkill] += fProgress;
        if (m_afSkillProgress[iSkill] < 0.0f) m_afSkillProgress[iSkill] = 0.0f;
        FUN_0056bbe0(iSkill);
    }
}

class BodyPart;
class Race {
public:
    BodyPart* GetBodyPart(int iSex, int iFirstPerson, int iPart);
    char m_pad000[0xE8];
    BodyPart* m_apParts[2][2][15];   // +0xE8
};

BodyPart* Race::GetBodyPart(int iSex, int iFirstPerson, int iPart) {
    BodyPart* p = m_apParts[iSex][iFirstPerson][iPart];
    if (!p) {
        p = m_apParts[iSex][0][iPart];
        if (!p) p = m_apParts[0][0][iPart];
    }
    return p;
}

struct DialogueText {
    char* m_pcText;
    int m_iUnknown4;
    int m_iUnknown8;
};

class DialogueInfo {
public:
    void UnloadId();
    char m_pad00[0x10];
    DialogueText* m_pText;   // +0x10
};

void DialogueInfo::UnloadId() {
    if (m_pText) {
        free(m_pText->m_pcText);
        m_pText->m_pcText = 0;
        m_pText->m_iUnknown4 = 0;
        m_pText->m_iUnknown8 = 0;
        delete m_pText;
        m_pText = 0;
    }
}

class ListedReference {
public:
    char m_pad00[0x14];
    void* m_pList;               // +0x14
    char m_pad18[4];
    ListedReference* m_pPrev;    // +0x1C
    ListedReference* m_pNext;    // +0x20
};

class ReferenceList {
public:
    void Remove(ListedReference* pReference);
    void InsertAfter(ListedReference* pAfter, ListedReference* pReference);
    int m_iCount;                // +0x00
    ListedReference* m_pHead;    // +0x04
    ListedReference* m_pTail;    // +0x08
};

void ReferenceList::Remove(ListedReference* pReference) {
    if (pReference == m_pHead) m_pHead = m_pHead->m_pNext;
    if (pReference == m_pTail) m_pTail = m_pTail->m_pPrev;
    if (pReference->m_pPrev) pReference->m_pPrev->m_pNext = pReference->m_pNext;
    if (pReference->m_pNext) pReference->m_pNext->m_pPrev = pReference->m_pPrev;
    pReference->m_pList = 0;
    m_iCount--;
}

void ReferenceList::InsertAfter(ListedReference* pAfter, ListedReference* pReference) {
    pReference->m_pPrev = pAfter;
    if (pAfter) {
        pReference->m_pNext = pAfter->m_pNext;
        if (pAfter->m_pNext) pAfter->m_pNext->m_pPrev = pReference;
        pAfter->m_pNext = pReference;
    } else {
        pReference->m_pNext = 0;
    }
    if (!pReference->m_pNext) m_pTail = pReference;
    if (!pReference->m_pPrev) m_pHead = pReference;
    m_iCount++;
    pReference->m_pList = this;
}

class Animation {
public:
    virtual ~Animation();
};
class NonDynamicData {
public:
    char m_pad0000[0xB375];
    bool m_bB375;   // +0xB375
};
class DataHandler {
public:
    NonDynamicData* m_pNonDynamicData;
};
extern DataHandler* g_pDataHandler;

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
class BaseObject {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};
class Attachment {
public:
    int m_iType;           // +0x00
    Attachment* m_pNext;   // +0x04
    void* m_pData;         // +0x08
};
class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void FUN_004e9080(int iUnknown);
    void* GetLeveledBaseReference();
    void RemoveAttachment(Attachment* pAttachment);
    void DeleteDynamicLightAttachment();
    char m_pad00[0x28];
    BaseObject* m_pBaseObject;    // +0x28
    char m_pad2C[0x44 - 0x2C];
    Attachment* m_pAttachments;   // +0x44
};

void* Reference::GetLeveledBaseReference() {
    Attachment* p = GetAttachment(4);
    unsigned int uiType = m_pBaseObject->m_kType.FUN_004ee8b0();
    if ((uiType == 0x41455243 /* CREA */ || uiType == 0x4356454C /* LEVC */ || uiType == 0x5F43504E /* NPC_ */) && p) {
        return p->m_pData;
    }
    return 0;
}

// NOT MATCHING YET (0x004e4c10): right shape; the original keeps the
// attachment in edi and its type in esi (ours swaps them).
void Reference::RemoveAttachment(Attachment* pAttachment) {
    Attachment* pPrev = 0;
    for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == pAttachment->m_iType) {
            if (pPrev) {
                pPrev->m_pNext = pAttachment->m_pNext;
                delete pAttachment;
                return;
            }
            break;
        }
        pPrev = p;
    }
    m_pAttachments = pAttachment->m_pNext;
    delete pAttachment;
}

struct LightAttachmentData {
    ~LightAttachmentData();   // 0x0040a880 (folded with an NiPointer destructor)
    void* m_spLight;
};

// NOT MATCHING YET (0x004e50f0): inlines RemoveAttachment; the original saves
// edi only on the found path and loads the type before the loop.
void Reference::DeleteDynamicLightAttachment() {
    Attachment* p = GetAttachment(2);
    if (p) {
        LightAttachmentData* pData = (LightAttachmentData*)p->m_pData;
        if (pData) delete pData;
        RemoveAttachment(p);
    }
}

class MobileActor {
public:
    void UnreadyWeapon();
    char m_pad000[0x10];
    unsigned int m_uiActorFlags;   // +0x010
    Reference* m_pReference;       // +0x014
    char m_pad018[0x100 - 0x18];
    Animation* m_pWeaponAnimation; // +0x100
};

void MobileActor::UnreadyWeapon() {
    if (m_pWeaponAnimation) {
        delete m_pWeaponAnimation;
        m_pWeaponAnimation = 0;
    }
    m_uiActorFlags &= ~0x2000;
    if (m_pReference && !g_pDataHandler->m_pNonDynamicData->m_bB375) m_pReference->FUN_004e9080(1);
}

struct EquipmentStack {
    BaseObject* m_pObject;
};
class Clothing : public BaseObject {
public:
    char m_pad08[0xA8 - 8];
    signed char m_cSlot;   // +0xA8
};
class Armor : public BaseObject {
public:
    char m_pad08[0xA8 - 8];
    int m_iSlot;   // +0xA8
};
class ListNode {
public:
    char m_pad00[8];
    EquipmentStack* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};
class Actor {
public:
    EquipmentStack* GetEquippedWeapon();
    EquipmentStack* GetEquippedArmorBySlot(int iSlot);
    EquipmentStack* GetEquippedClothingBySlot(int iSlot);
    char m_pad00[0x58];
    StlList m_kEquipment;   // +0x58
};

EquipmentStack* Actor::GetEquippedWeapon() {
    for (ListNode* p = m_kEquipment.FUN_0047e710(); p; p = m_kEquipment.FUN_0047e720()) {
        EquipmentStack* pStack = p->m_pData;
        unsigned int uiType = pStack->m_pObject->m_kType.FUN_004ee8b0();
        if (uiType == 0x424F5250 /* PROB */ || uiType == 0x4B434F4C /* LOCK */ || uiType == 0x50414557 /* WEAP */) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedArmorBySlot(int iSlot) {
    for (ListNode* p = m_kEquipment.FUN_0047e710(); p; p = m_kEquipment.FUN_0047e720()) {
        EquipmentStack* pStack = p->m_pData;
        if (pStack->m_pObject->m_kType.FUN_004ee8b0() == 0x4F4D5241 /* ARMO */ && ((Armor*)pStack->m_pObject)->m_iSlot == iSlot) return pStack;
    }
    return 0;
}

EquipmentStack* Actor::GetEquippedClothingBySlot(int iSlot) {
    for (ListNode* p = m_kEquipment.FUN_0047e710(); p; p = m_kEquipment.FUN_0047e720()) {
        EquipmentStack* pStack = p->m_pData;
        if (pStack->m_pObject->m_kType.FUN_004ee8b0() == 0x544F4C43 /* CLOT */ && ((Clothing*)pStack->m_pObject)->m_cSlot == iSlot) return pStack;
    }
    return 0;
}
