// TES3::AIPlanner: an actor's AI packages (MWSE layout).
#ifndef GAME_AI_PLANNER_H
#define GAME_AI_PLANNER_H

#include <mw/common.h>

class AIPackage;
class MobileActor;

class AIPlanner {
public:
    AIPackage* GetActivePackage();      // 0x00564df0
    unsigned short GetCurrentPackageIndex() {
        return m_iNextOpenPackageIndex ? m_iCurrentPackageIndex : -1;
    }
    void RemovePackage(int iIndex);   // 0x00564bd0: working name
    // With no active package, done when no package config is set either.
    bool IsActivePackageDone();                     // 0x00564e10
    void AssignMobileActor(MobileActor* pMobile);   // 0x00564e40
    void FUN_00564f90();                // checks the distance to the player
    bool AllowRestingNear();                        // 0x00564fa0
    void EnterLeaveSimulation(bool bEnter);         // 0x00565350

    void* m_pCurrentPackageConfig;      // +0x00
    MobileActor* m_pMobileActor;        // +0x04
    int m_iRefCount;                    // +0x08: counts AssignMobileActor calls
    AIPackage* m_apPackages[32];        // +0x0C
    int m_iNextOpenPackageIndex;        // +0x8C
    int m_iCurrentPackageIndex;         // +0x90: -1 none
    float m_fDeltaTime;                 // +0x94
};
MW_ASSERT_OFFSET(AIPlanner, m_iNextOpenPackageIndex, 0x8C);
MW_ASSERT_SIZE(AIPlanner, 0x98);

#endif // GAME_AI_PLANNER_H
