// TES3::Container: a container record (MWSE layout).
#ifndef GAME_CONTAINER_H
#define GAME_CONTAINER_H

#include <game/actor.h>

class Container : public Actor {
public:
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004a3d20
    Container();                 // 0x004a3be0
    virtual ~Container();        // 0x004a3ca0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a3f60
    virtual void Copy(BaseObject* pFrom, int iUnused);  // 0x24 (override): 0x004a4070

    char* m_pcName;              // +0x6C
    char* m_pcModel;             // +0x70
    char* m_pcScript;            // +0x74: the script's id until it is resolved (MWSE: Script*)
    float m_fCapacity;           // +0x78
};
MW_ASSERT_OFFSET(Container, m_pcName, 0x6C);
MW_ASSERT_SIZE(Container, 0x7C);

// A container placed in the world, with its own inventory.
class ContainerInstance : public Actor {
public:
    ContainerInstance();                                  // 0x004a4410
    virtual bool SaveRecordSpecific(TES3File* pFile);     // 0x08 (override): 0x004a51a0
    virtual void Copy(BaseObject* pFrom, int iUnused);    // 0x24 (override): 0x004a5250

    Container* m_pContainer;     // +0x6C: the base record
};
MW_ASSERT_SIZE(ContainerInstance, 0x70);

// Points a reference at its base container again. Working name.
void ResetReferenceToContainer(Actor* pContainer, Reference* pReference);   // 0x00495690

#endif // GAME_CONTAINER_H
