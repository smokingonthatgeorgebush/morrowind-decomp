// Weapon: the base object of a weapon (MWSE layout).
#ifndef GAME_WEAPON_H
#define GAME_WEAPON_H

#include <game/object.h>
#include <game/iterated_list.h>

class Weapon : public PhysicalObject {
public:
    Weapon();                            // 0x004f1ee0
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
    unsigned int m_uiMaterialFlags;      // +0x70
    Enchantment* m_pEnchantment;         // +0x74
};
MW_ASSERT_OFFSET(Weapon, m_fSpeed, 0x60);
MW_ASSERT_OFFSET(Weapon, m_pEnchantment, 0x74);

#endif // GAME_WEAPON_H
