// MobileActor's active test, for the callers that inline it.
#ifndef GAME_MOBILE_ACTIVE_H
#define GAME_MOBILE_ACTIVE_H

#include <game/mobile.h>
#include <game/reference.h>

static inline bool IsInSimulation(const MobileObject* pMobile) {
    return (pMobile->m_uiActorFlags >> 2) & 1;
}

// Reads the flag twice, through a getter each time: that is what the original
// code shows wherever this is inlined (docs/vc6-idioms.md).
inline bool MobileActor::IsActiveInline() {
    if (IsInSimulation(this) && m_pReference && m_pReference->GetDisabled()) return false;
    return IsInSimulation(this);
}

#endif // GAME_MOBILE_ACTIVE_H
