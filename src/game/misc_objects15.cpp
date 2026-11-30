// Fatigue term, the rest menu, magic effects, cells and projectiles.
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
    char m_pad04[0x14 - 4];
};

class MagicEffect : public BaseObject {
public:
    MagicEffect();
    virtual ~MagicEffect();
    void FUN_004a8d20();   // reset to defaults
    int m_i14;             // +0x14
    char m_pad18[0xDC - 0x18];
    int m_iDC;             // +0xDC
    int m_iE0;             // +0xE0
    int m_iE4;             // +0xE4
    int m_iE8;             // +0xE8
};

MagicEffect::MagicEffect() {
    m_i14 = 0;
    m_iDC = 0;
    m_iE0 = 0;
    m_iE4 = 0;
    m_iE8 = 0;
    FUN_004a8d20();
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
