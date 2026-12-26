// The per-effect handlers of a magic effect in progress. They are called
// through the table at 0x007884b0, indexed by effect id, which is what the
// handler names follow.
#ifndef GAME_SPELL_EFFECTS_H
#define GAME_SPELL_EFFECTS_H

#include <typeinfo.h>
#include <game/magic_instance.h>
#include <game/reference.h>
#include <game/vector3.h>

class Armor;
class ItemData;
class Statistic;
class Static;
struct VisualEffect;

// One effect applied to one target. Only the fields used here are declared.
struct MagicEffectInstance {
    Reference* m_pTarget;                 // +0x00
    float m_fResistedPercent;             // +0x04
    int m_iMagnitude;                     // +0x08
    float m_fTimeActive;                  // +0x0C
    float m_fCumulativeMagnitude;         // +0x10
    int m_iState;                         // +0x14
    VisualEffect* m_pVisual;              // +0x18
    union {
        struct {
            // What the effect made or works on (MWSE createdData): a bound
            // item (the gloves use both), the item a Disintegrate effect wears
            // down. The Sound effect keeps its sound in the first one's
            // m_pObject.
            EquipmentStack* m_apCreatedData[2];   // +0x1C
            EquipmentStack* m_pLastUsedWeapon;    // +0x24
            EquipmentStack* m_pLastUsedArmor;     // +0x28
            EquipmentStack* m_pLastUsedShield;    // +0x2C
            EquipmentStack* m_pLastUsedLight;     // +0x30
            EquipmentStack* m_pLastUsedEnchItem;  // +0x34
        };
        // Vampirism: the number of the head the actor had before.
        int m_iHeadNumber;                        // +0x1C
        // The same seven, indexed: bound armour keeps a left-hand piece's
        // stacks at 0 and 2 and any other piece's at 1 and 3.
        EquipmentStack* m_apStacks[7];            // +0x1C
    };

    EquipmentStack* GetStack(int iIndex) { return m_apStacks[iIndex]; }
};
MW_ASSERT_SIZE(MagicEffectInstance, 0x38);

// Takes one of an item out of the reference's inventory, unequipping it first,
// and out of the player's inventory menu. The item data is deleted when
// bDeleteItemData is set. Working name.
void RemoveItemFromReference(Reference* pReference, BaseObject* pItem, ItemData* pItemData, bool bDeleteItemData);   // 0x00465700
// Ends one of an effect's created items (a bound item): tells the player, takes
// it away and frees the stack. Working name.
void RemoveCreatedItem(MagicEffectInstance* pInstance, int iIndex);   // 0x00465670
// Gives the target a bound weapon by id and equips it, remembering what it
// held before so it can be given back. Always returns false. Working name.
bool EquipBoundWeapon(MagicEffectInstance* pInstance, const char* pcWeaponID);   // 0x004657b0
// The Command effects start: the target drops out of combat and follows the
// caster. A follow target it had is remembered in the created data. Working name.
void BeginCommand(MagicSourceInstance* pSource, MagicEffectInstance* pInstance);   // 0x00464fb0
// Undoes BeginCommand. Working name.
void EndCommand(MagicSourceInstance* pSource, MagicEffectInstance* pInstance);   // 0x004650d0
// Gives the target one or two bound armour pieces and equips them,
// remembering what they replace. Working name.
void EquipBoundArmor(MagicEffectInstance* pInstance, Armor* pFirst, Armor* pSecond);   // 0x00465c40
// Takes the bound armour away and gives back what the target wore before.
// Working name.
void RemoveBoundArmor(MagicEffectInstance* pInstance);   // 0x00465f80
// Gives the target the bound armour by id (and its pair) in place of what it
// wears; false when the id is not armour or the target is not an actor.
// MWSE name.
bool SwapBoundArmor(MagicEffectInstance* pInstance, const char* pcItemID, const char* pcPairedItemID);   // 0x00465de0
// Takes the bound weapon away and gives back what the target held before.
// Working name.
void RemoveBoundWeapon(MagicEffectInstance* pInstance);   // 0x004658f0
// The bound weapon effects: a weapon by id while the effect lasts (MWSE name).
void TriggerSpellBoundWeaponEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                                  int iEffectIndex, const char* pcWeaponID);   // 0x00465b70
// Brings in the summoned creature by id, and sends it away. Working names.
void SummonCreature(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iEffectIndex, const char* pcCreatureID);   // 0x004664c0
void UnsummonCreature(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iEffectIndex);   // 0x00466760
// The summon effects: a creature by id while the effect lasts (MWSE name).
void TriggerSpellSummonEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                             int iEffectIndex, const char* pcCreatureID);   // 0x00466950

// Its projectile, if any, is on its way (MWSE).
const int MAGIC_EFFECT_STATE_CAST = 1;
// Setting an instance to this state ends it. Working name.
const int MAGIC_EFFECT_STATE_RETIRED = 7;
// A one-shot effect that has done its work. Working name.
const int MAGIC_EFFECT_STATE_ENDING = 6;

// The resistance that opposes an effect is an EffectAttribute (game/mobile.h);
// this value means nothing opposes it. Working name.
const int NO_RESIST_ATTRIBUTE = 28;

// Adds the effect's magnitude to *pValue (or takes it away), as kType says to
// read the value. 0x00518460 (MWSE: spellEffectEvent).
bool SpellEffectEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex,
                      bool bIncreases, bool bAppliedOnce, void* pValue, const type_info& kType, int iResistAttribute,
                      void* pResistCheck);

// Equips the bound item (and its pair, for gloves) for as long as the effect
// lasts. 0x00466270.
void TriggerSpellBoundArmorEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance,
                                 int iEffectIndex, const char* pcItemID, const char* pcPairedItemID);

// Marks what the detect effect of this strength finds. 0x004652c0: working
// name.
void TriggerDetectEvent(MagicSourceInstance* pSource, MagicEffectInstance* pInstance, int iMagnitude, int iObjectType,
                        int iEffectIndex);
// Command Creature and Command Humanoid. 0x004651c0: working name.
// iActorType is the kind the effect works on: 0 creatures, 1 NPCs.
void TriggerCommandEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex,
                         int iActorType);

// Set while Recall is being applied, so that it cannot start again from inside.
extern bool g_bRecallRunning;             // 0x007c8320: working name

// Adds fDelta to a statistic, to its base too for an ability. 0x00519850:
// working name.
void ModStatisticByEffect(Statistic* pStat, float fDelta, bool bModBase, bool bUnknown, bool bClamp);
// Moves the caster's target to the nearest reference of the marker.
// 0x00463740: working name.
// Shows a spell's visual effect at a position (MWSE name).
void PlaySpellVFX(MagicSourceInstance* pSource, float fScale, Vector3 kPosition, Reference* pReference, int iUnknown,
                  Static* pVFX, int iEffectIndex, int iUnknown2);   // 0x00515d60
extern Static* g_pVFXHands;         // 0x007cf100: "VFX_Hands"
extern Static* g_pVFXSoulTrap;   // 0x007cf104: "VFX_Soul_Trap"
extern Static* g_pVFXSummonStart;   // 0x007cf108: "VFX_Summon_Start"
extern Static* g_pVFXSummonEnd;     // 0x007cf10c: "VFX_Summon_End"
extern Static* g_pVFXReflect;       // 0x007cf110: "VFX_Reflect"
extern Static* g_pVFXAbsorb;        // 0x007cf114: "VFX_Absorb"
// Looks up the magic visual effects above. Working name.
void LoadMagicVFX();                // 0x00512b10

void TeleportToNearestMarker(MagicSourceInstance* pSource, Static* pMarker, int iEffectIndex);
// The resistance check of Water Walking. 0x00466a10: working name.
void CheckWaterWalking();

extern bool g_bDivineInterventionRunning;    // 0x007c8321: working name
extern bool g_bAlmsiviInterventionRunning;   // 0x007c8322: working name

// The cure effects gather their magnitude here. Working names.
extern int g_iCureCommonDiseaseValue;     // 0x007c8304
extern int g_iCureBlightDiseaseValue;     // 0x007c8308
extern int g_iDispelValue;                // 0x007c830c
extern int g_iRemoveCurseValue;           // 0x007c8310
extern int g_iCureCorprusValue;           // 0x007c8314
extern int g_iCureParalyzationValue;      // 0x007c8318
extern int g_iCurePoisonValue;            // 0x007c831c

#endif // GAME_SPELL_EFFECTS_H
