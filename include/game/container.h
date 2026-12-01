// TES3::Container: a container record (MWSE layout).
#ifndef GAME_CONTAINER_H
#define GAME_CONTAINER_H

#include <game/actor.h>

class Container : public Actor {
public:
    Container();                 // 0x004a3be0
    virtual ~Container();        // 0x004a3ca0

    char* m_pcName;              // +0x6C
    char* m_pcModel;             // +0x70
    char* m_pcScript;            // +0x74: the script's id until it is resolved (MWSE: Script*)
    float m_fCapacity;           // +0x78
};
MW_ASSERT_OFFSET(Container, m_pcName, 0x6C);
MW_ASSERT_SIZE(Container, 0x7C);

#endif // GAME_CONTAINER_H
