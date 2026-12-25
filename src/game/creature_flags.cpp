// Creature flag tests.
#include <game/creature.h>

bool Creature::CanSwim() {
    if ((m_uiActorFlags & CREATURE_FLAG_BIPED) || (m_uiActorFlags & CREATURE_FLAG_SWIMS)) return true;
    return false;
}

bool Creature::CanWalk() {
    if ((m_uiActorFlags & CREATURE_FLAG_BIPED) || (m_uiActorFlags & CREATURE_FLAG_WALKS)) return true;
    return false;
}
