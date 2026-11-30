// Fatigue term, the rest menu, magic effects, cells and projectiles.
#include <stdlib.h>
#include <mw/common.h>
#include <game/ui_id.h>

class WorldController {
public:
    float FUN_0040f950(int iIndex);   // a float setting by id
};
extern WorldController* g_pWorldController;

class Statistic {
public:
    float GetNormalized();
    char m_ac[0xC];
};

class MobileActor {
public:
    float GetFatigueTerm();
    char m_pad000[0x2D8];
    Statistic m_kFatigue;   // +0x2D8
};

float MobileActor::GetFatigueTerm() {
    float fMax = g_pWorldController->FUN_0040f950(0x3EE);   // fFatigueBase
    float fFraction = 1.0f - m_kFatigue.GetNormalized();
    float fTerm = fMax - g_pWorldController->FUN_0040f950(0x3EF) * fFraction;   // fFatigueMult
    if (fTerm < 0.0f) fTerm = 0.0f;
    return fTerm;
}

class Element {
public:
    ~Element();
};
extern UI_ID g_idMenuRestWait;
Element* UI_FindMenu(UI_ID id);
bool FUN_00595270(UI_ID id);              // request menu mode off
const char* FUN_0057b220(UI_ID id);       // the name of an id
void FUN_006e9a00(...);                   // an empty (release build) debug hook
class Unknown7c6cdc {
public:
    void FUN_0041be90(int iUnknown);
};
extern Unknown7c6cdc* DAT_007c6cdc;

bool UI_CloseRestMenu() {
    FUN_00595270(g_idMenuRestWait);
    Element* pMenu = UI_FindMenu(g_idMenuRestWait);
    if (pMenu) {
        FUN_006e9a00(pMenu, FUN_0057b220(g_idMenuRestWait));
        delete pMenu;
    }
    DAT_007c6cdc->FUN_0041be90(1);
    return true;
}

class BaseObject {
public:
    BaseObject();
    virtual ~BaseObject();
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: bit 3 = strings owned elsewhere
    char m_pad0C[0x14 - 0xC];
};

class MagicEffect : public BaseObject {
public:
    MagicEffect();
    virtual ~MagicEffect();
    void FUN_004a8d20();   // reset to defaults
    char* m_pcDescription; // +0x14
    char m_pad18[0xDC - 0x18];
    char* m_pcDC;          // +0xDC
    char* m_pcE0;          // +0xE0
    char* m_pcE4;          // +0xE4
    char* m_pcE8;          // +0xE8
};

MagicEffect::MagicEffect() {
    m_pcDescription = 0;
    m_pcDC = 0;
    m_pcE0 = 0;
    m_pcE4 = 0;
    m_pcE8 = 0;
    FUN_004a8d20();
}

MagicEffect::~MagicEffect() {
    if (m_pcDescription) free(m_pcDescription);
    bool bShared = (m_uiFlags >> 3) & 1;
    if (!bShared) {
        if (m_pcDC) free(m_pcDC);
        if (m_pcE0) free(m_pcE0);
        if (m_pcE4) free(m_pcE4);
        if (m_pcE8) free(m_pcE8);
    }
}

class TypeTag {
public:
    unsigned int FUN_004ee8b0();   // the object type
    unsigned int m_uiType;
};
class ObjectBase {
public:
    char m_pad00[4];
    TypeTag m_kType;   // +0x04
};
class Reference {
public:
    char m_pad00[0x28];
    ObjectBase* m_pBaseObject;   // +0x28
};
class ReferenceList {
public:
    void FUN_004f1a40(Reference* pReference);   // add
    char m_ac[0x10];
};

class Cell {
public:
    void InsertReference(Reference* pReference);
    char m_pad00[0x30];
    ReferenceList m_kActors;       // +0x30
    ReferenceList m_kPersistent;   // +0x40
};

void Cell::InsertReference(Reference* pReference) {
    if (pReference && pReference->m_pBaseObject) {
        switch ((int)pReference->m_pBaseObject->m_kType.FUN_004ee8b0()) {
        case 0x41455243:   // CREA
        case 0x43455243:   // CREC
        case 0x4343504E:   // NPCC
        case 0x5F43504E:   // NPC_
            m_kActors.FUN_004f1a40(pReference);
            break;
        default:
            m_kPersistent.FUN_004f1a40(pReference);
            break;
        }
    }
}

class ListNode {
public:
    char m_pad00[8];
    void* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
    char m_pad00[0x10];
    ListNode* m_pCursor;   // +0x10
};
class CriticalSection {
public:
    void FUN_00693f00(const char* pcOwner);   // enter
    void FUN_00693f10();                       // leave
};
#define MW_VSLOT(n) virtual void V##n();
class MobileProjectile {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4)
    virtual void ResolveCollisions(float fDeltaTime);   // vtable +0x14
    virtual void V6();                                  // vtable +0x18
};

class ProjectileManager {
public:
    void ResolveCollisions(float fDeltaTime);
    StlList m_kProjectiles;              // +0x00
    char m_pad14[0x18 - 0x14];
    CriticalSection m_kCriticalSection;  // +0x18
};

void ProjectileManager::ResolveCollisions(float fDeltaTime) {
    m_kCriticalSection.FUN_00693f00("ProjectileManager::ResolveCollisions");
    for (ListNode* p = m_kProjectiles.FUN_0047e710(); p; p = m_kProjectiles.FUN_0047e720()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile) {
            ListNode* pCursor = m_kProjectiles.m_pCursor;
            pProjectile->ResolveCollisions(fDeltaTime);
            pProjectile->V6();
            m_kProjectiles.m_pCursor = pCursor;
        }
    }
    m_kCriticalSection.FUN_00693f10();
}
