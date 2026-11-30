// Fader construction and the player collider.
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

