// TES3::Clothing: a clothing record (MWSE layout).
#ifndef GAME_CLOTHING_H
#define GAME_CLOTHING_H

#include <game/iterated_list.h>
#include <game/object.h>
#include <game/wearable_part.h>

class BodyPartManager;

class Clothing : public PhysicalObject {
public:
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004a2fd0
    virtual bool SaveRecordSpecific(TES3File* pFile);        // 0x08 (override): 0x004a3340
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a3590
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a2e60
    Clothing();                          // 0x004a2c70
    virtual ~Clothing();                 // 0x004a2d60
    const char* GetSlotName();           // 0x004a38e0
    void SetupBodyParts(BodyPartManager* pManager, int iFemale, bool bFirstPerson);   // 0x004a38f0: iFemale is compared with 1
    IteratedList m_kStolenList;          // +0x30
    char* m_pcName;                      // +0x44
    Script* m_pScript;                   // +0x48
    char* m_pcModel;                     // +0x4C
    char* m_pcIcon;                      // +0x50
    WearablePart m_akParts[7];           // +0x54
    signed char m_cSlot;                 // +0xA8: ClothingSlot
    char m_padA9[3];
    float m_fWeight;                     // +0xAC
    unsigned short m_usValue;            // +0xB0
    unsigned short m_usEnchantCapacity;  // +0xB2
    Enchantment* m_pEnchantment;         // +0xB4
};
MW_ASSERT_OFFSET(Clothing, m_cSlot, 0xA8);
MW_ASSERT_SIZE(Clothing, 0xB8);

extern const char* g_apcClothingSlotNames[];   // 0x00794524: "Pants", "Shoes", ...

#endif // GAME_CLOTHING_H
