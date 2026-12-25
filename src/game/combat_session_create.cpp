// CombatSession: the start of a fight.
#include <game/actor.h>
#include <game/combat_session.h>
#include <game/data_handler.h>
#include <game/game_setting_ids.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/weapon.h>
#include <game/world_controller.h>

static inline NPC* GetBaseNPC(MobileActor* pActor) { return ((NPCInstance*)((MobileNPC*)pActor)->m_pNPCInstance)->m_pNPC; }

// Collects the spells the actor can use. An actor that a loaded game puts back
// into a fight goes on with the weapon it is holding, or its fists.
CombatSession::CombatSession(MobileActor* pActor) {   // 0x00537120
    m_pActor = pActor;
    m_pRecord = new CombatSessionRecord;
    m_pSelectedWeapon = 0;
    m_pSelectedShield = 0;
    m_pBestPotion = 0;
    m_pBestSpell = 0;
    m_iUnknown14 = 0;
    m_iSelectedAction = COMBAT_ACTION_UNDECIDED;
    m_fBestSpellWeight = 0.0f;
    m_fBestPotionWeight = 0.0f;
    m_bUnknown04 = false;
    m_fAttackTimer = 0.0f;
    m_fAttackDelay = 0.0f;
    m_fCombatDistance = g_pWorldController->GetFloatGameSetting(GMST_fCombatDistance);
    m_cHasEnchantedItems = -1;
    m_cHasSpells = -1;
    m_cHasPotions = -1;
    ClearSpells();
    AddSpells(m_kSpells, m_pActor->GetCombatSpellList());
    if (m_pActor->m_cActorType == 1) {
        AddSpells(m_kSpells, GetBaseNPC(m_pActor)->GetRace()->GetAbilitiesList());
    }
    m_iAmmoDamage = 0;
    if (m_pActor->m_cActorType != 2 && g_pDataHandler->GetNonDynamicData()->m_bIsSavingOrLoading && m_pActor->GetActorBit(13)) {
        if (m_pActor->m_pReadiedWeapon) {
            m_pSelectedWeapon = new EquipmentStack;
            EquipmentStack* pReadied = m_pActor->m_pReadiedWeapon;
            WeaponStats* pStats = (WeaponStats*)&((Weapon*)pReadied->m_pObject)->m_fWeight;
            m_pSelectedWeapon->m_pObject = pReadied->m_pObject;
            m_pSelectedWeapon->m_pItemData = pReadied->m_pItemData;
            if (pStats->m_cWeaponType >= 9) {
                FindAmmoFor(pStats);
                SelectAction(COMBAT_ACTION_MARKSMAN);
            } else {
                SelectAction(COMBAT_ACTION_MELEE);
            }
        } else {
            SelectAction(COMBAT_ACTION_HAND_TO_HAND);
        }
        SetHasEnchantedItems(0);
        SetHasSpells(0);
        SetHasPotions(0);
    }
}
