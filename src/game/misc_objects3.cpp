// MobileActor states, ItemData, TES3::Stream, LoadScreenManager, UI elements,
// Reference script variables and PhysicalObject stolen flags.
#include <mw/common.h>
#include <string.h>
#include <time.h>

struct MagicSourceCombo {
    void Set(void* p, unsigned char ucType) {
        m_ucType = ucType;
        m_pSource = p;
    }
    void* m_pSource;          // +0x00
    unsigned char m_ucType;   // +0x04: 1 spell, 2 enchantment, 3 alchemy
};

class StatisticV {
public:
    virtual float GetCurrent();
};

class MobileActor {
public:
    bool IsKnockedDown();
    bool IsKnockedOut();
    bool IsNotKnockedDownOrOut();
    void SetCurrentMagicFromSpell(void* pSpell);
    void SetCurrentMagicFromSourceCombo(class MagicSource* pSource, void* pUnused);
    char m_pad000[0xDD];
    unsigned char m_ucAnimState;   // +0x0DD
    char m_pad0DE[0xE2 - 0xDE];
    unsigned char m_ucAnimGroup;   // +0x0E2
    char m_pad0E3[0x2D8 - 0xE3];
    StatisticV m_kFatigue;              // +0x2D8
    char m_pad2DC[0x378 - 0x2DC];
    MagicSourceCombo m_kCurrentMagic;   // +0x378
};

bool MobileActor::IsKnockedDown() {
    if (m_ucAnimState == 14) return true;
    if (m_ucAnimState == 1 && m_ucAnimGroup == 0x22) return true;
    return false;
}

bool MobileActor::IsKnockedOut() {
    if (m_ucAnimState == 15) return true;
    if (m_ucAnimState == 1 && m_ucAnimGroup == 0x23) return true;
    return false;
}

bool MobileActor::IsNotKnockedDownOrOut() {
    if (m_kFatigue.GetCurrent() < 0.0f || IsKnockedDown() || IsKnockedOut()) return false;
    return true;
}

void MobileActor::SetCurrentMagicFromSpell(void* pSpell) {
    if (!pSpell) {
        memset(&m_kCurrentMagic, 0, sizeof(m_kCurrentMagic));
        return;
    }
    m_kCurrentMagic.m_ucType = 1;
    m_kCurrentMagic.m_pSource = pSpell;
}

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
class MagicSource {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};

void MobileActor::SetCurrentMagicFromSourceCombo(MagicSource* pSource, void*) {
    if (!pSource) {
        memset(&m_kCurrentMagic, 0, sizeof(m_kCurrentMagic));
        return;
    }
    switch (pSource->m_kType.FUN_004ee8b0()) {
    case 0x4C455053:   // SPEL
        m_kCurrentMagic.Set(pSource, 1);
        break;
    case 0x48434E45:   // ENCH
        m_kCurrentMagic.Set(pSource, 2);
        break;
    case 0x48434C41:   // ALCH
        m_kCurrentMagic.Set(pSource, 3);
        break;
    }
}

class ItemData {
public:
    ItemData();
    int m_iCount;        // +0x00
    void* m_pOwner;      // +0x04
    void* m_pRequirement;   // +0x08
    int m_iUnknown0C;    // +0x0C
    float m_fCondition;  // +0x10
    void* m_pScript;     // +0x14
    void* m_pVariables;  // +0x18
};

ItemData::ItemData() {
    m_iCount = 1;
    m_pOwner = 0;
    m_pRequirement = 0;
    m_iUnknown0C = 0;
    m_fCondition = -1.0f;
    m_pScript = 0;
    m_pVariables = 0;
}

class LoadScreenManager {
public:
    void ClearMovieState(int iUnknown);
    void FUN_00458cc0(int iUnknown);
    void FUN_004596c0();
    int m_iState;        // +0x00
    char m_pad04[0x28 - 4];
    bool m_bMoviePlaying;   // +0x28
};

void LoadScreenManager::ClearMovieState(int iUnknown) {
    FUN_00458cc0(iUnknown);
    FUN_004596c0();
    m_bMoviePlaying = false;
    m_iState = 3;
}

class Element {
public:
    Element* CreateChild();
    Element* FUN_0057b390();   // allocate a child
    void FUN_0057b740(Element* pChild, int iUnknown);
    char m_pad00[0x70];
    clock_t m_tCreated;   // +0x70
};

Element* Element::CreateChild() {
    Element* pChild = FUN_0057b390();
    FUN_0057b740(pChild, 0);
    pChild->m_tCreated = clock();
    return pChild;
}

class Attachment {
public:
    int m_iType;           // +0x00
    Attachment* m_pNext;   // +0x04
    void* m_pData;         // +0x08
};
class ScriptData {
public:
    char m_pad00[0x18];
    void* m_pVariables;   // +0x18
};

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void* GetScriptVariables();
    char m_pad00[0x44];
    Attachment* m_pAttachments;   // +0x44
};

void* Reference::GetScriptVariables() {
    Attachment* p = GetAttachment(6);
    if (p) {
        ScriptData* pData = (ScriptData*)p->m_pData;
        if (pData) return pData->m_pVariables;
    }
    return 0;
}

class StolenList {
public:
    void* FUN_0047e780(void* pOwner);   // find an owner in the list
};

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class PhysicalObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4) MW_VSLOT8(5) MW_VSLOT8(6) MW_VSLOT8(7)
    MW_VSLOT8(8) MW_VSLOT8(9)
    MW_VSLOT(100)
    virtual StolenList* GetStolenList();   // vtable +0x144 (slot 81)
    bool GetStolenFlag(void* pOwner);
};

bool PhysicalObject::GetStolenFlag(void* pOwner) {
    StolenList* pList = GetStolenList();
    if (pList && pList->FUN_0047e780(pOwner)) return true;
    return false;
}
