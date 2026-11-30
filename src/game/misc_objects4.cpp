// Body parts, references, the thread-safe string buffer, equipment and
// dialogue lookup.
#include <windows.h>
#include <stdlib.h>
#include <mw/common.h>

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
