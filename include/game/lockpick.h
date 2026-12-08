// TES3::Lockpick: a lockpick record (MWSE layout).
#ifndef GAME_LOCKPICK_H
#define GAME_LOCKPICK_H

#include <game/iterated_list.h>
#include <game/object.h>

class Lockpick : public PhysicalObject {
public:
    virtual void SetModelPath(const char* pcPath);   // 0xFC (override)
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a61b0
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a5f10
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a5f60
    Lockpick();                    // 0x004a5de0
    virtual ~Lockpick();           // 0x004a5ea0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a60b0

    IteratedList m_kStolenList;        // +0x30
    char m_szName[32];                 // +0x44
    char* m_pcScript;                  // +0x64: the script's id until it is resolved (MWSE: Script*)
    char m_szModel[32];                // +0x68
    char m_szIcon[32];                 // +0x88
    float m_fWeight;                   // +0xA8
    int m_iValue;                      // +0xAC
    float m_fQuality;                  // +0xB0
    unsigned short m_usMaxCondition;   // +0xB4
    short m_sUnknownB6;                // +0xB6
};
MW_ASSERT_SIZE(Lockpick, 0xB8);

#endif // GAME_LOCKPICK_H
