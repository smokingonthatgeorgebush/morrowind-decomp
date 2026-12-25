// The projectile manager (MWSE: ProjectileController).
#ifndef GAME_PROJECTILE_MANAGER_H
#define GAME_PROJECTILE_MANAGER_H

#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/mobile.h>

class ProjectileManager {
public:
    // Names from the lock labels.
    ProjectileManager();                           // 0x00574f30
    ~ProjectileManager();                          // 0x00574f80
    void ClearProjectileList();                    // 0x00575060
    void DisableProjectile(MobileProjectile* pProjectile);   // 0x00575310
    void CalculateMovement();                      // 0x00575350
    void ResolveCollisions(float fDeltaTime);      // 0x005753a0
    void SaveProjectiles(TES3File* pFile);         // 0x005754f0
    void LoadProjectiles(TES3File* pFile);         // 0x005755e0: working name
    // Working names for the next two.
    MobileProjectile* CreateProjectile(Object* pObject, MobileActor* pFiringActor);   // 0x00575100
    void Update();                                 // 0x00575410

    IteratedList m_kActiveProjectiles;   // +0x00 (MobileProjectile*)
    NiNode* m_pRootNode;                 // +0x14: working name; splashes hang here too
    CriticalSection m_kCriticalSection;  // +0x18
};
MW_ASSERT_OFFSET(ProjectileManager, m_kCriticalSection, 0x18);

#endif // GAME_PROJECTILE_MANAGER_H
