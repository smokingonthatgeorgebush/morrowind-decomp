// Realtime shadows, gold stacks, finding UI children and permanent
// disposition changes in the dialogue menu.
#include <stdio.h>
#include <string.h>
#include <mw/common.h>
#include <game/ui_id.h>

struct ShadowEntry {
    char m_pad00[0x14];
    bool m_bEnabled;   // +0x14
};
class ListNode {
public:
    char m_pad00[8];
    ShadowEntry* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};

class ShadowManager {
public:
    void SetUseRealtimeShadows(bool bUse);
    char m_pad00[4];
    StlList* m_pShadows;      // +0x04
    char m_pad08[4];
    bool m_bRealtime;         // +0x0C
};

void ShadowManager::SetUseRealtimeShadows(bool bUse) {
    if (m_pShadows) {
        if (!bUse) {
            if (m_bRealtime) {
                for (ListNode* p = m_pShadows->FUN_0047e710(); p; p = m_pShadows->FUN_0047e720()) p->m_pData->m_bEnabled = false;
            }
        } else if (!m_bRealtime) {
            for (ListNode* p = m_pShadows->FUN_0047e710(); p; p = m_pShadows->FUN_0047e720()) p->m_pData->m_bEnabled = true;
        }
    }
    m_bRealtime = bUse;
}

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
#define MW_VSLOT(n) virtual void V##n();
class Misc {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4) MW_VSLOT(5) MW_VSLOT(6) MW_VSLOT(7)
    virtual const char* GetObjectID();   // vtable +0x20
    TypeTag m_kType;                     // +0x04
};
struct GoldInfo {
    const char* m_pcId;   // "Gold_001" ...
    int m_iCount;
    Misc* m_pObject;
};
extern GoldInfo DAT_00791c58[5];
class ThreadSafeStringBuffer {
public:
    char* FUN_004d51b0();   // this thread's buffer
};
extern ThreadSafeStringBuffer DAT_007cb478;

int Misc_GetGoldStackCount(Misc* pMisc) {
    if (pMisc->m_kType.FUN_004ee8b0() == 0x4353494D /* MISC */) {
        char* pcBuffer = DAT_007cb478.FUN_004d51b0();
        sprintf(pcBuffer, "%s", pMisc->GetObjectID());
        if (!_strnicmp(pcBuffer, "Gold_", 5)) {
            for (int i = 1; i < 5; i++) {
                if (pMisc == DAT_00791c58[i].m_pObject) return DAT_00791c58[i].m_iCount;
            }
        }
    }
    return 1;
}

void FUN_00476e20(const char* pcFormat, ...);   // report an error

class Element {
public:
    Element* FindChild(UI_ID id);
    char m_cTag;                   // +0x00: 'X' valid, 'x' destroyed
    char m_pad01[0x14 - 1];
    UI_ID m_id;                    // +0x14
    char m_pad16[0x1C - 0x16];
    Element** m_ppChildrenBegin;   // +0x1C
    Element** m_ppChildrenEnd;     // +0x20
};

Element* Element::FindChild(UI_ID id) {
    if (!this || m_cTag == 'x') return 0;
    if (m_cTag != 'X') FUN_00476e20("Menu Error: Bad memory pointer.");
    UI_ID idPositive = id;
    if (id < 0) idPositive = -idPositive;
    else id = -id;
    if (m_id == id) return this;
    for (Element** pp = m_ppChildrenBegin; pp != m_ppChildrenEnd; pp++) {
        Element* pChild = *pp;
        if (pChild->m_id == id) return pChild;
        Element* pFound = pChild->FindChild(idPositive);
        if (pFound && pFound->m_id == id) return pFound;
    }
    return 0;
}

struct PropertyValue {
    PropertyValue();
    int m_iValue;
};
struct PropertyID {   // 4 bytes: pushed straight from a UI id variable
    UI_ID m_id;
    short m_sPad;
};
class DialogueElement {
public:
    PropertyValue FUN_00581440(PropertyID kProperty, int iType, int iUnknown1, int iUnknown2);   // get a property
    void FUN_00581f30(UI_ID id, int iValue, int iType);   // set a property
};
extern UI_ID g_idMenuDialog;
extern PropertyID DAT_007d34fc;   // MenuDialog_perm_disposition
DialogueElement* FUN_00595370(UI_ID id);   // UI_FindMenu
void FUN_005c0780();   // refresh the disposition display

// NOT MATCHING YET (0x005c0860): the original lays out the clamp with the
// "> 100" case out of line and adds the delta later.
int UI_PermanentDispositionMod(int iDelta) {
    DialogueElement* pMenu = FUN_00595370(g_idMenuDialog);
    if (!pMenu) return 0x80000001;
    int iValue = pMenu->FUN_00581440(DAT_007d34fc, 1, 0, 0).m_iValue;
    if (iDelta > 100) iDelta = 100;
    else if (iDelta < -100) iDelta = -100;
    iValue += iDelta;
    pMenu->FUN_00581f30(DAT_007d34fc.m_id, iValue, 1);
    FUN_005c0780();
    return iValue;
}
