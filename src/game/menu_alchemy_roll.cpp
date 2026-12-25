// The alchemy menu's skill roll.
#include <game/object.h>
#include <game/ui.h>

extern UI_ID g_idMenuAlchemy_mortar_layout;         // 0x007d221c: working name
extern UI_ID g_idMenuAlchemy_object;                // 0x007d2344: working name

int TES3_Rand(unsigned int uiSeed);         // 0x0047b3b0

struct AlchemyStatistic {
    virtual float GetCurrent();                     // 0x00
};
struct AlchemyActor {
    virtual void Unused00();
    virtual void Unused04(); virtual void Unused08(); virtual void Unused0C(); virtual void Unused10();
    virtual void Unused14(); virtual void Unused18(); virtual void Unused1C(); virtual void Unused20();
    virtual void Unused24(); virtual void Unused28(); virtual void Unused2C(); virtual void Unused30();
    virtual void Unused34(); virtual void Unused38(); virtual void Unused3C(); virtual void Unused40();
    virtual void Unused44(); virtual void Unused48(); virtual void Unused4C(); virtual void Unused50();
    virtual void Unused54(); virtual void Unused58(); virtual void Unused5C(); virtual void Unused60();
    virtual void Unused64(); virtual void Unused68(); virtual void Unused6C(); virtual void Unused70();
    virtual void Unused74(); virtual void Unused78(); virtual void Unused7C(); virtual void Unused80();
    virtual void Unused84(); virtual void Unused88(); virtual void Unused8C(); virtual void Unused90();
    virtual void Unused94(); virtual void Unused98(); virtual void Unused9C(); virtual void UnusedA0();
    virtual void UnusedA4(); virtual void UnusedA8(); virtual void UnusedAC(); virtual void UnusedB0();
    virtual void UnusedB4(); virtual void UnusedB8(); virtual void UnusedBC(); virtual void UnusedC0();
    virtual void UnusedC4(); virtual void UnusedC8(); virtual void UnusedCC(); virtual void UnusedD0();
    virtual float GetSkillValue(int iSkill);        // 0xD4: working name
    char m_pad004[0x25C];
    AlchemyStatistic m_kFirst;                      // +0x260: working name
    char m_pad264[0x44];
    AlchemyStatistic m_kSecond;                     // +0x2A8: working name
};
struct AlchemyGame {
    AlchemyActor* GetPlayer();                      // 0x0040ff20
    float GetFloatGameSetting(int iGameSetting);    // 0x0040f950
};
extern AlchemyGame* g_pAlchemyGame;                 // 0x007c67dc

// NOT MATCHING YET (0x0059d610): 2 bytes; the property's result buffer goes
// through ecx in the original and edx in ours. The parentheses around the first
// GetCurrent() put its multiplication where the original has it. Tried for the
// key: a named PropertyKey, a cast, PropertyValue and int results, and
// the assignment inside the if.
float TES3_alchemySkillRoll() {   // 0x0059d610
    Element* pMenu = UI_FindMenu(g_idMenuAlchemy);
    float fResult = -1.0f;
    if (pMenu) {
        float fSkill = g_pAlchemyGame->GetPlayer()->GetSkillValue(0x10);
        float fSecond = (g_pAlchemyGame->GetPlayer()->m_kSecond.GetCurrent()) * 0.1f;
        float fTotal = g_pAlchemyGame->GetPlayer()->m_kFirst.GetCurrent() * 0.1f + fSkill + fSecond;
        if (TES3_Rand(0) % 100 > fTotal) return -1.0f;
        Element* pSlot = pMenu->Get58(g_idMenuAlchemy_mortar_layout);
        float fQuality = 0.0f;
        Object* pObject = (Object*)pSlot->GetProperty(*(PropertyKey*)&g_idMenuAlchemy_object, 8, 0, 0).m_pPointer;
        if (pObject) fQuality = pObject->GetQuality();
        fResult = g_pAlchemyGame->GetFloatGameSetting(GMST_fPotionStrengthMult) * fQuality * fTotal;
    }
    return fResult;
}
