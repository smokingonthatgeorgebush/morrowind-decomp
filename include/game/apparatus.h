// TES3::Apparatus: an alchemy apparatus record (MWSE layout).
#ifndef GAME_APPARATUS_H
#define GAME_APPARATUS_H

#include <game/iterated_list.h>
#include <game/object.h>

class Apparatus : public PhysicalObject {
public:
    virtual void SetModelPath(const char* pcPath);   // 0xFC (override)
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a01e0
    Apparatus();                   // 0x0049fe70
    virtual ~Apparatus();          // 0x0049ff30
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x0049ffa0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a00f0

    IteratedList m_kStolenList;        // +0x30
    char m_szModel[32];                // +0x44
    char m_szName[32];                 // +0x64
    char* m_pcScript;                  // +0x84: the script's id until it is resolved (MWSE: Script*)
    char m_szIcon[32];                 // +0x88
    int m_iType;                       // +0xA8
    float m_fQuality;                  // +0xAC
    float m_fWeight;                   // +0xB0
    long m_lValue;                     // +0xB4
};
MW_ASSERT_SIZE(Apparatus, 0xB8);

#endif // GAME_APPARATUS_H
