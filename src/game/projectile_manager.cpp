// The projectile manager: steps every active projectile's collisions.
#include <game/projectile_manager.h>

void ProjectileManager::ResolveCollisions(float fDeltaTime) {
    m_kCriticalSection.Enter("ProjectileManager::ResolveCollisions");
    for (IteratedList::Node* p = m_kActiveProjectiles.GetFirst(); p; p = m_kActiveProjectiles.GetNext()) {
        MobileProjectile* pProjectile = (MobileProjectile*)p->m_pData;
        if (pProjectile) {
            IteratedList::Node* pCursor = m_kActiveProjectiles.m_pCursor;
            pProjectile->GatherCollisions(fDeltaTime);
            pProjectile->ResolveCollisions();
            m_kActiveProjectiles.m_pCursor = pCursor;
        }
    }
    m_kCriticalSection.Leave();
}
