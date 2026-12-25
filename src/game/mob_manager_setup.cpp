// TES3::MobManager: its constructor.
#include <math.h>
#include <game/collision_group.h>
#include <game/mob_manager.h>
#include <game/ni_pick.h>
#include <game/projectile_manager.h>

// Working names.
extern const float g_fUnitsPerMeter;             // 0x0074b160: 64
extern const float g_fDegreesToRadians;          // 0x0074b164
extern const float g_fGravityAcceleration;       // 0x0074b168: -9.8 meters per second squared
extern float g_fMaxClimbableSlopeDegrees;        // 0x007b2024: 46

static inline void SetVector(float* pfVector, float fX, float fY, float fZ) {
    pfVector[0] = fX;
    pfVector[1] = fY;
    pfVector[2] = fZ;
}

inline void MobManager::SetMaxClimbableSlope(float fDegrees) {
    m_fMaxClimbableSlopeDegrees = fDegrees;
}

inline void MobManager::SetSlopeDotProduct(float fDegrees) {
    m_fDotProductOfMaxClimbableSlope = (float)cos(fDegrees * g_fDegreesToRadians);
}

MobManager::MobManager() {   // 0x00563240
    g_kMobPick.m_ePickType = NiPick::FIND_FIRST;
    g_kMobPick.m_eSortType = NiPick::SORT;
    g_kMobPick.m_eIntersectType = NiPick::TRIANGLE_INTERSECT;
    g_kMobPick.m_bFrontOnly = true;
    g_kMobPick.m_bReturnTexture = false;
    g_kMobPick.m_bReturnNormal = true;
    g_kMobPick.m_bReturnColor = false;
    g_kMobPick.m_bReturnSmoothNormal = false;
    g_kMobPick.m_bObserveAppCullFlag = true;
    m_pMobCollisionGroup = new CollisionGroup;
    SetVector(m_afGravity, 0.0f, 0.0f, g_fGravityAcceleration * g_fUnitsPerMeter);
    SetVector(m_afTerminalVelocity, 0.0f, 0.0f, -4005.5f);
    SetMaxClimbableSlope(g_fMaxClimbableSlopeDegrees);
    SetSlopeDotProduct(g_fMaxClimbableSlopeDegrees);
    m_pProcessManager = new ProcessManager;
    m_pProjectileManager = new ProjectileManager;
    m_bMobCollisionActive = true;
}
