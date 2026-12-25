// TES3::CombatSession: how an actor fights, picking its next weapon, spell or
// potion (MWSE names the class; the members are working names).
#ifndef GAME_COMBAT_SESSION_H
#define GAME_COMBAT_SESSION_H

#include <game/mobile.h>
#include <game/path_search.h>
#include <list>

class Spell;
struct EquipmentStack;
class IteratedList;

// The start of a weapon record's stats, from Weapon::m_fWeight on.
struct WeaponStats {
    float m_fWeight;             // +0x00
    int m_iValue;                // +0x04
    signed char m_cWeaponType;   // +0x08
    char m_pad09;
    unsigned short m_usMaxCondition;   // +0x0A
    float m_fSpeed;                    // +0x0C
    float m_fReach;                    // +0x10
    unsigned short m_usEnchantCapacity;   // +0x14
    unsigned char m_ucChopMin;         // +0x16
    unsigned char m_ucChopMax;         // +0x17
    unsigned char m_ucSlashMin;        // +0x18
    unsigned char m_ucSlashMax;        // +0x19
    unsigned char m_ucThrustMin;       // +0x1A
    unsigned char m_ucThrustMax;       // +0x1B
};

// Which counter-effects a magic effect has, 143 where there is none.
extern int g_aiCounterEffects[][5];   // 0x00787950: working name

// Straight-line and height distances between two points. Working names.
float GetPointDistance(const NiPoint3* pFirst, const NiPoint3* pSecond);   // 0x0053ad70
float GetHeightDifference(const NiPoint3* pFirst, const NiPoint3* pSecond);   // 0x0053adb0
float GetDistanceToActorBounds(MobileActor* pActor, MobileActor* pTarget, bool bKeepHeight);   // 0x0053add0
// Whether the first actor can strike the second, and from how far.
bool IsInStrikingRange(MobileActor* pActor, MobileActor* pTarget, float* pfRange, int iUnknown);   // 0x00554e50
// How far a strike from a point in a direction reaches the target; 0 for not at
// all. Working name.
float GetHitDistance(MobileActor* pAttacker, MobileActor* pTarget, NiPoint3* pFrom, WorldPoint* pDirection, NiPoint3* pAngle);   // 0x00554f20
// Makes the target the one the attacker hits if it is closer than *pfClosest.
// Working names.
void ConsiderWeaponHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection);   // 0x00554870
bool IsCloserTouchHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection);   // 0x00554ba0
// Finds the actor that a weapon swing hits.
void CombatPhysicalHitDetection(MobileActor* pActor);            // 0x00554960
// Whichever of the actor's speeds applies to how it is moving. Working name.
float GetCurrentMoveSpeed(MobileActor* pActor);                  // 0x00548d20

class CombatSession {
public:
    CombatSession(MobileActor* pActor);                              // 0x00537120
    ~CombatSession();                                                // 0x005372f0
    // 1 slash, 2 chop, 3 thrust: mostly the strongest of the weapon's.
    int ChooseAttackDirection();                                     // 0x005373b0
    // Adds the spells not already known.
    void AddSpells(std::list<Spell*>& kSpells, IteratedList* pSpells);   // 0x00538ae0
    // Drops the selected action once it can no longer be done.
    void RecheckAction();                                            // 0x00539410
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

    // How much the actor wants to use an enchanted item or a spell on its
    // target, or to run away from it; each remembers the best item or spell.
    // Working names.
    float RateEnchantedItems();                                      // 0x00538940
    float RateAttackSpells();                                        // 0x00538b80
    float RateFleeing();                                             // 0x00538d60

    // One step of the chosen action (working names). Each returns nonzero
    // when the actor can carry on, zero while it is still getting ready.
    int Approach(MobileActor* pActor);                               // 0x00549940
    int Dodge(MobileActor* pActor);                                  // 0x00549b80
    int Aim(MobileActor* pActor);                                    // 0x00549c70
    int CheckVerticalReach(MobileActor* pActor);                     // 0x00549ce0
    int Flee(MobileActor* pActor);                                   // 0x00549da0
    int Attack(MobileActor* pActor);                                 // 0x0054a290
    int CastWithinReach(MobileActor* pActor);                        // 0x0054a500
    int Cast(MobileActor* pActor);                                   // 0x0054a670
    // Targets the closest actor, the player counting as closer than it is.
    int PickNearestTarget(MobileActor* pActor);                      // 0x00549fb0
    int ReadyWeapon(MobileActor* pActor);                            // 0x0054a0b0
    int DrinkPotion(MobileActor* pActor);                            // 0x0054a120
    int ReadyMagic(MobileActor* pActor);                             // 0x0054a180
    int PutAwayWeaponAndShield(MobileActor* pActor);                 // 0x0054a1e0
    int ReadyFists(MobileActor* pActor);                             // 0x0054a240
    // A fighting player who is after the actor becomes its target.
    int RetargetPlayer(MobileActor* pActor);                         // 0x0054a7a0

    float m_fUnknown00;              // +0x00: the distance to fight from
    bool m_bUnknown04;               // +0x04
    char m_pad05[3];
    int m_iAmmoDamage;               // +0x08
    MobileActor* m_pActor;           // +0x0C
    EquipmentStack* m_pUnknown10;    // +0x10: owned
    int m_iUnknown14;                // +0x14
    EquipmentStack* m_pUnknown18;    // +0x18: owned
    ItemStack* m_pBestPotion;        // +0x1C
    Spell* m_pBestSpell;             // +0x20
    void* m_pUnknown24;              // +0x24
    int m_iSelectedAction;           // +0x28
    float m_fBestSpellWeight;        // +0x2C
    float m_fBestPotionWeight;       // +0x30
    std::list<Spell*> m_kSpells;     // +0x34
    float m_fAttackTimer;            // +0x40: seconds since the last attack; working name
    float m_fAttackDelay;            // +0x44: how long to wait; working name
    signed char m_cHasPotions;       // +0x48: -1 until looked for
    signed char m_cHasSpells;        // +0x49
    signed char m_cHasEnchantedItems;   // +0x4A
};
MW_ASSERT_OFFSET(CombatSession, m_pActor, 0x0C);
MW_ASSERT_OFFSET(CombatSession, m_cHasPotions, 0x48);

#endif // GAME_COMBAT_SESSION_H
