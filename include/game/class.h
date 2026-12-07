// TES3::Class: a character class record (MWSE layout).
#ifndef GAME_CLASS_H
#define GAME_CLASS_H

#include <game/object.h>

class Class : public BaseObject {
public:
    Class();                                             // 0x004a7ee0
    virtual ~Class();                                    // 0x004a7f90
    virtual void SetID(const char* pcID);                // 0x28 (override): 0x004a8640
    // False if an attribute or a skill is picked twice. Working name.
    bool HasUniquePicks();                               // 0x004a85a0
    virtual bool SaveRecordSpecific(TES3File* pFile);    // 0x08 (override): 0x004a7fc0
    virtual bool LoadObjectSpecific(TES3File* pFile);    // 0x04 (override): 0x004a8050
    void Copy(BaseObject* pFrom);                        // 0x004a8490: in no vtable
    const char* LoadDescription();                       // 0x004a81d0
    void SetDescription(const char* pcDescription);      // 0x004a8200
    void ReadDescription();                              // 0x004a8280: from the source file
    void FreeDescription();                              // 0x004a8450

    char m_szID[32];                           // +0x10
    char m_szName[32];                         // +0x30
    int m_aiAttributes[2];                     // +0x50
    int m_iSpecialization;                     // +0x58
    int m_aiSkills[10];                        // +0x5C: five minor/major pairs
    bool m_bPlayable;                          // +0x84 (MWSE: playable)
    unsigned int m_uiServices;                 // +0x88
    char* m_pcDescription;                     // +0x8C
    unsigned int m_uiDescriptionFileOffset;    // +0x90
};
MW_ASSERT_OFFSET(Class, m_pcDescription, 0x8C);
MW_ASSERT_SIZE(Class, 0x94);

#endif // GAME_CLASS_H
