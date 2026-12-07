// TES3::StartScript (SSCR): a script run when a game starts.
#ifndef GAME_START_SCRIPT_H
#define GAME_START_SCRIPT_H

#include <game/object.h>

class NonDynamicData;
class Script;

class StartScript : public BaseObject {
public:
    StartScript();                                       // 0x00482870
    virtual ~StartScript();                              // 0x00482900
    virtual bool LoadObjectSpecific(TES3File* pFile);    // 0x04: 0x00482a00
    virtual bool SaveRecordSpecific(TES3File* pFile);    // 0x08: 0x00482930
    // Working names.
    void CopyFrom(StartScript* pFrom);                   // 0x00482ac0
    void ResolveScript(NonDynamicData* pData);           // 0x00482bc0

    char m_szID[32];              // +0x10
    // The script's name until it is resolved, which sets the shared strings
    // flag; the script afterwards.
    union {
        char* m_pcScriptName;
        Script* m_pScript;
    };                            // +0x30
};
MW_ASSERT_SIZE(StartScript, 0x34);

#endif // GAME_START_SCRIPT_H
