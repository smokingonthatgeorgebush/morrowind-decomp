// TES3::AIPlanner: an actor's AI packages (MWSE layout).
#ifndef GAME_AI_PLANNER_H
#define GAME_AI_PLANNER_H

#include <mw/common.h>

class AIPackage;
class MobileActor;

class AIPlanner {
public:
    AIPackage* GetActivePackage();      // 0x00564df0
    MobileActor* GetMobileActor() { return m_pMobileActor; }   // 0x0050fba0 out of line
    unsigned short GetCurrentPackageIndex() {
        return m_iNextOpenPackageIndex ? m_iCurrentPackageIndex : -1;
    }
    void RemovePackage(int iIndex);   // 0x00564bd0: working name
    // With no active package, done when no package config is set either.
    bool IsActivePackageDone();                     // 0x00564e10
    void AssignMobileActor(MobileActor* pMobile);   // 0x00564e40
    // Working names for those below.
    AIPlanner();                                    // 0x00564ab0
    ~AIPlanner();                                   // 0x00564af0
    void RemovePackages(bool bAll);                 // 0x00564b30
    void RemoveCurrentPackage();                    // 0x00564c50
    // Appends the package and makes it the current one.
    void AddPackage(AIPackage* pPackage);           // 0x00564d60
    // Starts the package set by a script, drops finished ones and updates the
    // current one.
    void UpdatePackages();                          // 0x00565090
    short GetPackageCount() { return m_iNextOpenPackageIndex; }
    void CompactPackages();                         // 0x00564cb0
    void AddPackageAtEnd(AIPackage* pPackage);      // 0x00564d10
    void RemoveMobileActor(MobileActor* pMobile);   // 0x00564e70
    void ResetMovement();                           // 0x00564ef0
    void WitnessCrime(class CrimeEvent kEvent);     // 0x00565020
    void ProcessMovement(float fTime);              // 0x00564f20
    void ProcessCollisions(float fDeltaTime);       // 0x00564f40
    void Simulate();                                // 0x00564f60
    void StopMovement();                            // 0x00564f70
    void StopImpulse();                             // 0x00565320
    void ResetCollisionGroup();                     // 0x00565340
    void ClearCollidingReference();                 // 0x00565380
    void UpdateSimulationByDistance();                // checks the distance to the player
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
