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
// Whether an actor is close enough to the target and can see it.
bool CanReachActor(MobileActor* pActor, MobileActor* pTarget, float fRange);   // 0x0053b830
// How far a strike from a point in a direction reaches the target; 0 for not at
// all. Working name.
float GetHitDistance(MobileActor* pAttacker, MobileActor* pTarget, NiPoint3* pFrom, WorldPoint* pDirection, NiPoint3* pAngle);   // 0x00554f20
// Makes the target the one the attacker hits if it is closer than *pfClosest.
// Working names.
void ConsiderWeaponHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection);   // 0x00554870
bool IsCloserTouchHit(MobileActor* pAttacker, NiNode* pFrom, MobileActor* pTarget, float* pfClosest, WorldPoint kDirection);   // 0x00554ba0
// Finds the actor that a weapon swing hits.
void CombatPhysicalHitDetection(MobileActor* pActor);            // 0x00554960
// Finds the actor that a touch spell hits (MWSE).
MobileActor* CombatTouchMagicHitDetection(MobileActor* pActor);  // 0x00554c30
// Whether the attacker's blow hits its hit target, and whether that one's
// shield stops it (MWSE).
bool CombatHitRoll(MobileActor* pAttacker, int bThrown, unsigned int* puiMagicSerial);   // 0x00555290
bool CombatBlockRoll(MobileActor* pAttacker);                    // 0x005557f0
// Whichever of the actor's speeds applies to how it is moving. Working name.
float GetCurrentMoveSpeed(MobileActor* pActor);                  // 0x00548d20

// Something each session owns; nothing found so far reads it. Working name.
struct CombatSessionRecord {
    CombatSessionRecord() {
        m_sUnknown00 = -1;
        m_cUnknown02 = -1;
        m_cUnknown03 = -1;
        m_cUnknown04 = -1;
        m_iUnknown08 = 0;
        m_iUnknown0C = 0;
        m_iUnknown10 = 0;
        m_iUnknown14 = 0;
    }

    short m_sUnknown00;         // +0x00
    signed char m_cUnknown02;   // +0x02
    signed char m_cUnknown03;   // +0x03
    signed char m_cUnknown04;   // +0x04
    int m_iUnknown08;           // +0x08
    int m_iUnknown0C;           // +0x0C
    int m_iUnknown10;           // +0x10
    int m_iUnknown14;           // +0x14
};

// A spell an actor can use in a fight, as the session's list holds it. It has
// a copy constructor of its own: the list calls _Construct for it. Working name.
struct CombatSpell {
    CombatSpell(Spell* pSpell) { m_pSpell = pSpell; }
    CombatSpell(const CombatSpell& kOther) { m_pSpell = kOther.m_pSpell; }

    Spell* m_pSpell;
};

// What a session has its actor do until it decides again (values as MWSE's
// documentation gives them for selectedAction).
enum CombatAction {
    COMBAT_ACTION_UNDECIDED = 0,
    COMBAT_ACTION_MELEE = 1,
    COMBAT_ACTION_MARKSMAN = 2,
    COMBAT_ACTION_HAND_TO_HAND = 3,
    COMBAT_ACTION_CAST_ON_TOUCH = 4,
    COMBAT_ACTION_CAST_ON_TARGET = 5,
    COMBAT_ACTION_SUMMON = 6,
    COMBAT_ACTION_FLEE = 7,
    COMBAT_ACTION_CAST_ON_SELF = 8,
    COMBAT_ACTION_USE_POTION = 9,
    COMBAT_ACTION_USE_ENCHANTED_ITEM = 10
};

class CombatSession {
public:
    CombatSession(MobileActor* pActor);                              // 0x00537120
    ~CombatSession();                                                // 0x005372f0
    void SelectAction(int iAction) { m_iSelectedAction = iAction; }
    void ClearSpells() { m_kSpells.clear(); }
    void SetHasPotions(signed char cHas) { m_cHasPotions = cHas; }
    void SetHasSpells(signed char cHas) { m_cHasSpells = cHas; }
    void SetHasEnchantedItems(signed char cHas) { m_cHasEnchantedItems = cHas; }
    // 1 slash, 2 chop, 3 thrust: mostly the strongest of the weapon's.
    int ChooseAttackDirection();                                     // 0x005373b0
    // Adds the spells not already known.
    void AddSpells(std::list<CombatSpell>& kSpells, IteratedList* pSpells);   // 0x00538ae0
    // Picks what to do next: potions, items and spells that help the actor
    // first, then the best of weapon, attack spell and running away (MWSE).
    void DetermineNextAction();                                      // 0x00538f00
    // Drops the selected action once it can no longer be done.
    void RecheckAction();                                            // 0x00539410
    // True for a thrown weapon, and for a launcher with ammunition in the
    // inventory; remembers that ammunition's damage.
    bool FindAmmoFor(const WeaponStats* pWeapon);                    // 0x005374d0
    bool CanUseLauncher(const EquipmentStack* pStack);               // 0x005379a0
    // Selects the weapon that does the most damage and returns how much the
    // actor wants to fight with it. Working name.
    float SelectWeapon();                                            // 0x005375a0
    // Selects the best shield to go with a weapon that leaves a hand free, if
    // it protects better than no armour would (MWSE changeEquipment).
    void SelectShield(const EquipmentStack* pWeapon);                // 0x005379e0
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
    int HoldRange(MobileActor* pActor);                        // 0x00549a40: working name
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

    float m_fCombatDistance;         // +0x00: the distance to fight from (GMST fCombatDistance)
    bool m_bUnknown04;               // +0x04
    char m_pad05[3];
    int m_iAmmoDamage;               // +0x08
    MobileActor* m_pActor;           // +0x0C
    EquipmentStack* m_pSelectedWeapon;   // +0x10: owned
    int m_iUnknown14;                // +0x14
    EquipmentStack* m_pSelectedShield;   // +0x18: owned
    ItemStack* m_pBestPotion;        // +0x1C
    Spell* m_pBestSpell;             // +0x20
    CombatSessionRecord* m_pRecord;  // +0x24: owned
    int m_iSelectedAction;           // +0x28
    float m_fBestSpellWeight;        // +0x2C
    float m_fBestPotionWeight;       // +0x30
    std::list<CombatSpell> m_kSpells;     // +0x34
    float m_fAttackTimer;            // +0x40: seconds since the last attack; working name
    float m_fAttackDelay;            // +0x44: how long to wait; working name
    signed char m_cHasPotions;       // +0x48: -1 until looked for
    signed char m_cHasSpells;        // +0x49
    signed char m_cHasEnchantedItems;   // +0x4A
};
MW_ASSERT_OFFSET(CombatSession, m_pActor, 0x0C);
MW_ASSERT_OFFSET(CombatSession, m_cHasPotions, 0x48);

#endif // GAME_COMBAT_SESSION_H
