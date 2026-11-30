// Magic in effect: one MagicSourceInstance per cast (MWSE layout), looked up by
// serial number through the MagicInstanceController.
#ifndef GAME_MAGIC_INSTANCE_H
#define GAME_MAGIC_INSTANCE_H

#include <game/magic.h>

class ItemData;
class MobileProjectile;

class MagicSourceInstance : public BaseObject {
public:
    float m_fOverrideCastChance;            // +0x10
    Reference* m_pTarget;                   // +0x14
    bool m_bBypassResistances;              // +0x18
    char m_pad19[3];
    char m_aEffects[8][0x10];               // +0x1C: one hash map per effect, keyed by object id
    MobileProjectile* m_pMagicProjectile;   // +0x9C
    MagicSourceCombo m_kSourceCombo;        // +0xA0
    unsigned int m_uiSerialNumber;          // +0xA8
};
MW_ASSERT_OFFSET(MagicSourceInstance, m_kSourceCombo, 0xA0);
MW_ASSERT_OFFSET(MagicSourceInstance, m_uiSerialNumber, 0xA8);

class MagicInstanceController {
public:
    void FUN_00454df0(ItemData* pItemData);   // retires an item's constant effect
    void FUN_00454f90(Reference* pReference);   // retires the magic a reference cast
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);   // 0x004553b0
};

#endif // GAME_MAGIC_INSTANCE_H
