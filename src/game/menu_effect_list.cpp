// Filling the enchanting and spellmaking menus with the magic effects the
// player knows. Function names are working names.
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/ui.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

bool __cdecl UI_EnchantEffectClick(Element* pElement, int iA, int iB, int iC, Element* pSource);      // 0x005c2e50: working name
bool __cdecl UI_EnchantEffectHelp(Element* pElement, int iA, int iB, int iC, Element* pSource);       // 0x005c6650: working name
bool __cdecl UI_SpellmakingEffectClick(Element* pElement, int iA, int iB, int iC, Element* pSource);  // 0x00621990: working name
bool __cdecl UI_SpellmakingEffectHelp(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00622e70: working name

static inline const char* GetEffectName(int iEffect) {
    return (const char*)g_pWorldController->GetGameSettingValue(g_aiMagicEffectNameSettings[iEffect]);
}

#define FILL_EFFECT_LIST(Name, menu, scroll, entry, flag, Spells, Click, Help, Sort) \
void Name() { \
    Element* pMenu = UI_FindMenu(menu); \
    if (pMenu) { \
        PropertyKey kScroll = *(PropertyKey*)&scroll; \
        Element* pScroll = (Element*)pMenu->GetProperty(kScroll, 8, 0, 0).m_pPointer; \
        Element* pPane = WidgetScrollPane_GetContentPane(pScroll); \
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
                    MobilePlayer* pMobile = g_pWorldController->GetMobilePlayer(); \
                    pList = ((NPCInstance*)pMobile->m_pNPCInstance)->GetRace()->GetAbilitiesList(); \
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
                        Element* pRow = pPane->CreateWidget((UI_ID)UI_PROPERTY_NULL, UI_CreatePartTextSelect, false); \
                        pRow->SetText(GetEffectName(pEffect->m_iID)); \
                        pRow->SetProperty((Property)(unsigned short)entry, (int)pEffect, 8); \
                        pRow->SetProperty(UI_PROPERTY_HELP, (int)&Help, 0x20); \
                        pRow->SetProperty(UI_PROPERTY_CLICK, (int)&Click, 0x20); \
                    } \
                } \
            } \
            Sort(); \
        } \
    } \
}

FILL_EFFECT_LIST(UI_FillEnchantingEffects, g_idMenuEnchantment, g_idMenuEnchantment_EffectsScroll,
                 g_idMenuEnchantment_Effect, 0x400,
                 ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC->GetSpells(), UI_EnchantEffectClick, UI_EnchantEffectHelp,
                 UI_SortEnchantingMenu)   // 0x005c3500
FILL_EFFECT_LIST(UI_FillSpellmakingEffects, g_idMenuSpellmaking, g_idMenuSpellmaking_EffectsScroll,
                 g_idMenuSpellmaking_Effect, 0x200,
                 g_pWorldController->GetMobilePlayer()->GetCombatSpellList(), UI_SpellmakingEffectClick, UI_SpellmakingEffectHelp,
                 UI_SortSpellmakingMenu)   // 0x00621ce0
