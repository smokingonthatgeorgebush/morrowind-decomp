// TES3::Armor: an armour record (MWSE layout).
#ifndef GAME_ARMOR_H
#define GAME_ARMOR_H

#include <game/iterated_list.h>
#include <game/object.h>
#include <game/wearable_part.h>

class BodyPartManager;
class MobileActor;
class NPC;

// The slots, as in g_apcArmorSlotNames.
enum {
    ARMOR_SLOT_HELMET = 0,
    ARMOR_SLOT_CUIRASS = 1,
    ARMOR_SLOT_LEFT_PAULDRON = 2,
    ARMOR_SLOT_RIGHT_PAULDRON = 3,
    ARMOR_SLOT_GREAVES = 4,
    ARMOR_SLOT_BOOTS = 5,
    ARMOR_SLOT_LEFT_GAUNTLET = 6,
    ARMOR_SLOT_RIGHT_GAUNTLET = 7,
    ARMOR_SLOT_SHIELD = 8,
    ARMOR_SLOT_LEFT_BRACER = 9,
    ARMOR_SLOT_RIGHT_BRACER = 10
};

// The weight GMST of each armour slot (iHelmWeight, iCuirassWeight, ...).
extern int g_aiArmorSlotWeightGMSTs[];   // 0x007944cc

class Armor : public PhysicalObject {
public:
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004a06c0
    virtual bool SaveRecordSpecific(TES3File* pFile);        // 0x08 (override): 0x004a09c0
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a0bf0
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a0550
    Armor();                                                                      // 0x004a0360
    virtual ~Armor();                                                             // 0x004a0450
    const char* GetSlotName();                                                    // 0x004a1270
    // Working names.
    BodyPart* GetPartBodyPart(int iFemale, int iIndex);                           // 0x004a12f0: iFemale is compared with 1
    virtual bool IsLeftPartOfPair();   // 0xB8 (override): 0x004a1310: left pauldron, gauntlet, bracer
    int GetWeightClass();                                                         // 0x004a0f30 (also inlined): 0 light, 1 medium, 2 heavy
    float CalculateArmorRatingForNPC(NPC* pNPC);                                  // 0x004a0fd0: from the record's skills
    float CalculateArmorRating(MobileActor* pMobile);                             // 0x004a1120
    void SetupBodyParts(BodyPartManager* pManager, int iFemale, bool bFirstPerson);    // 0x004a1280: iFemale is compared with 1

    IteratedList m_kStolenList;    // +0x30
    char* m_pcName;                // +0x44
    char* m_pcModel;               // +0x48
    Script* m_pScript;             // +0x4C
    char* m_pcIcon;                // +0x50
    WearablePart m_akParts[7];     // +0x54
    int m_iSlot;                   // +0xA8
    float m_fWeight;               // +0xAC
    int m_iValue;                  // +0xB0
    int m_iMaxCondition;           // +0xB4
    int m_iEnchantCapacity;        // +0xB8
    unsigned int m_uiArmorRating;  // +0xBC: converted to float unsigned (MWSE: int)
    Enchantment* m_pEnchantment;   // +0xC0
};
MW_ASSERT_OFFSET(Armor, m_akParts, 0x54);
MW_ASSERT_OFFSET(Armor, m_iSlot, 0xA8);
MW_ASSERT_SIZE(Armor, 0xC4);

extern const char* g_apcArmorSlotNames[];   // 0x007944f8: "Helmet", "Cuirass", ...

#endif // GAME_ARMOR_H
