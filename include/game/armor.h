// TES3::Armor: an armour record (MWSE layout).
#ifndef GAME_ARMOR_H
#define GAME_ARMOR_H

#include <game/iterated_list.h>
#include <game/object.h>
#include <game/wearable_part.h>

class BodyPartManager;

class Armor : public PhysicalObject {
public:
    Armor();                                                                      // 0x004a0360
    virtual ~Armor();                                                             // 0x004a0450
    const char* GetSlotName();                                                    // 0x004a1270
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
    int m_iArmorRating;            // +0xBC
    Enchantment* m_pEnchantment;   // +0xC0
};
MW_ASSERT_OFFSET(Armor, m_akParts, 0x54);
MW_ASSERT_OFFSET(Armor, m_iSlot, 0xA8);
MW_ASSERT_SIZE(Armor, 0xC4);

extern const char* g_apcArmorSlotNames[];   // 0x007944f8: "Helmet", "Cuirass", ...

#endif // GAME_ARMOR_H
