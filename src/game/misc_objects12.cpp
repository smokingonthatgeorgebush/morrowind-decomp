// Fader construction, jump fatigue, the player collider and active magic.
#include <mw/common.h>
#include <ni/NiRefObject.h>

class FaderNode : public NiRefObject {
};

class Fader {
public:
    Fader(int iUnknown1, int iUnknown2);
    ~Fader();
    void FUN_00409ae0(int iUnknown1, int iUnknown2);   // set up
    void FUN_0040a0b0();                               // detach from the scene
    bool m_bActive;                    // +0x00
    char m_pad01[7];
    NiPointer<FaderNode> m_spNode;     // +0x08
    NiPointer<NiRefObject> m_spTexture;// +0x0C
};

Fader::Fader(int iUnknown1, int iUnknown2) {
    FUN_00409ae0(iUnknown1, iUnknown2);
}

Fader::~Fader() {
    FUN_0040a0b0();
}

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
    void ApplyJumpFatigueCost();
    void FUN_00527680(float fDelta, int iUnknown);   // change fatigue
    char m_pad000[0x2CC];
    Statistic m_kEncumbrance;   // +0x2CC
};

void MobileActor::ApplyJumpFatigueCost() {
    float fJumpBase = g_pWorldController->FUN_0040f950(0x3FB);   // fFatigueJumpBase
    float fEncumbrance = m_kEncumbrance.GetNormalized();
    float fCost = fJumpBase + g_pWorldController->FUN_0040f950(0x3FC) * fEncumbrance;   // fFatigueJumpMult
    FUN_00527680(-fCost, 1);
}

class CriticalSection {
public:
    void FUN_00693f00(const char* pcOwner);   // enter
    void FUN_00693f10();                       // leave
};
#define MW_VSLOT(n) virtual void V##n();
class NiNode;
class PlayerReference {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4) MW_VSLOT(5) MW_VSLOT(6) MW_VSLOT(7)
    MW_VSLOT(8) MW_VSLOT(9) MW_VSLOT(10)
    virtual NiNode* GetSceneNode();   // vtable +0x2C
    char m_pad04[0x10 - 4];
    NiNode* m_pNode;                  // +0x10
};
class MobilePlayerData {
public:
    char m_pad00[0x14];
    PlayerReference* m_pReference;    // +0x14
};
class CollisionGroup {
public:
    bool FUN_006fd800(NiNode* pNode);   // is a collider
    void FUN_006fd440(NiNode* pNode, int iUnknown1, int iUnknown2);   // add a collider
};

class MobManager {
public:
    void AddPlayerAsCollider();
    CollisionGroup* m_pCollisionGroup;   // +0x00
    char m_pad04[0x24 - 4];
    MobilePlayerData** m_ppPlayer;       // +0x24
    char m_pad28[0x68 - 0x28];
    CriticalSection m_kCriticalSection;  // +0x68
};

// NOT MATCHING YET (0x00563640): same code, different registers for the
// player pointer chain.
void MobManager::AddPlayerAsCollider() {
    if (*m_ppPlayer) {
        m_kCriticalSection.FUN_00693f00("MobManager::AddPlayerAsCollider");
        if (!m_pCollisionGroup->FUN_006fd800((*m_ppPlayer)->m_pReference->GetSceneNode())) {
            m_pCollisionGroup->FUN_006fd440((*m_ppPlayer)->m_pReference->m_pNode, -1, 1);
        }
        m_kCriticalSection.FUN_00693f10();
    }
}

struct MagicSourceInstance {
    char m_pad00[0xA0];
    void* m_pSource;                // +0xA0
    unsigned char m_ucSourceType;   // +0xA4: 1 spell, 2 enchantment, 3 alchemy
};
class MagicInstanceController {
public:
    MagicSourceInstance* FUN_004553b0(unsigned int uiSerial);   // find by serial number
};
class WorldControllerMagic {
public:
    char m_pad00[0x70];
    MagicInstanceController* m_pMagicInstances;   // +0x70
};
struct ActiveMagicNode {
    ActiveMagicNode* m_pNext;   // +0x00
    ActiveMagicNode* m_pPrev;   // +0x04
    unsigned int m_uiSerial;    // +0x08
};

class MobileActorMagic {
public:
    bool IsAffectedBySpell(void* pSpell);
    bool IsAffectedByEnchantment(void* pEnchantment);
    bool IsAffectedByAlchemy(void* pAlchemy);
    char m_pad000[0x1C8];
    ActiveMagicNode* m_pActiveMagic;   // +0x1C8 (list head)
};

bool MobileActorMagic::IsAffectedBySpell(void* pSpell) {
    for (ActiveMagicNode* p = m_pActiveMagic->m_pNext; p != m_pActiveMagic; p = p->m_pNext) {
        MagicSourceInstance* pInstance = ((WorldControllerMagic*)g_pWorldController)->m_pMagicInstances->FUN_004553b0(p->m_uiSerial);
        if (pInstance && pInstance->m_ucSourceType == 1 && pInstance->m_pSource == pSpell) return true;
    }
    return false;
}

bool MobileActorMagic::IsAffectedByEnchantment(void* pEnchantment) {
    for (ActiveMagicNode* p = m_pActiveMagic->m_pNext; p != m_pActiveMagic; p = p->m_pNext) {
        MagicSourceInstance* pInstance = ((WorldControllerMagic*)g_pWorldController)->m_pMagicInstances->FUN_004553b0(p->m_uiSerial);
        if (pInstance && pInstance->m_ucSourceType == 2 && pInstance->m_pSource == pEnchantment) return true;
    }
    return false;
}

bool MobileActorMagic::IsAffectedByAlchemy(void* pAlchemy) {
    for (ActiveMagicNode* p = m_pActiveMagic->m_pNext; p != m_pActiveMagic; p = p->m_pNext) {
        MagicSourceInstance* pInstance = ((WorldControllerMagic*)g_pWorldController)->m_pMagicInstances->FUN_004553b0(p->m_uiSerial);
        if (pInstance && pInstance->m_ucSourceType == 3 && pInstance->m_pSource == pAlchemy) return true;
    }
    return false;
}
