// MobileObject::UpdateLighting.
#include <game/data_handler.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>

static const float LIGHT_UPDATE_DISTANCE_SQUARED = 4096.0f;   // 64 units

static inline float GetDistanceSquared(const NiPoint3& kFirst, const NiPoint3& kSecond) {
    float fX = kFirst.x - kSecond.x;
    float fY = kFirst.y - kSecond.y;
    float fZ = kFirst.z - kSecond.z;
    return fX * fX + fY * fY + fZ * fZ;
}

void MobileObject::UpdateLighting() {
    NiPoint3& kLastPosition = *(NiPoint3*)m_afPositionAtLastLightUpdate;
    // Bit 7: lit before.
    if (GetDistanceSquared(kLastPosition, m_pReference->m_kPosition) > LIGHT_UPDATE_DISTANCE_SQUARED || !GetActorBit(7)) {
        // The player has a first person body as well.
        if (this == (MobileObject*)g_pWorldController->GetMobilePlayer()) {
            g_pDataHandler->SetDynamicLightingForReference(g_pWorldController->GetMobilePlayer()->m_pReference);
            g_pDataHandler->SetDynamicLightingForReference(g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference);
            g_pWorldController->m_pMobManager->UpdatePlayerCamera();
        } else {
            g_pDataHandler->SetDynamicLightingForReference(m_pReference);
        }
        if (m_pLightMagicEffectData) g_pDataHandler->UpdateLightOfMobile(this);
        if (this == (MobileObject*)g_pWorldController->GetMobilePlayer()) {
            g_pDataHandler->UpdateLightingForReference(g_pWorldController->GetMobilePlayer()->m_pReference);
            g_pDataHandler->UpdateLightingForReference(g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference);
        } else {
            g_pDataHandler->UpdateLightingForReference(m_pReference);
        }
        kLastPosition = m_pReference->m_kPosition;
        m_uiActorFlags |= 0x80;
    }
}
