// Realtime shadows and gold stacks.
#include <stdio.h>
#include <string.h>
#include <mw/common.h>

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

