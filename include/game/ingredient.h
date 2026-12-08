// TES3::Ingredient: an ingredient record (MWSE layout).
#ifndef GAME_INGREDIENT_H
#define GAME_INGREDIENT_H

#include <game/iterated_list.h>
#include <game/object.h>

class Ingredient : public PhysicalObject {
public:
    virtual void SetModelPath(const char* pcPath);   // 0xFC (override)
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a5c70
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a5970
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a59d0
    Ingredient();                  // 0x004a57f0
    virtual ~Ingredient();         // 0x004a5900
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a5b70

    IteratedList m_kStolenList;        // +0x30
    char m_szName[32];                 // +0x44
    char m_szModel[32];                // +0x64
    char* m_pcScript;                  // +0x84: the script's id until it is resolved (MWSE: Script*)
    char m_szIcon[32];                 // +0x88
    float m_fWeight;                   // +0xA8
    int m_iValue;                      // +0xAC
    int m_aiEffects[4];                // +0xB0: -1 none
    int m_aiEffectSkillIDs[4];         // +0xC0
    int m_aiEffectAttributeIDs[4];     // +0xD0
};
MW_ASSERT_SIZE(Ingredient, 0xE0);

#endif // GAME_INGREDIENT_H
