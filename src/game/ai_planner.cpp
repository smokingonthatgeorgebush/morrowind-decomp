// TES3 AIPlanner and AIPackage: small methods.
#include <mw/common.h>

class Reference {
public:
    char m_pad00[8];
    unsigned int m_uiFlags;   // +0x08: bit 11 = disabled
};

#define MW_VSLOT(n) virtual void V##n();
class MobileActor {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14)
    virtual void V15();   // vtable +0x3C
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25) MW_VSLOT(26) MW_VSLOT(27)
    virtual void EnterLeaveSimulation(bool bEnter);   // vtable +0x70
    void FUN_0052d2f0(int iUnknown);
    void FUN_00521b70(MobileActor* pFriend);   // add a friendly actor
    bool IsActive() {
        bool bActive = (m_uiActorFlags >> 2) & 1;
        if (bActive && m_pReference) {
            bool bDisabled = (m_pReference->m_uiFlags >> 11) & 1;
            if (bDisabled) bActive = false;
        }
        return bActive;
    }
    char m_pad04[0x10 - 4];
    unsigned int m_uiActorFlags;   // +0x10
    Reference* m_pReference;       // +0x14
};

class AIPlanner {
public:
    void EnterLeaveSimulation(bool bEnter);
    void AssignMobileActor(MobileActor* pActor);
    char m_pad00[4];
    MobileActor* m_pMobileActor;   // +0x04
    int m_iAssignCount;            // +0x08
    char m_pad0C[0x94 - 0xC];
    int m_iUnknown94;              // +0x94
};

void AIPlanner::EnterLeaveSimulation(bool bEnter) {
    if (m_pMobileActor) {
        if (!bEnter) m_iUnknown94 = 0;
        m_pMobileActor->EnterLeaveSimulation(bEnter);
    }
}

void AIPlanner::AssignMobileActor(MobileActor* pActor) {
    if (pActor) {
        m_pMobileActor = pActor;
        m_iAssignCount++;
        pActor->V15();
        m_pMobileActor->FUN_0052d2f0(0);
    }
}

class AIPackage {
public:
    void SetTargetActor(MobileActor* pActor) {
        if (!pActor) m_bDone = true;
        m_pTargetActor = pActor;
    }
    void SetTargetActorAsFriend(MobileActor* pActor);
    void SetTargetActorAsFriendIfActive(MobileActor* pActor);
    char m_pad00[0xC];
    MobileActor* m_pTargetActor;   // +0x0C
    char m_pad10[0x30 - 0x10];
    bool m_bDone;                  // +0x30
    char m_pad31[3];
    MobileActor* m_pMobileActor;   // +0x34
};

void AIPackage::SetTargetActorAsFriend(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor) pActor->FUN_00521b70(m_pMobileActor);
    else m_bDone = true;
}

// NOT MATCHING YET (0x00535730): the inlined IsActive differs (the original
// shares one register holding 1 between the flag tests and the done flag).
void AIPackage::SetTargetActorAsFriendIfActive(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor && pActor->IsActive()) pActor->FUN_00521b70(m_pMobileActor);
    else m_bDone = true;
}
