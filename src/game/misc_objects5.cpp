// TES3File subrecords and masters, UI menu lookups, ItemData destruction,
// body parts by id, Reference action flags, PhysicalObject stolen flags.
#include <string.h>
#include <mw/common.h>
#include <game/ui_id.h>

#define MW_VSLOT(n) virtual void V##n();

class FileStream {
public:
    MW_VSLOT(0) MW_VSLOT(1)
    virtual int Read(void* pBuffer, unsigned int uiSize);   // vtable +0x08
};
struct SubrecordHeader {
    unsigned int m_uiTag;
    unsigned int m_uiSize;
};
class MasterList {
public:
    unsigned int FUN_004ee8b0();   // number of masters
};

struct RecordHeader {
    unsigned int m_uiTag;
    unsigned int m_uiSize;
    unsigned int m_uiUnknown;
    unsigned int m_uiFlags;
};

class TES3File {
public:
    unsigned int GetNextSubrecord();
    unsigned int GetFirstSubrecord();
    TES3File* GetMaster(unsigned int uiIndex);
    char m_pad000[8];
    FileStream* m_pStream;              // +0x008
    char m_pad00C[0x22C - 0xC];
    RecordHeader m_kRecord;             // +0x22C
    SubrecordHeader m_kSubrecord;       // +0x23C
    char m_pad244[0x4E0 - 0x244];
    MasterList* m_pMasterList;          // +0x4E0
    char m_pad4E4[4];
    TES3File** m_ppMasters;             // +0x4E8
};

unsigned int TES3File::GetNextSubrecord() {
    if (!m_kSubrecord.m_uiTag) {
        if (!m_pStream->Read(&m_kSubrecord, 8)) {
            memset(&m_kSubrecord, 0, sizeof(m_kSubrecord));
            return 0;
        }
    }
    return m_kSubrecord.m_uiTag;
}

unsigned int TES3File::GetFirstSubrecord() {
    if (!m_kRecord.m_uiTag) {
        if (!m_pStream->Read(&m_kRecord, sizeof(m_kRecord))) {
            memset(&m_kRecord, 0, sizeof(m_kRecord));
            return 0;
        }
        memset(&m_kSubrecord, 0, sizeof(m_kSubrecord));
        GetNextSubrecord();
    }
    return m_kRecord.m_uiTag;
}

TES3File* TES3File::GetMaster(unsigned int uiIndex) {
    if (uiIndex <= m_pMasterList->FUN_004ee8b0()) {
        if (uiIndex == 0) return this;
        return m_ppMasters[uiIndex - 1];
    }
    return 0;
}

class Element {
public:
    Element* GetTopLevelParent();
    void FUN_00583300(Element* pParent, int iUnknown);   // move to the end of the parent's children
    void ReattachToParent(Element* pParent);
    void FUN_0057b740(Element* pChild, int iUnknown);
    void FUN_00581f30(UI_ID id, int iValue, int iUnknown);
    char m_pad00[0x14];
    UI_ID m_id;                  // +0x14
    char m_pad16[0x1C - 0x16];
    Element** m_ppChildrenBegin; // +0x1C
    Element** m_ppChildrenEnd;   // +0x20
    char m_pad24[4];
    Element* m_pParent;          // +0x28
    char m_pad2C[0x75 - 0x2C];
    bool m_bVisible;             // +0x75
};
extern Element* DAT_007d1c28;   // the main menu root
extern Element* DAT_007d1c74;   // the help-menu root

Element* UI_FindHelpLayerMenu(UI_ID id) {
    Element* pRoot = DAT_007d1c74;
    for (Element** pp = pRoot->m_ppChildrenBegin; pp != pRoot->m_ppChildrenEnd; pp++) {
        if ((*pp)->m_id == id) return *pp;
    }
    return 0;
}

Element* UI_GetMenuOnTop() {
    Element* pRoot = DAT_007d1c28;
    Element* pResult = 0;
    for (Element** pp = pRoot->m_ppChildrenEnd; pp != pRoot->m_ppChildrenBegin; pp--) {
        if (pp[-1]->m_bVisible) {
            pResult = pp[-1];
            break;
        }
    }
    return pResult;
}

void FUN_006e9a00(...);   // an empty (release build) debug hook
void FUN_005958e0();        // update the menu focus

void UI_MoveMenuToFront(Element* pElement) {
    Element* pMenu = pElement->GetTopLevelParent();
    if (UI_GetMenuOnTop() != pMenu) {
        if (pMenu->m_pParent) pMenu->FUN_00583300(pMenu->m_pParent, 0);
        else FUN_006e9a00("@#$ MoveToTop: NO PARENT!!!");
        FUN_005958e0();
    }
}

void Element::ReattachToParent(Element* pParent) {
    m_pParent = pParent;
    for (Element** pp = pParent->m_ppChildrenBegin; pp != pParent->m_ppChildrenEnd; ) {
        if (*pp++ == this) return;
    }
    pParent->FUN_0057b740(this, 0);
}

extern UI_ID g_idMenuStat;
extern UI_ID g_idMenuStat_skills_flag;
Element* FUN_00595370(UI_ID id);   // find a menu

void UI_FlagSkillUpdated(int iSkill) {
    Element* pMenu = FUN_00595370(g_idMenuStat);
    if (pMenu) pMenu->FUN_00581f30(g_idMenuStat_skills_flag, iSkill, 1);
}

class ScriptVariables {
public:
    ~ScriptVariables();
};
class ItemData;
class WorldController {
public:
    void FUN_00410740(ItemData* pItemData);   // forget references to an item data
};
extern WorldController* g_pWorldController;

class ItemData {
public:
    ~ItemData();
    char m_pad00[0x18];
    ScriptVariables* m_pVariables;   // +0x18
};

ItemData::~ItemData() {
    if (m_pVariables) delete m_pVariables;
    if (g_pWorldController) g_pWorldController->FUN_00410740(this);
}

class NonDynamicData {
public:
    void* ResolveObject(const char* pcId);
};
class DataHandler {
public:
    NonDynamicData* m_pNonDynamicData;
};
extern DataHandler* g_pDataHandler;

class BodyPartManager {
public:
    void SetBodyPartByIdForItem(int iLayer, int iPart, const char* pcId, int iUnknown);
    void FUN_00473cb0(int iLayer, int iPart, void* pBodyPart, int iUnknown);
};

void BodyPartManager::SetBodyPartByIdForItem(int iLayer, int iPart, const char* pcId, int iUnknown) {
    NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
    FUN_00473cb0(iLayer, iPart, pNDD->ResolveObject(pcId), iUnknown);
}

class Attachment {
public:
    int m_iType;           // +0x00
    Attachment* m_pNext;   // +0x04
};
class ActionAttachment : public Attachment {
public:
    unsigned int m_uiFlags;   // +0x08
    void* m_pReference;       // +0x0C
};

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    ActionAttachment* FUN_004e5480();   // add an action attachment
    void ClearActionFlag(unsigned int uiFlag);
    bool TestActionFlag(unsigned int uiFlag);
    void SetActionFlag(unsigned int uiFlag);
    void SetActionReference(void* pReference);
    char m_pad00[0x44];
    Attachment* m_pAttachments;   // +0x44
};

void Reference::ClearActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(9);
    if (!p) p = FUN_004e5480();
    p->m_uiFlags &= ~uiFlag;
}

void Reference::SetActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(9);
    if (!p) p = FUN_004e5480();
    p->m_uiFlags |= uiFlag;
}

void Reference::SetActionReference(void* pReference) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(9);
    if (!p) p = FUN_004e5480();
    p->m_pReference = pReference;
}

bool Reference::TestActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(9);
    unsigned int uiFlags = p ? p->m_uiFlags : 1;
    return (uiFlags & uiFlag) ? true : false;
}

class StolenList {
public:
    void FUN_0047e460(void* pOwner);   // add an owner
};
class PhysicalObject;
bool FUN_0049a7d0(PhysicalObject* pObject);   // can't be stolen (e.g. gold)

#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class PhysicalObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4) MW_VSLOT8(5) MW_VSLOT8(6) MW_VSLOT8(7)
    MW_VSLOT8(8) MW_VSLOT8(9)
    MW_VSLOT(100)
    virtual StolenList* GetStolenList();   // vtable +0x144 (slot 81)
    void AddStolenFlag(void* pOwner);
};

void PhysicalObject::AddStolenFlag(void* pOwner) {
    StolenList* pList = GetStolenList();
    if (pList && !FUN_0049a7d0(this)) pList->FUN_0047e460(pOwner);
}

class UIElementLayout {
public:
    void SetAutoWidth(bool bAuto);
    void SetAutoHeight(bool bAuto);
    char m_pad000[0x78];
    bool m_bLayoutDirty;    // +0x078
    char m_pad079;
    bool m_bSizeDirty;      // +0x07A
    char m_pad07B[0xF4 - 0x7B];
    int m_iWidth;           // +0x0F4
    int m_iHeight;          // +0x0F8
    char m_pad0FC[0x114 - 0xFC];
    bool m_bAutoWidth;      // +0x114
    bool m_bAutoHeight;     // +0x115
};

void UIElementLayout::SetAutoWidth(bool bAuto) {
    m_bAutoWidth = bAuto;
    if (bAuto && m_iWidth != 0x7FFFFFFF) {
        if (m_iWidth) {
            m_bLayoutDirty = true;
            m_bSizeDirty = true;
        }
        m_iWidth = 0;
    }
}

void UIElementLayout::SetAutoHeight(bool bAuto) {
    m_bAutoHeight = bAuto;
    if (bAuto && m_iHeight != 0x7FFFFFFF) {
        m_bLayoutDirty = true;
        m_bSizeDirty = true;
        m_iHeight = 0x7FFFFFFF;
        m_bAutoHeight = false;
    }
}
