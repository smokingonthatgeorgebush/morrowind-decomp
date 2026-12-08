// The per-effect handlers of a magic effect in progress. They are called
// through the table at 0x007884b0, indexed by effect id, which is what the
// handler names follow.
#ifndef GAME_SPELL_EFFECTS_H
#define GAME_SPELL_EFFECTS_H

#include <typeinfo.h>
#include <game/magic_instance.h>
#include <game/reference.h>

class Statistic;
class Static;

// One effect applied to one target. Only the fields used here are declared.
struct MagicEffectInstance {
    Reference* m_pTarget;     // +0x00
    char m_pad04[0x10];
    int m_iState;             // +0x14
};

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
void TriggerCommandEvent(MagicSourceInstance* pSource, float fDeltaTime, MagicEffectInstance* pInstance, int iEffectIndex,
                         bool bHumanoid);

// Set while Recall is being applied, so that it cannot start again from inside.
extern bool g_bRecallRunning;             // 0x007c8320: working name

// Adds fDelta to a statistic, to its base too for an ability. 0x00519850:
// working name.
void ModStatisticByEffect(Statistic* pStat, float fDelta, bool bModBase, bool bUnknown, bool bClamp);
// Moves the caster's target to the nearest reference of the marker.
// 0x00463740: working name.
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
