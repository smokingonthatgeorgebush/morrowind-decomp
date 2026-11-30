// Dialogue messages, body parts, references, the player, projectiles, UI
// parents, the thread-safe string buffer, equipment and dialogue lookup.
#include <windows.h>
#include <stdlib.h>
#include <mw/common.h>
#include <game/ui_id.h>

extern UI_ID g_idMenuDialog;
class Element;
Element* FUN_00595370(UI_ID id);   // find a menu
void FUN_005c00d0(Element* pMenu, const char* pcText, int iUnknown1, int iUnknown2);

void ShowDialogueMessage(const char* pcText, int iUnknown1, int iUnknown2) {
    Element* pMenu = FUN_00595370(g_idMenuDialog);
    FUN_005c00d0(pMenu, pcText, iUnknown1, iUnknown2);
}

class BodyPartObject {
public:
    char m_pad00[0x10];
    void* m_pBaseNode;   // +0x10
};
struct ActiveBodyPart {
    void* m_pItem;                 // +0x00
    BodyPartObject* m_pBodyPart;   // +0x04
    char m_pad08[8];
};

class BodyPartManager {
public:
    void RemoveEquippedLayers();
    void FUN_00472ea0(int iLayer, int iPart, int iUnknown1, int iUnknown2);
    void* GetActiveBodyPartBaseNode(int iLayer, int iPart);
    ActiveBodyPart* GetActiveBodyPartForItem(void* pItem);
    char m_pad000[0x57C];
    ActiveBodyPart m_aActive[3][27];   // +0x57C
};

void BodyPartManager::RemoveEquippedLayers() {
    for (int iLayer = 1; iLayer < 3; iLayer++) {
        for (int iPart = 0; iPart < 27; iPart++) FUN_00472ea0(iLayer, iPart, 1, 0);
    }
}

void* BodyPartManager::GetActiveBodyPartBaseNode(int iLayer, int iPart) {
    BodyPartObject* p = m_aActive[iLayer][iPart].m_pBodyPart;
    if (p && p != (BodyPartObject*)-1) return p->m_pBaseNode;
    return 0;
}

ActiveBodyPart* BodyPartManager::GetActiveBodyPartForItem(void* pItem) {
    if (pItem) {
        for (int iLayer = 1; iLayer < 3; iLayer++) {
            for (int iPart = 0; iPart < 27; iPart++) {
                if (m_aActive[iLayer][iPart].m_pItem == pItem || (void*)m_aActive[iLayer][iPart].m_pBodyPart == pItem) return &m_aActive[iLayer][iPart];
            }
        }
    }
    return 0;
}

class Attachment {
public:
    int m_iType;           // +0x00
    Attachment* m_pNext;   // +0x04
    void* m_pData;         // +0x08
};
struct LightAttachmentData {
    void* m_pLight;   // +0x00
};
void FUN_004d3360(void* pLight);   // detach a dynamic light from the nodes it affects

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void DetachDynamicLightFromAffectedNodes();
    char m_pad00[0x44];
    Attachment* m_pAttachments;   // +0x44
};

void Reference::DetachDynamicLightFromAffectedNodes() {
    Attachment* p = GetAttachment(2);
    if (p) {
        void* pLight = ((LightAttachmentData*)p->m_pData)->m_pLight;
        if (pLight) FUN_004d3360(pLight);
    }
}

class Unknown51e150 {
public:
    void FUN_0051e150();
    void FUN_0051c1e0(void* pUnknown1, void* pUnknown2, float fUnknown1, float fUnknown2, int iUnknown);   // splash
};
class DataHandler {
public:
    char m_pad0000[0xB4EC];
    Unknown51e150* m_pB4EC;          // +0xB4EC
    char m_padB4F0[0xB4FC - 0xB4F0];
    DWORD m_dwLoadingThreadId;       // +0xB4FC
};
extern DataHandler* g_pDataHandler;

class MobilePlayer {
public:
    void WakeUp();
    char m_pad000[0x5B9];
    bool m_bSleeping;          // +0x5B9
    bool m_bWaiting;           // +0x5BA
    bool m_bRestingUnknown;    // +0x5BB
    char m_pad5BC[0x5EC - 0x5BC];
    int m_iRestHours;          // +0x5EC
};

void MobilePlayer::WakeUp() {
    m_iRestHours = 0;
    m_bSleeping = false;
    m_bRestingUnknown = false;
    m_bWaiting = false;
    g_pDataHandler->m_pB4EC->FUN_0051e150();
}

#define MW_VSLOT(n) virtual void V##n();
struct CollisionData {
    char m_pad00[0x14];
    void* m_p14;   // +0x14
    void* m_p18;   // +0x18
    char m_pad1C[0x40 - 0x1C];
};
class MobileProjectile {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27)
    virtual void V28(int iUnknown);   // vtable +0x70
    bool OnTerrainCollision(int iCollision);
    bool OnWaterCollision(int iCollision);
    void FUN_00573670(CollisionData* pCollision);
    char m_pad04[0x18 - 4];
    CollisionData* m_pCollisions;   // +0x18
    char m_pad1C[0x88 - 0x1C];
    bool m_bExpire;                 // +0x88
};

bool MobileProjectile::OnTerrainCollision(int iCollision) {
    FUN_00573670(&m_pCollisions[iCollision]);
    V28(0);
    m_bExpire = true;
    return true;
}

bool MobileProjectile::OnWaterCollision(int iCollision) {
    CollisionData* pCollision = &m_pCollisions[iCollision];
    FUN_00573670(pCollision);
    g_pDataHandler->m_pB4EC->FUN_0051c1e0(pCollision->m_p14, pCollision->m_p18, 1.0f, 1.0f, 0);
    V28(0);
    m_bExpire = true;
    return true;
}

class Element;
extern Element* DAT_007d1c28;   // the main menu root
extern Element* DAT_007d1c74;   // the help-menu root

class Element {
public:
    Element* GetTopLevelParent();
    char m_pad00[0x28];
    Element* m_pParent;   // +0x28
};

Element* Element::GetTopLevelParent() {
    Element* p = this;
    while (p && p->m_pParent && p->m_pParent != DAT_007d1c28 && p->m_pParent != DAT_007d1c74) p = p->m_pParent;
    return p;
}

class ItemStack {
public:
    int m_iCount;   // +0x00
};
class Inventory {
public:
    ItemStack* FUN_0049a6c0(void* pObject);   // find the stack of an object
};
class ActorObject {
public:
    char m_pad00[0x3C];
    Inventory m_kInventory;   // +0x3C
};
class ReferenceWithBase {
public:
    char m_pad00[0x28];
    ActorObject* m_pBaseObject;   // +0x28
};
extern void* DAT_00791c60;   // the gold object

class MobileActor {
public:
    int GetGoldHeld();
    char m_pad00[0x14];
    ReferenceWithBase* m_pReference;   // +0x14
};

// NOT MATCHING YET (0x0052b450): the original keeps the 0 result in esi.
int MobileActor::GetGoldHeld() {
    int iGold = 0;
    Inventory* pInventory = &m_pReference->m_pBaseObject->m_kInventory;
    if (pInventory) {
        ItemStack* pStack = pInventory->FUN_0049a6c0(DAT_00791c60);
        if (pStack) return abs(pStack->m_iCount);
    }
    return iGold;
}

class ThreadSafeStringBuffer {
public:
    char* Get();
    char m_acMain[0x1400];
    char m_acLoading[0x1400];
};

// NOT MATCHING YET (0x004d51b0): only the registers differ (the original
// keeps this in esi and the thread id in edi).
char* ThreadSafeStringBuffer::Get() {
    DataHandler* pDH = g_pDataHandler;
    if (!pDH) return m_acMain;
    DWORD dwId = pDH->m_dwLoadingThreadId;
    if (GetCurrentThreadId() != dwId) return m_acMain;
    return m_acLoading;
}

class EquipmentStack {
public:
    void* m_pObject;   // +0x00
};
class EquipmentNode {
public:
    char m_pad00[8];
    EquipmentStack* m_pData;   // +0x08
};
class EquipmentList {
public:
    EquipmentNode* FUN_0047e710();   // first
    EquipmentNode* FUN_0047e720();   // next
};

class Actor {
public:
    EquipmentStack* GetEquippedItem(void* pObject);
    char m_pad00[0x58];
    EquipmentList m_kEquipment;   // +0x58
};

EquipmentStack* Actor::GetEquippedItem(void* pObject) {
    for (EquipmentNode* p = m_kEquipment.FUN_0047e710(); p; p = m_kEquipment.FUN_0047e720()) {
        EquipmentStack* pStack = p->m_pData;
        if (pStack->m_pObject == pObject) return pStack;
    }
    return 0;
}

struct DialogueEntry {
    void* m_pDialogue;
    int m_iUnknown;
};
extern int DAT_0079331c[];             // entries per dialogue type
extern DialogueEntry* DAT_00793328[];  // entries of each type

void* GetDialogue(int iType, int iIndex) {
    if (iType >= 1 && iType <= 3 && iIndex >= 0 && iIndex < DAT_0079331c[iType]) return DAT_00793328[iType][iIndex].m_pDialogue;
    return 0;
}
