// MobileActor's active test, for the callers that inline it.
#ifndef GAME_MOBILE_ACTIVE_H
#define GAME_MOBILE_ACTIVE_H

#include <game/mobile.h>
#include <game/reference.h>

inline bool MobileActor::IsActiveInline() {
    bool bActive = (m_uiActorFlags >> 2) & 1;
    if (bActive && m_pReference) {
        bool bDisabled = (m_pReference->m_uiObjectFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

#endif // GAME_MOBILE_ACTIVE_H
