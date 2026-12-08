// The mob manager: actor and projectile simulation (MWSE layout).
#ifndef GAME_MOB_MANAGER_H
#define GAME_MOB_MANAGER_H

#include <mw/common.h>
#include <game/critical_section.h>
#include <game/iterated_list.h>

class MobilePlayer;
class NiCollisionGroup;
class ProjectileManager;
class Reference;

class MobileActor;

class ProcessManager {
public:
    void FUN_0056f040(Reference* pReference);   // forgets an actor's AI
    void CheckPlayerDist();               // 0x0056f730
    // False when an active actor nearby forbids resting.
    bool CheckIfCanRest();                // 0x0056f810
    // Whether pTarget detects pActor... Working names.
    bool DetectByActor(MobileActor* pActor, MobileActor* pTarget);   // 0x00570960
    bool RollDetection(MobileActor* pActor, MobileActor* pTarget, int iUnknown);   // 0x00570600
    // Appends the planners of the actors within fAlarmRadius of pActor.
    void CheckAlarmRadius(MobileActor* pActor, IteratedList* pResults);   // 0x005704b0
    void Lock(const char* pcOwner);       // 0x00571170
    void Unlock();                        // 0x00571180

    MobilePlayer* m_pMobilePlayer;        // +0x00
    IteratedList m_kAIPlanners;           // +0x04
    bool m_bUnknown18;                    // +0x18
    bool m_bUnknown19;                    // +0x19
    char m_pad1A[2];
    CriticalSection m_kCriticalSection;   // +0x1C
};
MW_ASSERT_OFFSET(ProcessManager, m_kCriticalSection, 0x1C);

class MobManager {
public:
    MobilePlayer* GetMobilePlayer();      // 0x00563cc0
    void AddPlayerAsCollider();           // 0x00563640
    void RemoveMob(Reference* pReference);   // 0x005637f0

    NiCollisionGroup* m_pMobCollisionGroup;   // +0x00
    float m_afGravity[3];                 // +0x04
    float m_afTerminalVelocity[3];        // +0x10
    float m_fDotProductOfMaxClimbableSlope;   // +0x1C
    float m_fMaxClimbableSlopeDegrees;    // +0x20
    ProcessManager* m_pProcessManager;    // +0x24
    ProjectileManager* m_pProjectileManager;   // +0x28
    bool m_bMobCollisionActive;           // +0x2C
    char m_pad2D[3];
    IteratedList m_kListMovingProps;      // +0x30
    CriticalSection m_kCriticalSectionProps;   // +0x44
    CriticalSection m_kCriticalSectionMobs;    // +0x68
};
MW_ASSERT_OFFSET(MobManager, m_pProcessManager, 0x24);
MW_ASSERT_OFFSET(MobManager, m_kCriticalSectionMobs, 0x68);

#endif // GAME_MOB_MANAGER_H
