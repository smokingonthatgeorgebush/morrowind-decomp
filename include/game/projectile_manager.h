// The projectile manager (MWSE: ProjectileController).
#ifndef GAME_PROJECTILE_MANAGER_H
#define GAME_PROJECTILE_MANAGER_H

#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/mobile.h>

class ProjectileManager {
public:
    void ResolveCollisions(float fDeltaTime);

    IteratedList m_kActiveProjectiles;   // +0x00 (MobileProjectile*)
    int m_iUnknown14;                    // +0x14
    CriticalSection m_kCriticalSection;  // +0x18
};
MW_ASSERT_OFFSET(ProjectileManager, m_kCriticalSection, 0x18);

#endif // GAME_PROJECTILE_MANAGER_H
