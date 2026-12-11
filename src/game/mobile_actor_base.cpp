// MobileActor: the actor object behind it.
#include <game/mobile.h>
#include <game/reference.h>

Actor* MobileActor::GetActorBase() {
    if (!m_pReference) return 0;
    return (Actor*)m_pReference->m_pBaseObject;
}
