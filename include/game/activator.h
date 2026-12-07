// TES3::Activator: an activator record (MWSE layout).
#ifndef GAME_ACTIVATOR_H
#define GAME_ACTIVATOR_H

#include <game/object.h>

class Activator : public SceneObject {
public:
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x0049fd20
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x0049fad0
    Activator();                 // 0x0049f990
    virtual ~Activator();        // 0x0049fa50
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x0049fb20
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x0049fc70

    char* m_pcModel;             // +0x34
    char* m_pcName;              // +0x38
    char* m_pcScript;            // +0x3C: the script's id until it is resolved (MWSE: Script*)
};
MW_ASSERT_SIZE(Activator, 0x40);

// Constructors set it to a description of what they build.
extern const char* g_pcAnimGroupListName;   // 0x007c952c

#endif // GAME_ACTIVATOR_H
