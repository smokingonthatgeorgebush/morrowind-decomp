// CombatSession: selecting a weapon and a shield from the inventory.
#include <game/actor.h>
#include <game/ai_position.h>
#include <game/anim_group.h>
#include <game/animation_data.h>
#include <game/armor.h>
#include <game/combat_session.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/game_setting_ids.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/skill.h>
#include <game/water_controller.h>
#include <game/weapon.h>
#include <game/world_controller.h>

extern int g_aiWeaponSkills[6];   // 0x007a8bf4: the skills that go with weapons. Working name.

static inline float Abs(float f) { return f > 0.0f ? f : -f; }

// Gives a selected stack the item in the best condition. False when all of
// them are worn out.
static inline bool TakeBestItem(ItemStack* pStack, EquipmentStack*& rpSelected) {
    float fBestCondition = 0.0f;
    if (pStack->m_pVariables) {
        unsigned int uiSize = pStack->m_pVariables->m_uiSize;
        for (unsigned int i = 0; i < uiSize; i++) {
            ItemData* pItemData = pStack->m_pVariables->m_pData[i];
            int iCondition = pItemData->m_iCondition;
            if (iCondition && (float)iCondition >= fBestCondition) {
                fBestCondition = (float)iCondition;
                rpSelected->m_pItemData = pItemData;
            }
        }
        if (Abs(fBestCondition) < 0.001f) return false;
    }
    return true;
}

static inline bool HasFlag(unsigned int uiFlags, int iBit) { return (uiFlags >> iBit) & 1; }

// NOT MATCHING YET (0x005375a0): 996 of 1,020 bytes. The original keeps the best
// condition of the item loop in memory and reloads the best stack on every
// pass; ours keeps both in registers. The frame is also 4 bytes too big. Tried: the
// loop as a function and in place, early returns, other declaration orders.
float CombatSession::SelectWeapon() {   // 0x005375a0
    IteratedList* pStacks = m_pActor->GetItemStacks();
    if (!pStacks || !pStacks->m_uiCount) return 0.0f;
    if (m_pActor->m_cActorType == 0
        && !HasFlag(((CreatureInstance*)((MobileCreature*)m_pActor)->m_pCreatureInstance)->m_pCreature->m_uiActorFlags, 2)) return 0.0f;
    m_iAmmoDamage = 0;
    ItemStack* pBest = 0;
    float fBest = 0.0f;
    float fResult = 0.0f;
    float fMeleeMult = g_pWorldController->GetFloatGameSetting(GMST_fAIMeleeWeaponMult);
    float fRangeMult = g_pWorldController->GetFloatGameSetting(GMST_fAIRangeMeleeWeaponMult);
    float fArmorMult = g_pWorldController->GetFloatGameSetting(GMST_fAIMeleeArmorMult);
    for (int i = 0; i < 6; i++) {
        float fSkill = m_pActor->GetSkillValue(g_aiWeaponSkills[i]) * 0.01f;
        IteratedList::Node* pCursor = pStacks->m_pCursor;
        for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
            ItemStack* pStack = (ItemStack*)p->m_pData;
            if (pStack->m_pObject->m_kObjectType.Get() != OBJECT_TYPE_WEAPON) continue;
            WeaponStats* pStats = (WeaponStats*)&((Weapon*)pStack->m_pObject)->m_fWeight;
            if (!pStats || pStats->m_cWeaponType >= 12) continue;
            if (g_aiWeaponTypeSkills[pStats->m_cWeaponType] != g_aiWeaponSkills[i]) continue;
            float fMult;
            if (pStats->m_cWeaponType >= 9) {
                fMult = 0.0f;
                if (FindAmmoFor(pStats)) {
                    NiPoint3 kPosition;
                    kPosition = m_pActor->m_pReference->m_kPosition;
                    if (!m_pActor->GetMovementSwimming()) {
                        if (IsUnderWaterLevel(&kPosition)) {
                            float fShoulders = (m_pActor->m_fHeight + kPosition.z) * 0.7f;
                            if (!(GetCurrentWaterLevel() > fShoulders)) fMult = fRangeMult;
                        } else {
                            fMult = fRangeMult;
                        }
                    }
                }
            } else {
                m_iAmmoDamage = 0;
                fMult = fMeleeMult;
            }
            float fChop = (float)(unsigned int)(pStats->m_ucChopMax + m_iAmmoDamage) * fSkill * fMult;
            float fSlash = (float)pStats->m_ucSlashMax * fSkill * fMult;
            float fThrust = (float)pStats->m_ucThrustMax * fSkill * fMult;
            if (pStats->m_cWeaponType == 11
                && !m_pActor->m_pReference->GetAttachedAnimationData()->HasAnimGroupLayer(ANIM_GROUP_THROW_WEAPON)) continue;
            if (fChop != 0.0f && fChop >= fBest) {
                fBest = fChop;
                pBest = pStack;
            }
            if (fSlash != 0.0f && fSlash >= fBest) {
                fBest = fSlash;
                pBest = pStack;
            }
            if (fThrust != 0.0f && fThrust >= fBest) {
                fBest = fThrust;
                pBest = pStack;
            }
        }
        pStacks->m_pCursor = pCursor;
    }
    if (pBest) {
    delete m_pSelectedWeapon;
    m_pSelectedWeapon = 0;
    m_pSelectedWeapon = new EquipmentStack;
    m_pSelectedWeapon->m_pObject = pBest->m_pObject;
    m_pSelectedWeapon->m_pItemData = 0;
    if (!TakeBestItem(pBest, m_pSelectedWeapon)) {
        delete m_pSelectedWeapon;
        m_pSelectedWeapon = 0;
        return 0.0f;
    }
    fResult = m_pActor->CalculateArmorRating(0) * fArmorMult + fBest;
    }
    return fResult;
}

// NOT MATCHING YET (0x005379e0): 584 of 617 bytes. The original keeps the best
// condition of the item loop in memory and reloads the best stack on every
// pass; ours keeps both in registers. Tried: the
// loop as a function and in place, early returns, other declaration orders.
void CombatSession::SelectShield(const EquipmentStack* pWeapon) {   // 0x005379e0
    if (m_iSelectedAction == COMBAT_ACTION_MARKSMAN || (m_iSelectedAction > COMBAT_ACTION_HAND_TO_HAND && m_iSelectedAction <= COMBAT_ACTION_CAST_ON_TARGET)) return;
    if (!pWeapon) return;
    unsigned char ucGroup = g_aucWeaponTypeAnimationGroups[((Weapon*)pWeapon->m_pObject)->m_cWeaponType];
    if (ucGroup < ANIM_GROUP_THROW_WEAPON || ucGroup > ANIM_GROUP_WEAPON_ONE_HAND) return;
    IteratedList* pStacks = m_pActor->GetItemStacks();
    if (!pStacks || !pStacks->m_uiCount) return;
    if (m_pActor->m_cActorType != 1 && !(((int)((MobileCreature*)m_pActor)->m_pCreatureInstance - 4) & 4)) return;
    ItemStack* pBest = 0;
    float fSkill = m_pActor->GetSkillValue(SKILL_UNARMORED);
    float fBest = (fSkill * g_pDataHandler->GetGameSetting(GMST_fUnarmoredBase1)->m_fValue)
        * (fSkill * g_pDataHandler->GetGameSetting(GMST_fUnarmoredBase2)->m_fValue);
    IteratedList::Node* pCursor = pStacks->m_pCursor;
    for (IteratedList::Node* p = pStacks->GetFirst(); p; p = pStacks->GetNext()) {
        ItemStack* pStack = (ItemStack*)p->m_pData;
        if (pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_ARMOR) {
            Armor* pArmor = (Armor*)pStack->m_pObject;
            float fRating;
            if (m_pActor->m_cActorType == 1) {
                fRating = pArmor->CalculateArmorRatingForNPC(((NPCInstance*)((MobileNPC*)m_pActor)->m_pNPCInstance)->m_pNPC);
            } else {
                fRating = (float)pArmor->m_uiArmorRating;
            }
            if (pArmor->m_iSlot == ARMOR_SLOT_SHIELD && fRating >= fBest) {
                fBest = fRating;
                pBest = pStack;
            }
        }
    }
    pStacks->m_pCursor = pCursor;
    if (!pBest) return;
    delete m_pSelectedShield;
    m_pSelectedShield = 0;
    m_pSelectedShield = new EquipmentStack;
    m_pSelectedShield->m_pObject = pBest->m_pObject;
    m_pSelectedShield->m_pItemData = 0;
    if (!TakeBestItem(pBest, m_pSelectedShield)) {
        delete m_pSelectedShield;
        m_pSelectedShield = 0;
    }
}
