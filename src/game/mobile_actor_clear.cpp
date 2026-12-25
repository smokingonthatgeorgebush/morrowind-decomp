// MobileActor::ClearFields, which the constructor and the destructor call.
#include <string.h>
#include <game/mobile.h>
#include <game/reference.h>

extern NiPoint3 g_akPlayerPositions[30];           // 0x007cf3f0
extern unsigned int g_uiPlayerPositionCount;       // 0x007cf638

static inline bool IsZeroPoint(const NiPoint3& kPoint) {
    return kPoint.x == NiPoint3::ZERO.x && kPoint.y == NiPoint3::ZERO.y && kPoint.z == NiPoint3::ZERO.z;
}

// Nothing is released. The player's positions are forgotten whichever actor
// this is.
void MobileActor::ClearFields() {   // 0x0051fd20
    m_sCorpseHourstamp = 0;
    m_usWidthRescaled = 0;
    m_cActorType = 0;
    m_kTurnTarget = NiPoint3::ZERO;
    m_uiActorFlags &= 0x850277FD;
    m_pAIPlanner = 0;
    m_pActorAnimationController = 0;
    m_pReadiedWeapon = 0;
    m_pReadiedAmmo = 0;
    m_pReadiedShield = 0;
    m_pTorchSlot = 0;
    m_sReadiedAmmoCount = 0;
    m_cFriendlyFireHitCount = 0;
    m_iBarterGold = 0;
    m_pPursuit = 0;
    m_pUnknown1BC = 0;
    m_cUnknown226 = 0;
    m_pCombatSession = 0;
    // The effect attributes and the four AI values after them.
    memset(m_aiEffectAttributes, 0, sizeof(m_aiEffectAttributes) + 4 * sizeof(int));
    memset(&m_kCurrentSpell, 0, sizeof(m_kCurrentSpell));
    memset(&m_kCurrentEnchantedItem, 0, sizeof(m_kCurrentEnchantedItem));
    m_pCollidingReference = 0;
    m_iUnknown230 = 1;
    memset(m_apMoreCollidingReferences, 0, sizeof(m_apMoreCollidingReferences));
    m_kLastGoodPosition = NiPoint3::ZERO;
    m_acUnknown229[0] = 0;
    m_fHoldBreathTime = -1.0f;
    m_uiActorFlags &= ~1;
    m_usMovementFlags = 0;
    SetActorFlag8(false);
    if (!IsZeroPoint(g_akPlayerPositions[0])) {
        for (int i = 0; i < 30; i++) g_akPlayerPositions[i] = NiPoint3::ZERO;
    }
    g_uiPlayerPositionCount = 0;
}
