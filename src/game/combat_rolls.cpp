// Combat: whether a blow hits, and whether a shield stops it.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <game/attack_state.h>
#include <game/body_part_manager.h>
#include <game/combat_session.h>
#include <game/debug.h>
#include <game/game_setting_ids.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

void UI_PrintConsoleLine(const char* pcText, bool bDefaultColour);   // 0x005b2c20
struct HealthStatistic;
void UI_ShowNPCHealth(HealthStatistic* pHealth);                     // 0x005f73d0
void CheckDiseaseTransfer(MobileActor* pCarrier, MobileActor* pVictim);   // 0x0056be30

extern MagicSourceCombo g_kStrikeSource;   // 0x007d0a88: the enchantment that goes off on a hit. Working name.

// Magic effects that hurt whoever strikes their bearer.
enum ElementalShield {
    EFFECT_FIRE_SHIELD = 4,
    EFFECT_LIGHTNING_SHIELD = 5,
    EFFECT_FROST_SHIELD = 6
};

#define Min(a, b) ((a) < (b) ? (a) : (b))

struct Direction {
    Direction() {}
    Direction(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    void Unitize() {
        float fSum = x * x + y * y + z * z;
        float fLength = (float)sqrt(fSum);
        if (fLength > 0.000001f) {
            float fInverse = 1.0f / fLength;
            x *= fInverse;
            y *= fInverse;
            z *= fInverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};

static inline int GetEffect(MobileActor* pActor, int iAttribute) { return pActor->m_aiEffectAttributes[iAttribute]; }
static inline const char* GetID(MobileActor* pActor) { return pActor->m_pReference->m_pBaseObject->GetObjectID(); }
static inline Reference* GetFirstPersonReference(MobilePlayer* pPlayer) { return pPlayer->m_pFirstPersonReference; }

// Skill, Agility and Luck against the target's Agility, Luck, Sanctuary and
// how hard it is to see. bThrown is for a projectile, which uses Marksman. A
// melee weapon with an enchantment cast on strike goes off; its serial goes to
// *puiMagicSerial. A target with an elemental shield hurts the attacker.
bool CombatHitRoll(MobileActor* pAttacker, int bThrown, unsigned int* puiMagicSerial) {   // 0x00555290
    bool bHit = false;
    if (!pAttacker->m_kActionData.m_pHitTarget) return false;
    if (puiMagicSerial) *puiMagicSerial = 0;
    MobileActor* pTarget = pAttacker->m_kActionData.m_pHitTarget;
    float fDefence = 0.0f;
    float fAttack = bThrown ? pAttacker->GetSkillValue(SKILL_MARKSMAN) : pAttacker->GetReadiedWeaponCurrentSkill();
    fAttack = pAttacker->m_akAttributes[ATTRIBUTE_AGILITY].GetCurrent() * 0.2f + fAttack;
    fAttack = pAttacker->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f + fAttack;
    fAttack *= pAttacker->GetFatigueTerm();
    fAttack = fAttack + pAttacker->m_aiEffectAttributes[EFFECT_ATTRIBUTE_ATTACK_BONUS] - pAttacker->m_aiEffectAttributes[EFFECT_ATTRIBUTE_BLIND];
    if (pAttacker->m_kActionData.m_pHitTarget->m_kFatigue.GetCurrent() >= 0.0f) {
        if (pTarget->IsNotKnockedDownOrOut() && pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] <= 0 && !pTarget->GetFlagCrittable()) {
            fDefence = pTarget->m_akAttributes[ATTRIBUTE_AGILITY].GetCurrent() * 0.2f;
            fDefence = pTarget->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f + fDefence;
            fDefence *= pTarget->GetFatigueTerm();
            fDefence += Min(pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_SANCTUARY], 100);
        }
        fDefence += Min(g_pWorldController->GetFloatGameSetting(GMST_fCombatInvisoMult) * GetEffect(pTarget, EFFECT_ATTRIBUTE_CHAMELEON), 100.0f);
        fDefence += Min(g_pWorldController->GetFloatGameSetting(GMST_fCombatInvisoMult) * GetEffect(pTarget, EFFECT_ATTRIBUTE_INVISIBILITY), 100.0f);
    }
    int iChance = FloatToInt(fAttack - fDefence);
    if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_COMBAT_STATS) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "Attack Chance %d%%, for %s to hit %s", iChance,
            pAttacker->m_pReference->m_pBaseObject->GetObjectID(), pAttacker->m_kActionData.m_pHitTarget->m_pReference->m_pBaseObject->GetObjectID());
        UI_PrintConsoleLine(pcBuffer, false);
    }
    if ((float)iChance > 0.0f && TES3_Rand(false) % 100 < iChance) {
        bHit = true;
        Enchantment* pEnchantment = 0;
        if (pAttacker->m_pReadiedWeapon) pEnchantment = pAttacker->m_pReadiedWeapon->m_pObject->GetEnchantment();
        if (pAttacker->m_pReadiedWeapon && pEnchantment && pEnchantment->m_ucCastType == ENCHANTMENT_CAST_ON_STRIKE) {
            unsigned int uiSerial = 0;
            if (((Weapon*)pAttacker->m_pReadiedWeapon->m_pObject)->m_cWeaponType < 9) {
                g_kStrikeSource.Set(pEnchantment, MAGIC_SOURCE_ENCHANTMENT);
                EquipmentStack* pWeapon = pAttacker->m_pReadiedWeapon;
                Reference* pCaster = pAttacker->m_pReference;
                uiSerial = g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(pCaster, pWeapon, &g_kStrikeSource);
                // The weapon's node is looked up but not used.
                switch ((unsigned char)pAttacker->m_cActorType) {
                case 0:
                    break;
                case 2:
                    if (!g_pWorldController->GetMobilePlayer()->Is3rdPerson()) {
                        ((BodyPartManager*)GetFirstPersonReference(g_pWorldController->GetMobilePlayer())->GetAttachedBodyPartManager())
                            ->GetActiveBodyPartNode(BODY_LAYER_ARMOR, BODY_PART_WEAPON);
                        break;
                    }
                default:
                    ((BodyPartManager*)pAttacker->m_pReference->GetAttachedBodyPartManager())->GetActiveBodyPartNode(BODY_LAYER_ARMOR, BODY_PART_WEAPON);
                    break;
                }
                g_pWorldController->RechargerAddItem((Object*)pAttacker->m_pReadiedWeapon->m_pObject, pEnchantment, pAttacker->m_pReadiedWeapon->m_pItemData);
            }
            if (puiMagicSerial) *puiMagicSerial = uiSerial;
        }
        ActiveMagicEffectList& kEffects = pTarget->m_kActiveMagicEffects;
        for (ActiveMagicEffectNode* pNode = kEffects.m_pHead->m_pNext; pNode != kEffects.m_pHead; pNode = pNode->m_pNext) {
            int iResistance;
            switch (pNode->m_kData.m_sMagicEffectID) {
            case EFFECT_FIRE_SHIELD:
                iResistance = EFFECT_ATTRIBUTE_RESIST_FIRE;
                break;
            case EFFECT_LIGHTNING_SHIELD:
                iResistance = EFFECT_ATTRIBUTE_RESIST_SHOCK;
                break;
            case EFFECT_FROST_SHIELD:
                iResistance = EFFECT_ATTRIBUTE_RESIST_FROST;
                break;
            default:
                continue;
            }
            float fResisted = pAttacker->m_akAttributes[ATTRIBUTE_WILLPOWER].GetCurrent() * 0.2f;
            fResisted = pAttacker->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f + fResisted;
            fResisted = (pAttacker->GetSkillValue(SKILL_DESTRUCTION) + fResisted) * 1.25f;
            fResisted *= pAttacker->m_kFatigue.GetNormalized();
            float fRoll = rand() * (100.0f / RAND_MAX);
            fResisted = fResisted > fRoll ? fResisted - fRoll : 0.0f;
            fResisted += pAttacker->m_aiEffectAttributes[iResistance];
            if (fResisted >= 100.0f) fResisted = 100.0f;
            float fDamage = pNode->m_kData.m_usUnresistedMagnitude * (g_pWorldController->GetFloatGameSetting(GMST_fElementalShieldMult) * (1.0f - fResisted * 0.01f));
            DebugTrace("%s hit by %s's elemental shield for %f damage (resisted %f%%).",
                GetID(pAttacker), GetID(pTarget), fDamage, fResisted);
            pAttacker->ApplyHealthDamage(fDamage, pAttacker->m_cActorType == 2, true, false);
        }
        if (pAttacker != (MobileActor*)g_pWorldController->GetMobilePlayer()) CheckDiseaseTransfer(pAttacker, pTarget);
    } else if (pAttacker->m_cActorType == 2) {
        UI_ShowNPCHealth((HealthStatistic*)&pTarget->m_kHealth);
    }
    return bHit;
}

// Block, Agility and Luck against the attacker's. The blow must come from the
// front, within an angle to either side, and the target must be free to move
// its shield. Without scene nodes to compare, it is blocked.
bool CombatBlockRoll(MobileActor* pAttacker) {   // 0x005557f0
    MobileActor* pTarget = pAttacker->m_kActionData.m_pHitTarget;
    if (!pTarget || !pTarget->IsNotKnockedDownOrOut()) return false;
    if (pTarget->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0) return false;
    if (!pTarget->m_pReadiedShield) return false;
    switch (pTarget->m_kActionData.m_ucAnimStateAttack) {
    case ATTACK_STATE_IDLE:
    case ATTACK_STATE_SWING_UP:
    case ATTACK_STATE_WAIT:
        break;
    default:
        return false;
    }
    NiNode* pAttackerNode = pAttacker->m_pReference->m_spSceneNode;
    NiNode* pTargetNode = pTarget->m_pReference->m_spSceneNode;
    if (!pAttackerNode || !pTargetNode) return true;
    const NiPoint3& kAttackerPosition = NODE_TRANSFORM(pAttackerNode)->m_kLocalPosition;
    const NiPoint3& kTargetPosition = NODE_TRANSFORM(pTargetNode)->m_kLocalPosition;
    Direction kToAttacker(kAttackerPosition.x - kTargetPosition.x, kAttackerPosition.y - kTargetPosition.y, 0.0f);
    // Forwards is the rotation's second column.
    const float* pfRotation = &NODE_TRANSFORM(pTargetNode)->GetLocalRotation().m_pEntry[0][0];
    Direction kFacing;
    kFacing.x = pfRotation[1];
    kFacing.y = pfRotation[4];
    kFacing.z = pfRotation[7];
    kFacing.Unitize();
    kToAttacker.Unitize();
    float fAngle = kToAttacker.x * kFacing.y - kToAttacker.y * kFacing.x;
    float fLeftAngle = g_pWorldController->GetFloatGameSetting(GMST_fCombatBlockLeftAngle);
    float fRightAngle = g_pWorldController->GetFloatGameSetting(GMST_fCombatBlockRightAngle);
    float fDot = kFacing.x;
    fDot *= kToAttacker.x;
    fDot += kFacing.y * kToAttacker.y;
    if (!(fDot > 0.0f)) return false;
    if (fAngle < fLeftAngle) return false;
    if (fAngle > fRightAngle) return false;
    float fBlock = pTarget->GetSkillValue(SKILL_BLOCK);
    fBlock = pTarget->m_akAttributes[ATTRIBUTE_AGILITY].GetCurrent() * 0.2f + fBlock;
    fBlock = pTarget->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f + fBlock;
    fBlock *= pAttacker->m_kActionData.m_fAttackSwing * g_pWorldController->GetFloatGameSetting(GMST_fSwingBlockMult)
        + g_pWorldController->GetFloatGameSetting(GMST_fSwingBlockBase);
    if (!pTarget->GetMovementBit(0)) fBlock *= 1.25f;
    fBlock *= pTarget->GetFatigueTerm();
    float fAttack = pAttacker->GetReadiedWeaponCurrentSkill();
    fAttack = pAttacker->m_akAttributes[ATTRIBUTE_AGILITY].GetCurrent() * 0.2f + fAttack;
    fAttack = pAttacker->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f + fAttack;
    fAttack *= pAttacker->GetFatigueTerm();
    fBlock -= fAttack;
    int iChance = FloatToInt(fBlock);
    int iMinChance = g_pWorldController->GetGameSettingValue(GMST_iBlockMinChance);
    int iMaxChance = g_pWorldController->GetGameSettingValue(GMST_iBlockMaxChance);
    if (iChance < iMinChance) {
        iChance = iMinChance;
    } else if (iChance > iMaxChance) {
        iChance = iMaxChance;
    }
    if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_COMBAT_STATS) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "Block Chance %d %s hit %s", iChance,
            pAttacker->m_pReference->m_pBaseObject->GetObjectID(), pTarget->m_pReference->m_pBaseObject->GetObjectID());
        UI_PrintConsoleLine(pcBuffer, false);
    }
    if ((float)iChance > 0.0f && TES3_Rand(false) % 100 < iChance) return true;
    return false;
}
