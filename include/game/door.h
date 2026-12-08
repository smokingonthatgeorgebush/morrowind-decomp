// TES3::Door: a door record (MWSE layout).
#ifndef GAME_DOOR_H
#define GAME_DOOR_H

#include <game/object.h>

class Door : public SceneObject {
public:
    virtual void SetModelPath(const char* pcPath);   // 0xFC (override)
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a56b0
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a53d0
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a5420
    Door();                            // 0x004a5300
    virtual ~Door();                   // 0x004a53a0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a55b0

    char m_szName[32];                 // +0x34
    char m_szModel[32];                // +0x54
    Script* m_pScript;                 // +0x74: the script's id until resolved
    Sound* m_pOpenSound;               // +0x78
    Sound* m_pCloseSound;              // +0x7C
};
MW_ASSERT_SIZE(Door, 0x80);

#endif // GAME_DOOR_H
