// Filling the enchanting and spellmaking menus with the magic effects the
// player knows. Function names are working names.
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuEnchantment_EffectsScroll;     // 0x007d35ac
extern UI_ID g_idMenuEnchantment_Effect;            // 0x007d36ba
extern UI_ID g_idMenuEnchantment;                   // 0x007d36bc
extern UI_ID g_idMenuSpellmaking;                   // 0x007d698c
extern UI_ID g_idMenuSpellmaking_Effect;            // 0x007d698e
extern UI_ID g_idMenuSpellmaking_EffectsScroll;     // 0x007d6990
extern int g_aiMagicEffectNameSettings[];           // 0x0079454c

class UI_SpellHolder {
public:
    IteratedList* GetSpells();                      // 0x004d5ed0: working name
};

class UI_RaceSpells {
public:
    IteratedList* GetAbilities();                   // 0x004a7760: working name
};

Element* __cdecl WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0
void UI_SortEnchantingMenu();                       // 0x005c36d0
void UI_SortSpellmakingMenu();                      // 0x00621eb0
bool __cdecl UI_EnchantEffectClick(Element* pElement, int iA, int iB, int iC, Element* pSource);      // 0x005c2e50: working name
bool __cdecl UI_EnchantEffectHelp(Element* pElement, int iA, int iB, int iC, Element* pSource);       // 0x005c6650: working name
bool __cdecl UI_SpellmakingEffectClick(Element* pElement, int iA, int iB, int iC, Element* pSource);  // 0x00621990: working name
bool __cdecl UI_SpellmakingEffectHelp(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00622e70: working name
bool __cdecl UI_ScrollEntryMouseOver(Element* pElement, int iA, int iB, int iC, Element* pSource);    // 0x0064c180: working name

// NOT MATCHING YET (0x005c3500, 0x00621ce0): one or two bytes off; only the
// registers for the loaded pointers differ. Helpers for the pane and the spell
// search did not change it.
#define FILL_EFFECT_LIST(Name, menu, scroll, entry, flag, Spells, Click, Help, Sort) \
void Name() { \
    Element* pMenu = UI_FindMenu(menu); \
    if (pMenu) { \
        PropertyKey kScroll = *(PropertyKey*)&scroll; \
        Element* pPane = WidgetScrollPane_GetContentPane((Element*)pMenu->GetProperty(kScroll, 8, 0, 0).m_pPointer); \
        if (pPane) { \
            for (int i = 0; i < 0x8F; i++) { \
                MagicEffect* pEffect = g_pDataHandler->m_pNonDynamicData->GetMagicEffect(i); \
                if (pEffect->m_uiFlags & flag) { \
                    IteratedList* pList = Spells; \
                    bool bKnown = false; \
                    for (IteratedList::Node* p = pList->GetFirst(); p && !bKnown; p = pList->GetNext()) { \
                        Spell* pSpell = (Spell*)p->m_pData; \
                        if (!pSpell->m_cCastType) { \
                            for (int j = 0; j < 8; j++) { \
                                if (pSpell->m_akEffects[j].m_sEffectID == pEffect->m_iID) { \
                                    bKnown = true; \
                                    break; \
                                } \
                            } \
                        } \
                    } \
                    pList = ((UI_RaceSpells*)((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance) \
                                 ->GetRace())->GetAbilities(); \
                    if (!bKnown) { \
                        for (IteratedList::Node* p = pList->GetFirst(); p && !bKnown; p = pList->GetNext()) { \
                            Spell* pSpell = (Spell*)p->m_pData; \
                            if (!pSpell->m_cCastType) { \
                                for (int j = 0; j < 8; j++) { \
                                    if (pSpell->m_akEffects[j].m_sEffectID == pEffect->m_iID) { \
                                        bKnown = true; \
                                        break; \
                                    } \
                                } \
                            } \
                        } \
                    } \
                    if (bKnown) { \
                        Element* pRow = pPane->CreateWidget((UI_ID)0xFFFF80B4, (int)&UI_ScrollEntryMouseOver, 0); \
                        pRow->SetText((const char*)g_pWorldController->GetGameSettingValue( \
                            g_aiMagicEffectNameSettings[pEffect->m_iID])); \
                        pRow->SetProperty((Property)(unsigned short)entry, (int)pEffect, 8); \
                        pRow->SetProperty((Property)0xFFFF8063, (int)&Help, 0x20); \
                        pRow->SetProperty((Property)0xFFFF8035, (int)&Click, 0x20); \
                    } \
                } \
            } \
            Sort(); \
        } \
    } \
}

FILL_EFFECT_LIST(UI_FillEnchantingEffects, g_idMenuEnchantment, g_idMenuEnchantment_EffectsScroll,
                 g_idMenuEnchantment_Effect, 0x400,
                 ((UI_SpellHolder*)((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC)->GetSpells(), UI_EnchantEffectClick, UI_EnchantEffectHelp,
                 UI_SortEnchantingMenu)   // 0x005c3500
FILL_EFFECT_LIST(UI_FillSpellmakingEffects, g_idMenuSpellmaking, g_idMenuSpellmaking_EffectsScroll,
                 g_idMenuSpellmaking_Effect, 0x200,
                 g_pWorldController->GetMobilePlayer()->GetCombatSpellList(), UI_SpellmakingEffectClick, UI_SpellmakingEffectHelp,
                 UI_SortSpellmakingMenu)   // 0x00621ce0
