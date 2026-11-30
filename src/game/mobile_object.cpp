// TES3 MobileObject and MobileActor: small accessors and collision callbacks.
#include <mw/common.h>

class NiPoint3;
extern NiPoint3 DAT_007de6cc;   // a shared point (likely NiPoint3::ZERO)

class Inventory;
class BaseObject {
public:
    Inventory* FUN_004957e0();   // the object's inventory
};
class Reference {
public:
    char m_pad00[0x10];
    class SceneNode* m_p10;   // +0x10
    char m_pad14[0x28 - 0x14];
    BaseObject* m_pBaseObject;   // +0x28
};
class SceneNode {
public:
    void FUN_0050e040(const NiPoint3& kVelocity);
};
class MagicSourceManager {
public:
    void FUN_00454f90(Reference* pReference);
};
class WorldController {
public:
    char m_pad00[0x70];
    MagicSourceManager* m_p70;   // +0x70
};
extern WorldController* g_pWorldController;

#define MW_VSLOT(n) virtual void V##n();
class MobileObject {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27) MW_VSLOT(28) MW_VSLOT(29) MW_VSLOT(30) MW_VSLOT(31)
    MW_VSLOT(32)
    virtual int V33(int iCollision, int iUnknown);   // vtable +0x84

    Inventory* GetInventory();
    int OnActivatorCollision(int iCollision);
    void OnActorCollision(int iCollision);
    bool OnObjectCollision(int iCollision, int iUnknown);
    bool OnTerrainCollision(int iCollision);
    void RetireMagic();

    char m_pad04[0x14 - 4];
    Reference* m_pReference;   // +0x14
};

Inventory* MobileObject::GetInventory() {
    if (!m_pReference) return 0;
    return m_pReference->m_pBaseObject->FUN_004957e0();
}

int MobileObject::OnActivatorCollision(int iCollision) { return V33(iCollision, 0); }

void MobileObject::OnActorCollision(int) { m_pReference->m_p10->FUN_0050e040(DAT_007de6cc); }

bool MobileObject::OnObjectCollision(int, int) {
    m_pReference->m_p10->FUN_0050e040(DAT_007de6cc);
    return true;
}

bool MobileObject::OnTerrainCollision(int) {
    m_pReference->m_p10->FUN_0050e040(DAT_007de6cc);
    return true;
}

void MobileObject::RetireMagic() { g_pWorldController->m_p70->FUN_00454f90(m_pReference); }

class SpellListHolder {
public:
    char m_pad00[4];
    char m_kSpellList[4];   // +0x04
};
class ReadiedWeapon {
public:
    class WeaponObject* m_pObject;
};
class WeaponObject {
public:
    char m_pad00[0x60];
    float m_fSpeed;   // +0x60
};

extern int DAT_0078b0a8[];   // per animation group: 2 = creature attack

class MobileActor : public MobileObject {
public:
    MW_VSLOT(34) MW_VSLOT(35) MW_VSLOT(36) MW_VSLOT(37) MW_VSLOT(38) MW_VSLOT(39) MW_VSLOT(40) MW_VSLOT(41)
    MW_VSLOT(42) MW_VSLOT(43) MW_VSLOT(44) MW_VSLOT(45) MW_VSLOT(46) MW_VSLOT(47) MW_VSLOT(48) MW_VSLOT(49)
    MW_VSLOT(50) MW_VSLOT(51) MW_VSLOT(52) MW_VSLOT(53) MW_VSLOT(54) MW_VSLOT(55) MW_VSLOT(56) MW_VSLOT(57)
    MW_VSLOT(58)
    virtual unsigned char V59();   // vtable +0xEC: current weapon animation group
    bool IsWeaponAnimNotCreatureAttack();
    void* GetCombatSpellList();
    SpellListHolder* FUN_0052b3d0();
    float GetWeaponSpeed();
    char m_pad018[0x388 - 0x18];
    ReadiedWeapon* m_pReadiedWeapon;   // +0x388
};

void* MobileActor::GetCombatSpellList() {
    SpellListHolder* p = FUN_0052b3d0();
    if (p) return p->m_kSpellList;
    return 0;
}

float MobileActor::GetWeaponSpeed() {
    if (m_pReadiedWeapon) return m_pReadiedWeapon->m_pObject->m_fSpeed;
    return 1.0f;
}

class ActorAnimationData {
public:
    char m_pad00[0x50];
    float m_fOpacity;   // +0x50
};
class ActorAnimationController {
public:
    float GetOpacity();
    char m_pad00[0x44];
    ActorAnimationData* m_p44;   // +0x44
};

float ActorAnimationController::GetOpacity() {
    if (m_p44) return m_p44->m_fOpacity;
    return 1.0f;
}

// NOT MATCHING YET (0x00528050): the original ends with a bare setne al.
bool MobileActor::IsWeaponAnimNotCreatureAttack() { return DAT_0078b0a8[V59()] != 2; }
