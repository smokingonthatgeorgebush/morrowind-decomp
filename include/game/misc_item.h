// TES3::Misc: a miscellaneous item record, and the gold piles (MWSE
// layouts).
#ifndef GAME_MISC_ITEM_H
#define GAME_MISC_ITEM_H

#include <game/iterated_list.h>
#include <game/object.h>

class Misc : public PhysicalObject {
public:
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a67a0
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a64a0
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a64f0
    Misc();                            // 0x004a6320
    bool IsKey();                      // 0x004a68c0
    virtual ~Misc();                   // 0x004a6400
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a6680

    IteratedList m_kStolenList;        // +0x30
    char* m_pcName;                    // +0x44
    Script* m_pScript;                 // +0x48
    char* m_pcModel;                   // +0x4C
    char* m_pcIcon;                    // +0x50
    float m_fWeight;                   // +0x54
    long m_lValue;                     // +0x58
    unsigned int m_uiFlags;            // +0x5C
};
MW_ASSERT_OFFSET(Misc, m_pcName, 0x44);

// Gold_001, Gold_005, Gold_010, Gold_025 and Gold_100.
struct GoldData {
    const char* m_pcID;                // +0x00
    int m_iValue;                      // +0x04
    Misc* m_pObject;                   // +0x08
};
extern GoldData g_akGoldData[5];       // 0x00791c58

// The soul gems, Misc_SoulGem_Petty to Misc_SoulGem_Azura.
struct SoulGemData {
    const char* m_pcID;                // +0x00
    const char* m_pcName;              // +0x04
    const char* m_pcModel;             // +0x08
    const char* m_pcIcon;              // +0x0C
    int m_iValue;                      // +0x10
    float m_fWeight;                   // +0x14
    Misc* m_pObject;                   // +0x18
};
extern SoulGemData g_akSoulGemData[6];   // 0x00791c98

// How many gold pieces one of the object is worth: 1 unless it is a gold
// pile.
int Misc_GetGoldStackCount(Misc* pMisc);   // 0x0049a750

#endif // GAME_MISC_ITEM_H
