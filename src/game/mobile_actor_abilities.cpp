// TES3::MobileActor: the magic that is always on.
#include <game/birthsign.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile_actor_base.h>
#include <game/race.h>
#include <game/spell_list.h>
#include <game/world_controller.h>

static inline IteratedList* GetList(SpellList* pSpells) { return pSpells ? &pSpells->m_kList : 0; }
static inline IteratedList* GetList(Birthsign* pBirthsign) { return &pBirthsign->m_kSpells.m_kList; }

#define PLAYER_BIRTHSIGN ((Birthsign*)g_pWorldController->GetMobilePlayer()->m_pBirthsign)

// Abilities, curses and diseases start at once; spells and powers are cast.
#define ACTIVATE_IF_CONSTANT(pSpell) \
    if (pSpell->m_cCastType != SPELL_CAST_SPELL && pSpell->m_cCastType != SPELL_CAST_POWER) { \
        MagicSourceCombo kSource; \
        kSource.SetSpell(pSpell); \
        g_pWorldController->m_pMagicInstanceController->ActivateSpell(m_pReference, 0, &kSource); \
    }

// The actor's own, its race's and the player's birthsign's.
void MobileActor::ActivateAbilities() {   // 0x0052c9b0
    IteratedList::Node* pNode;
    for (pNode = GetList(GetSpellList())->GetFirst(); pNode != GetList(GetSpellList())->GetEnd();
         pNode = GetList(GetSpellList())->GetNext()) {
        Spell* pSpell = (Spell*)pNode->m_pData;
        ACTIVATE_IF_CONSTANT(pSpell)
    }
    if (m_cActorType == 1 || m_cActorType == 2) {
        IteratedList* pAbilities = GetActorBaseInline()->GetRace()->GetAbilitiesList();
        for (pNode = pAbilities->GetFirst(); pNode != pAbilities->GetEnd(); pNode = pAbilities->GetNext()) {
            Spell* pSpell = (Spell*)pNode->m_pData;
            ACTIVATE_IF_CONSTANT(pSpell)
        }
    }
    if (m_cActorType == 2 && PLAYER_BIRTHSIGN) {
        for (pNode = GetList(PLAYER_BIRTHSIGN)->GetFirst(); pNode != GetList(PLAYER_BIRTHSIGN)->GetEnd();
             pNode = GetList(PLAYER_BIRTHSIGN)->GetNext()) {
            Spell* pSpell = (Spell*)pNode->m_pData;
            ACTIVATE_IF_CONSTANT(pSpell)
        }
    }
}
