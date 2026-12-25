// The mob manager: actor and projectile simulation (MWSE layout).
#ifndef GAME_MOB_MANAGER_H
#define GAME_MOB_MANAGER_H

#include <mw/common.h>
#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/pooled_list.h>

class NiPoint3;
class MobilePlayer;
class NiCollisionGroup;
class ProjectileManager;
class Reference;

class MobileActor;
class MobileObject;
class AIPlanner;
class NiAVObject;
class CrimeEvent;

class ProcessManager {
public:
    // Names from the lock labels each one passes.
    void FillProcessLists(float fDeltaTime);         // 0x00571190
    void CalculateMovement(float fDeltaTime);        // 0x0056f250
    // Turns the actors' heads and lets every AI act.
    void Update();                                   // 0x0056f4d0
    void DoNothing();                                // 0x006e9a00: folded, empty
    ~ProcessManager();                               // 0x0056e910
    void ResetConstantVelocities();                  // 0x0056f1d0
    void ResolveCollisions(float fDeltaTime);        // 0x0056f440
    bool IsFighting();                               // 0x0056f780
    void ResetMovement();                            // 0x0056f9e0
    // Names from the lock labels: only simulated witnesses of the event react.
    void SinglecastMessage(CrimeEvent kEvent);   // 0x0056fb20
    void MulticastMessage(CrimeEvent kEvent);      // 0x0056fbf0
    void ResetCollisionGroup();                      // 0x0056fa80
    void ClampAllActors();                           // 0x00570ea0
    void ResetActors();                              // 0x00571110
    void ResetActor(MobileActor* pActor);            // 0x00570f40: working name
    // Working names for the next five.
    ProcessManager();                                // 0x0056e880
    void DeletePlayer();                             // 0x0056ebd0
    // Working names: gives the actor the packages its record lists.
    void SetupPackages(MobileActor* pActor);         // 0x0056eeb0
    void AddConfiguredPackage(void* pConfig, MobileActor* pActor);   // 0x0056ebf0
    void SetAIDistanceScale(float fScale);           // 0x00571510
    void CreatePlayer();                             // 0x0056eae0
    void AddPlanner(MobileActor* pActor);            // 0x0056ef60
    bool IsWithinRange(MobileActor* pActor, MobileActor* pTarget, float fRange);   // 0x00570440
    void RemovePlanner(AIPlanner* pPlanner);         // inline
    // Takes the actor out of the simulation and frees its AI. Working name.
    void DeletePlanner(AIPlanner* pPlanner);         // inline
    void RemoveAllPlanners();                        // 0x0056f0d0
    void ForgetActor(Reference* pReference);   // forgets an actor's AI
    void CheckPlayerDist();               // 0x0056f730
    // False when an active actor nearby forbids resting.
    bool CheckIfCanRest();                // 0x0056f810
    // Whether an actor that is no friend of the player has noticed it. Adds the
    // unaware ones within fSneakUseDist to *piUnaware. Working name.
    bool IsPlayerNoticed(int* piUnaware);            // 0x0056f8b0
    // Whether pTarget detects pActor... Working names.
    bool DetectByActor(MobileActor* pActor, MobileActor* pTarget);   // 0x00570960
    bool RollDetection(MobileActor* pActor, MobileActor* pTarget, int iUnknown);   // 0x00570600
    // Appends the planners of the actors within fAlarmRadius of pActor.
    void CheckAlarmRadius(MobileActor* pActor, IteratedList* pResults);   // 0x005704b0
    // Whether anyone but its friends notices the actor; without creatures if
    // bNotCreatures. And whether anyone near enough to be alarmed does (MWSE).
    bool DetectPresence(MobileActor* pActor, bool bNotCreatures);   // 0x00570a60
    bool DetectAttack(MobileActor* pActor);                         // 0x00570c60
    // Appends the living actors around a point, the player among them (MWSE).
    void FindActorsInProximity(const NiPoint3* pPosition, float fRange, IteratedList* pResults);   // 0x005702b0
    IteratedList* GetAIPlanners();                   // 0x0050f910: &m_kAIPlanners
    void Lock(const char* pcOwner);       // 0x00571170
    void Unlock();                        // 0x00571180

    MobilePlayer* m_pMobilePlayer;        // +0x00
    IteratedList m_kAIPlanners;           // +0x04
    bool m_bUnknown18;                    // +0x18
    bool m_bThreeSecondsPassed;           // +0x19: set for one frame; working name
    char m_pad1A[2];
    CriticalSection m_kCriticalSection;   // +0x1C
    PooledList m_kPlannerQueue;           // +0x40: working name
    int m_iActivePlannerCount;            // +0x58: working name
    AIPlanner* m_apActivePlanners[500];   // +0x5C: working name
    float m_fAIDistance;                  // +0x82C: working name
};
MW_ASSERT_OFFSET(ProcessManager, m_kCriticalSection, 0x1C);

class MobManager {
public:
    MobManager();                         // 0x00563240
    MobilePlayer* GetMobilePlayer();      // 0x00563cc0
    void UpdatePlayerCamera();            // 0x00563ce0: working name
    ProcessManager* GetProcessManager();  // 0x0050f920: m_pProcessManager
    void AddPlayerAsCollider();           // 0x00563640
    ~MobManager();                        // 0x00563390
    // Props are references without a mobile actor that move, as scripts make
    // them. iKeepUnmodified: the reference is not marked as changed.
    void AddProp(Reference* pReference, int iKeepUnmodified);   // 0x00563a20
    // Moves the props; ProcessMobs then forgets them with RemoveProps.
    void ProcessProps(float fDeltaTime);  // 0x00563af0
    // One step of the simulation: actors, projectiles, props.
    void ProcessMobs(float fDeltaTime);   // 0x00563870
    void AddMob(Reference* pReference);      // 0x005636a0
    void RemoveMob(Reference* pReference);   // 0x005637f0
    void RemoveProps();                   // 0x005639a0
    bool ContainsCollider(NiAVObject* pCollider);   // 0x00563d00
    void RemoveAllMobs();                 // 0x00563c10
    void AddPlayerToSimulation();         // 0x005635d0: working name
    // The reference's mobile, made if it has none. With bUseReference false
    // the new one is built blank. Working names.
    MobileObject* CreateMobile(Reference* pReference, bool bUseReference);   // 0x005634b0

    // The slope is kept both ways. Working names.
    void SetMaxClimbableSlope(float fDegrees);   // inline
    void SetSlopeDotProduct(float fDegrees);     // inline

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
