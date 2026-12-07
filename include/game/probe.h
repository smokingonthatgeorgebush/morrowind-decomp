// TES3::Probe: a probe record. MWSE derives it from Lockpick; the original
// constructor does not call Lockpick's (MWSE layout).
#ifndef GAME_PROBE_H
#define GAME_PROBE_H

#include <game/iterated_list.h>
#include <game/object.h>

class Probe : public PhysicalObject {
public:
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a6c70
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a6a20
    Probe();                       // 0x004a68f0
    virtual ~Probe();              // 0x004a69b0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a6b70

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
MW_ASSERT_SIZE(Probe, 0xB8);

#endif // GAME_PROBE_H
