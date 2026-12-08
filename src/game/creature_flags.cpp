// Creature flag tests.
#include <game/creature.h>

bool Creature::CanSwim() {
    if ((m_uiActorFlags & 1) || (m_uiActorFlags & 0x10)) return true;
    return false;
}

bool Creature::CanWalk() {
    if ((m_uiActorFlags & 1) || (m_uiActorFlags & 0x40)) return true;
    return false;
}
