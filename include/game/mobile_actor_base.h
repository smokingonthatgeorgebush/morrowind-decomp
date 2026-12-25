// MobileActor::GetActorBase, for the callers that inline it.
#ifndef GAME_MOBILE_ACTOR_BASE_H
#define GAME_MOBILE_ACTOR_BASE_H

#include <game/actor.h>
#include <game/mobile.h>
#include <game/reference.h>

inline Actor* MobileActor::GetActorBaseInline() {
    if (!m_pReference) return 0;
    return (Actor*)m_pReference->m_pBaseObject;
}

#endif // GAME_MOBILE_ACTOR_BASE_H
