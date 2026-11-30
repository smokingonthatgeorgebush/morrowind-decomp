// Spells, mobile actor cells/equipment/states, the random seed, base
// animation files, kill counts and the dialogue service actor.
#include <stdlib.h>
#include <time.h>
#include <mw/common.h>
#include <game/ui_id.h>

class MagicEffect {
public:
    char m_pad00[0xEC];
    int m_iSchool;   // +0xEC
};
class NonDynamicData {
public:
    MagicEffect* FUN_004ba590(int iEffectID);   // get a magic effect
    const char* GetBaseAnimationFile(int iType, int iFemale);
};
class Cell {
public:
    char m_pad00[0x18];
    unsigned char m_ucFlags;   // +0x18: bit 1 = has water
};
class DataHandler {
public:
    NonDynamicData* m_pNonDynamicData;
    Cell* FUN_0048e350();   // the current cell
};
extern DataHandler* g_pDataHandler;

struct Effect {
    short m_sEffectID;
};
class MobileActor;

class Spell {
public:
    int GetLeastProficientSchool(MobileActor* pActor);
    Effect* FUN_004aa850(MobileActor* pActor);   // the least proficient effect
};

int Spell::GetLeastProficientSchool(MobileActor* pActor) {
    Effect* pEffect = FUN_004aa850(pActor);
    if (pEffect && pEffect->m_sEffectID != -1) {
        NonDynamicData* pNDD = g_pDataHandler->m_pNonDynamicData;
        MagicEffect* pMagicEffect = pNDD->FUN_004ba590(pEffect->m_sEffectID);
        if (pMagicEffect) return pMagicEffect->m_iSchool;
    }
    return -1;
}

class WorldController {
public:
    void* GetMobilePlayer();
};
extern WorldController* g_pWorldController;

struct CellData {
    char m_pad00[0xC];
    Cell* m_pCell;   // +0x0C
};

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class ItemObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3)
    MW_VSLOT(40) MW_VSLOT(41) MW_VSLOT(42) MW_VSLOT(43) MW_VSLOT(44) MW_VSLOT(45) MW_VSLOT(46)
    virtual float GetWeight();   // vtable +0x9C
};
struct EquipmentStack {
    ItemObject* m_pObject;
};
class ActorObject {
public:
    EquipmentStack* FUN_00496e00(int iSlot);   // equipped armour in a slot
};
class Reference {
public:
    CellData* FUN_004f0fb0();
    char m_pad00[0x28];
    ActorObject* m_pBaseObject;   // +0x28
    char m_pad2C[0x38 - 0x2C];
    float m_afPosition[3];        // +0x38
};
float FUN_0051d760();   // the water level

class MobileActor {
public:
    Cell* GetCell();
    bool GetBasePositionIsUnderwater();
    float GetBootsWeight();
    int IsAttackingOrCasting();
    char m_pad000[0x14];
    Reference* m_pReference;   // +0x14
    char m_pad018[0xDD - 0x18];
    unsigned char m_ucAnimState;   // +0xDD
};

Cell* MobileActor::GetCell() {
    CellData* pData = m_pReference->FUN_004f0fb0();
    Cell* pCell = 0;
    if (pData) pCell = pData->m_pCell;
    if (!pCell && this == g_pWorldController->GetMobilePlayer()) return g_pDataHandler->FUN_0048e350();
    return pCell;
}

// NOT MATCHING YET (0x00529540): the first, inlined GetCell is only tested,
// without keeping the cell in a register as ours does.
bool MobileActor::GetBasePositionIsUnderwater() {
    if (GetCell()) {
        Cell* pCell = GetCell();
        if ((pCell->m_ucFlags & 2) && FUN_0051d760() > m_pReference->m_afPosition[2]) return true;
    }
    return false;
}

// NOT MATCHING YET (0x00526f30): right code, but the original places the
// early "return 0.0f" block straight after the checks.
float MobileActor::GetBootsWeight() {
    float fWeight = 0.0f;
    if (m_pReference == NULL || m_pReference->m_pBaseObject == NULL) return 0.0f;
    EquipmentStack* pStack = m_pReference->m_pBaseObject->FUN_00496e00(1);
    if (pStack) fWeight = pStack->m_pObject->GetWeight();
    return fWeight;
}

int MobileActor::IsAttackingOrCasting() {
    int iState = m_ucAnimState;
    if (iState == 2 || iState == 3 || iState == 4 || iState == 5 || iState == 6 || iState == 7 || iState == 10 ||
        iState == 11 || iState == 16) return 1;
    return 0;
}

extern bool DAT_00789cac;   // no seed set yet

int TES3_Rand(unsigned int uiSeed) {
    if (uiSeed) {
        srand(uiSeed);
        DAT_00789cac = false;
    } else if (DAT_00789cac) {
        srand(time(0));
        DAT_00789cac = false;
    }
    return rand();
}

const char* NonDynamicData::GetBaseAnimationFile(int iType, int iFemale) {
    switch (iType) {
    case 0:
        return iFemale == 1 ? "base_anim.1st.nif" : "base_anim.nif";
    case 1:
        if (iFemale == 1) return "base_anim_female.1st.nif";
        return "base_anim_female.nif";
    }
    return 0;
}

struct KillCount {
    void* m_pActorBase;
    int m_iCount;
};
class KillList {
public:
    KillList();
    virtual ~KillList();
    struct Node {
        char m_pad00[8];
        KillCount* m_pData;   // +0x08
    };
    Node* FUN_0047e710();   // first
    Node* FUN_0047e720();   // next
    void FUN_0047e610(Node* pNode);   // remove
    char m_pad04[0x14 - 4];
};

class KillCounter {
public:
    KillCounter();
    ~KillCounter();
    void Clear();
    int m_iUnknown0;      // +0x00
    int m_iUnknown4;      // +0x04
    KillList* m_pKills;   // +0x08
};

// NOT MATCHING YET (0x0055d750): the original gives the successful "new" its
// own copy of the epilogue.
KillCounter::KillCounter() {
    m_iUnknown0 = 0;
    m_iUnknown4 = 0;
    m_pKills = new KillList;
}

void KillCounter::Clear() {
    for (KillList::Node* p = m_pKills->FUN_0047e710(); p; p = m_pKills->FUN_0047e720()) {
        if (p->m_pData) delete p->m_pData;
        m_pKills->FUN_0047e610(p);
    }
}

KillCounter::~KillCounter() {
    Clear();
    delete m_pKills;
}

struct PropertyValue {
    PropertyValue();
    void* m_pValue;
};
struct PropertyID {
    UI_ID m_id;
};
class Element {
public:
    PropertyValue FUN_00581440(PropertyID kProperty, int iType, int iUnknown1, int iUnknown2);   // get a property
};
extern UI_ID g_idMenuDialog;
extern UI_ID g_idPartHyperText_actor;
Element* FUN_00595370(UI_ID id);   // find a menu

void* UI_GetServiceActor() {
    Element* pMenu = FUN_00595370(g_idMenuDialog);
    if (!pMenu) return 0;
    PropertyID kProperty;
    kProperty.m_id = g_idPartHyperText_actor;
    return pMenu->FUN_00581440(kProperty, 8, 0, 0).m_pValue;
}
