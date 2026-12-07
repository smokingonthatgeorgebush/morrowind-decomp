// TES3::RepairTool: a repair tool record (MWSE layout).
#ifndef GAME_REPAIR_TOOL_H
#define GAME_REPAIR_TOOL_H

#include <game/iterated_list.h>
#include <game/object.h>

class RepairTool : public PhysicalObject {
public:
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a7160
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a6f10
    RepairTool();                  // 0x004a6de0
    virtual ~RepairTool();         // 0x004a6ea0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a7060

    IteratedList m_kStolenList;        // +0x30
    char m_szName[32];                 // +0x44
    char* m_pcScript;                  // +0x64: the script's id until it is resolved (MWSE: Script*)
    char m_szModel[32];                // +0x68
    char m_szIcon[32];                 // +0x88
    float m_fWeight;                   // +0xA8
    int m_iValue;                      // +0xAC
    unsigned short m_usMaxCondition;   // +0xB0
    short m_sUnknownB2;                // +0xB2
    float m_fQuality;                  // +0xB4
};
MW_ASSERT_SIZE(RepairTool, 0xB8);

#endif // GAME_REPAIR_TOOL_H
