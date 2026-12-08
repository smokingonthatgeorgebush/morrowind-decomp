// TES3::CombatSession: how an actor fights, picking its next weapon, spell or
// potion (MWSE names the class; the members are working names).
#ifndef GAME_COMBAT_SESSION_H
#define GAME_COMBAT_SESSION_H

#include <game/mobile.h>

// The start of a weapon record's stats, from Weapon::m_fWeight on.
struct WeaponStats {
    float m_fWeight;             // +0x00
    int m_iValue;                // +0x04
    signed char m_cWeaponType;   // +0x08
};

class CombatSession {
public:
    // True for a thrown weapon, and for a launcher with ammunition in the
    // inventory; remembers that ammunition's damage.
    bool FindAmmoFor(const WeaponStats* pWeapon);                    // 0x005374d0
    bool CanUseLauncher(const EquipmentStack* pStack);               // 0x005379a0
    // Meant to find a reduced attribute or skill to restore.
    ActiveMagicEffect* FindDrainedStatistic(ActiveMagicEffect* pResult);   // 0x00537c50
    // Weigh the known spells with an effect, or that cure an active effect.
    float WeighSpellsWithEffect(short sEffectID);                    // 0x00537d40
    float WeighSpellsCuring(ActiveMagicEffect kEffect);              // 0x00537e50
    void ConsiderSummonSpells();                                     // 0x00537fc0
    void ConsiderFatigueSpells();                                    // 0x005380a0
    void ConsiderRestoreSpells();                                    // 0x005380f0
    void ConsiderCureSpells();                                       // 0x00538140
    void ConsiderTargetSpells();                                     // 0x00538240
    // The same again with the potions in the inventory.
    float ChooseAlchemyWithEffect(short sEffectID);                  // 0x00538330
    float WeighAlchemyCuring(ActiveMagicEffect kEffect);             // 0x00538400
    void ConsiderSummonPotions();                                    // 0x00538540
    void ConsiderCombatPotions();                                    // 0x00538620
    void ConsiderFatiguePotions();                                   // 0x005386b0
    void ConsiderRestorePotions();                                   // 0x00538700
    void ConsiderCurePotions();                                      // 0x00538750
    void ConsiderTargetPotions();                                    // 0x00538850

    float m_fUnknown00;              // +0x00
    bool m_bUnknown04;               // +0x04
    char m_pad05[3];
    int m_iAmmoDamage;               // +0x08
    MobileActor* m_pActor;           // +0x0C
    ItemStack* m_pUnknown10;         // +0x10
    int m_iUnknown14;                // +0x14
    ItemStack* m_pUnknown18;         // +0x18
    ItemStack* m_pBestPotion;        // +0x1C
    int m_iUnknown20;                // +0x20
    void* m_pUnknown24;              // +0x24
    int m_iSelectedAction;           // +0x28
    float m_fUnknown2C;              // +0x2C
    float m_fBestPotionWeight;       // +0x30
    char m_aSpells[0xC];             // +0x34: a std::list of Spell pointers
    int m_iUnknown40;                // +0x40
    int m_iUnknown44;                // +0x44
    signed char m_cHasPotions;       // +0x48: -1 until looked for
    signed char m_cHasSpells;        // +0x49
    signed char m_cUnknown4A;        // +0x4A
};
MW_ASSERT_OFFSET(CombatSession, m_pActor, 0x0C);
MW_ASSERT_OFFSET(CombatSession, m_cHasPotions, 0x48);

#endif // GAME_COMBAT_SESSION_H
