// TES3::GlobalVariable: a script global (MWSE layout).
#ifndef GAME_GLOBAL_VARIABLE_H
#define GAME_GLOBAL_VARIABLE_H

#include <game/object.h>

class GlobalVariable : public BaseObject {
public:
    GlobalVariable();                                   // 0x004ad980
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004ada60
    void CopyFrom(GlobalVariable* pFrom);               // 0x004adb80: working name
    float GetFloatValue() { return m_fValue; }          // 0x0050f570 out of line
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004ada00

    char m_szName[32];        // +0x10
    char m_cValueType;        // +0x30: 's', 'l' or 'f'
    char m_pad31[3];
    float m_fValue;           // +0x34
};
MW_ASSERT_OFFSET(GlobalVariable, m_fValue, 0x34);
MW_ASSERT_SIZE(GlobalVariable, 0x38);

#endif // GAME_GLOBAL_VARIABLE_H
