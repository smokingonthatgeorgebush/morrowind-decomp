// Weapon: the base object of a weapon (MWSE layout).
#ifndef GAME_WEAPON_H
#define GAME_WEAPON_H

#include <game/object.h>
#include <game/iterated_list.h>

// MWSE's WeaponType.
enum WeaponType {
    WEAPON_TYPE_SHORT_BLADE_ONE_HAND = 0,
    WEAPON_TYPE_LONG_BLADE_ONE_HAND = 1,
    WEAPON_TYPE_LONG_BLADE_TWO_CLOSE = 2,
    WEAPON_TYPE_BLUNT_ONE_HAND = 3,
    WEAPON_TYPE_BLUNT_TWO_CLOSE = 4,
    WEAPON_TYPE_BLUNT_TWO_WIDE = 5,
    WEAPON_TYPE_SPEAR_TWO_WIDE = 6,
    WEAPON_TYPE_AXE_ONE_HAND = 7,
    WEAPON_TYPE_AXE_TWO_HAND = 8,
    WEAPON_TYPE_BOW = 9,
    WEAPON_TYPE_CROSSBOW = 10,
    WEAPON_TYPE_THROWN = 11,
    WEAPON_TYPE_ARROW = 12,
    WEAPON_TYPE_BOLT = 13
};

// A weapon from its weight on, as its WPDT record holds it and a getter
// returns it.
struct WeaponData {
    float m_fWeight;                     // +0x00
    int m_iValue;                        // +0x04
    signed char m_cWeaponType;           // +0x08
    char m_pad09;
    unsigned short m_usMaxCondition;     // +0x0A
    float m_fSpeed;                      // +0x0C
    float m_fReach;                      // +0x10
    unsigned short m_usEnchantCapacity;  // +0x14
    unsigned char m_ucChopMin;           // +0x16
    unsigned char m_ucChopMax;           // +0x17
    unsigned char m_ucSlashMin;          // +0x18
    unsigned char m_ucSlashMax;          // +0x19
    unsigned char m_ucThrustMin;         // +0x1A
    unsigned char m_ucThrustMax;         // +0x1B
};

class Weapon : public PhysicalObject {
public:
    WeaponData* GetWeaponData();         // 0x0050fcc0: (WeaponData*)&m_fWeight
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004f2190
    virtual bool SaveRecordSpecific(TES3File* pFile);        // 0x08 (override): 0x004f2490
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004f2600
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004f2060
    bool GetSilver() { return (m_ucMaterialFlags >> 1) & 1; }
    Weapon();                            // 0x004f1ee0
    // The ammunition type a launcher takes (thrown weapons take their own), -1
    // for the rest. Working name.
    int GetAmmoType();                   // 0x004f2810
    virtual ~Weapon();                   // 0x004f1fa0

    IteratedList m_kStolenList;          // +0x30
    char* m_pcName;                      // +0x44
    Script* m_pScript;                   // +0x48: the script's id until resolved
    char* m_pcModel;                     // +0x4C
    char* m_pcIcon;                      // +0x50
    float m_fWeight;                     // +0x54
    int m_iValue;                        // +0x58
    signed char m_cWeaponType;           // +0x5C
    char m_pad5D;
    unsigned short m_usMaxCondition;     // +0x5E
    float m_fSpeed;                      // +0x60
    float m_fReach;                      // +0x64
    unsigned short m_usEnchantCapacity;  // +0x68
    unsigned char m_ucChopMin;           // +0x6A
    unsigned char m_ucChopMax;           // +0x6B
    unsigned char m_ucSlashMin;          // +0x6C
    unsigned char m_ucSlashMax;          // +0x6D
    unsigned char m_ucThrustMin;         // +0x6E
    unsigned char m_ucThrustMax;         // +0x6F
    // Bit 0 ignores normal weapon resistance, bit 1 silver. Read as a byte
    // (MWSE: unsigned int).
    unsigned char m_ucMaterialFlags;     // +0x70
    char m_pad71[3];
    Enchantment* m_pEnchantment;         // +0x74
};
MW_ASSERT_OFFSET(Weapon, m_fSpeed, 0x60);
MW_ASSERT_OFFSET(Weapon, m_pEnchantment, 0x74);

// The skill each weapon type trains (MWSE WeaponType order).
extern int g_aiWeaponTypeSkills[];   // 0x007a8c0c
// The animation group each weapon type is held in. Working name.
extern unsigned char g_aucWeaponTypeAnimationGroups[];   // 0x007a8c44

#endif // GAME_WEAPON_H
