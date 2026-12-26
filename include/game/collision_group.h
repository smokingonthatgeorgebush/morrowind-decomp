// NiCollisionGroup as an object that can be made: its size and constructor,
// which NetImmerse's own header does not declare yet.
#ifndef GAME_COLLISION_GROUP_H
#define GAME_COLLISION_GROUP_H

#include <ni/NiCollisionGroup.h>

class CollisionGroup : public NiCollisionGroup {
public:
    CollisionGroup();        // 0x006fd310
    ~CollisionGroup();       // 0x006fd390

    char m_acData[0x30];     // +0x00: not mapped yet
};

#endif // GAME_COLLISION_GROUP_H
