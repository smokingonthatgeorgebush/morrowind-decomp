// The abilities, powers and spells of a new character, in the stat review menu.
#include <game/birthsign.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/menu_dialog.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/ui.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStatReview_scroll_pane;     // 0x007d70e6
extern UI_ID g_idMenuStatReview_Spell;           // 0x007d6f40
extern UI_ID g_idMagicMenu_ability_names;        // 0x007d7004
extern UI_ID g_idMagicMenu_ability_costs;        // 0x007d7010
extern UI_ID g_idMagicMenu_power_names;          // 0x007d6ffc
extern UI_ID g_idMagicMenu_power_costs;          // 0x007d7034
extern UI_ID g_idMagicMenu_spell_names;          // 0x007d6fb4
extern UI_ID g_idMagicMenu_spell_costs;          // 0x007d6fa8
extern UI_ID g_idMagicMenu_spell_percents;       // 0x007d7090
extern UI_ID g_idPartScrollPane_pane;            // 0x007d821c

bool UI_StatReviewSpellHelp(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x0062ec50: working name
void UpdateStatsScrollPane(Element*, int, int, int, Element*);   // 0x00649870

enum {
    GMST_sTypeSpell = 0x598,
    GMST_sTypeAbility = 0x599,
    GMST_sTypePower = 0x59D
};

#define PLAYER (g_pWorldController->GetMobilePlayer())
#define PLAYER_SPELLS (GetSpells(((NPCInstance*)PLAYER->m_pNPCInstance)->m_pNPC))

static inline void SetFloatProperty(Element* pElement, Property eProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty(eProperty, kValue, 2);
}

static inline void AddHeading(Element* pList, int iSetting) {
    Element* pHeading = pList->CreateLabel(UI_PROPERTY_NULL,
        (const char*)g_pWorldController->GetGameSettingValue(iSetting), false, false);
    pHeading->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
}

static inline void AddDivider(Element* pList) {
    Element* pDivider = pList->CreateImage(UI_PROPERTY_NULL, "Textures\\menu_divider.tga", false);
    pDivider->m_bFlagExtendImageToBounds = true;
    pDivider->m_fWidthProportional = 1.0f;
    UI_SetStandardProperty(pDivider, UI_PROPERTY_BORDER, 8, 1);
}

static inline void SetFlow(Element* pElement, int iDirection) {
    UI_SetStandardProperty(pElement, UI_PROPERTY_FLOW, iDirection, 0x10);
}

static inline IteratedList* GetSpells(NPC* pNPC) { return pNPC->GetSpells(); }
static inline IteratedList* GetSpells(Birthsign* pBirthsign) { return &pBirthsign->m_kSpells.m_kList; }

// A column of names takes the room that the others leave.
#define ADD_NAMES(pBlock, id) \
    { \
        Element* pNames = pBlock->CreateBlock((unsigned short)id, false); \
        pNames->m_fWidthProportional = 1.0f; \
        pNames->SetAutoWidth(true); \
        pNames->SetAutoHeight(true); \
        UI_SetStandardProperty(pNames, UI_PROPERTY_BORDER_RIGHT, 5, 1); \
        SetFlow(pNames, UI_PROPERTY_TOP_TO_BOTTOM); \
    }

#define ADD_VALUES(pBlock, id) \
    { \
        Element* pValues = pBlock->CreateBlock((unsigned short)id, false); \
        pValues->SetAutoWidth(true); \
        pValues->SetAutoHeight(true); \
        UI_SetStandardProperty(pValues, UI_PROPERTY_BORDER_RIGHT, 5, 1); \
        SetFloatProperty(pValues, UI_PROPERTY_ALIGN_X, 1.0f); \
        SetFlow(pValues, UI_PROPERTY_TOP_TO_BOTTOM); \
    }

#define LIST_IF(eCastType) \
    { \
        Spell* pSpell = (Spell*)pNode->m_pData; \
        if (pSpell->m_cCastType == eCastType) { \
            Element* pLabel = pNames->CreateLabel(UI_PROPERTY_NULL, pSpell->GetName(), false, false); \
            pLabel->SetProperty((Property)(unsigned short)g_idMenuStatReview_Spell, (int)pSpell, 8); \
            pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_StatReviewSpellHelp, 0x20); \
            pLabel->m_iBorderLeft = 10; \
        } \
    }

// The player's own, the race's and the birthsign's.
#define LIST_SPELLS(eCastType) \
    for (pNode = PLAYER_SPELLS->GetFirst(); pNode != PLAYER_SPELLS->GetEnd(); pNode = PLAYER_SPELLS->GetNext()) { \
        LIST_IF(eCastType) \
    } \
    pRaceSpells = PLAYER->GetNPCInstance()->GetRace()->GetAbilitiesList(); \
    for (pNode = pRaceSpells->GetFirst(); pNode != pRaceSpells->GetEnd(); pNode = pRaceSpells->GetNext()) { \
        LIST_IF(eCastType) \
    } \
    if (pBirthsign) { \
        for (pNode = GetSpells(pBirthsign)->GetFirst(); pNode != GetSpells(pBirthsign)->GetEnd(); \
             pNode = GetSpells(pBirthsign)->GetNext()) { \
            LIST_IF(eCastType) \
        } \
    }

void UI_ListStatReviewSpells() {   // 0x0062cf50
    Element* pMenu = UI_FindMenu((unsigned short)g_idMenuStatReview);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pScroll = pMenu->Get58((unsigned short)g_idMenuStatReview_scroll_pane);
        Element* pList = pScroll->Get58((unsigned short)g_idPartScrollPane_pane);

        AddDivider(pList);
        AddHeading(pList, GMST_sTypeAbility);
        Element* pBlock = pList->CreateBlock(UI_PROPERTY_NULL, false);
        SetFlow(pBlock, UI_PROPERTY_LEFT_TO_RIGHT);
        pBlock->m_fWidthProportional = 1.0f;
        pBlock->SetAutoHeight(true);
        ADD_NAMES(pBlock, g_idMagicMenu_ability_names)
        ADD_VALUES(pBlock, g_idMagicMenu_ability_costs)

        AddDivider(pList);
        AddHeading(pList, GMST_sTypePower);
        pBlock = pList->CreateBlock(UI_PROPERTY_NULL, false);
        SetFlow(pBlock, UI_PROPERTY_LEFT_TO_RIGHT);
        pBlock->m_fWidthProportional = 1.0f;
        pBlock->SetAutoHeight(true);
        ADD_NAMES(pBlock, g_idMagicMenu_power_names)
        ADD_VALUES(pBlock, g_idMagicMenu_power_costs)

        AddDivider(pList);
        AddHeading(pList, GMST_sTypeSpell);
        pBlock = pList->CreateBlock(UI_PROPERTY_NULL, false);
        SetFlow(pBlock, UI_PROPERTY_LEFT_TO_RIGHT);
        pBlock->m_fWidthProportional = 1.0f;
        pBlock->SetAutoHeight(true);
        ADD_NAMES(pBlock, g_idMagicMenu_spell_names)
        ADD_VALUES(pBlock, g_idMagicMenu_spell_costs)
        ADD_VALUES(pBlock, g_idMagicMenu_spell_percents)

        IteratedList::Node* pNode;
        IteratedList* pRaceSpells;
        Birthsign* pBirthsign = (Birthsign*)PLAYER->m_pBirthsign;
        Element* pNames = pMenu->Get58((unsigned short)g_idMagicMenu_ability_names);
        Element* pValues = pMenu->Get58((unsigned short)g_idMagicMenu_ability_costs);
        LIST_SPELLS(SPELL_CAST_ABILITY)

        pNames = pMenu->Get58((unsigned short)g_idMagicMenu_power_names);
        pValues = pMenu->Get58((unsigned short)g_idMagicMenu_power_costs);
        LIST_SPELLS(SPELL_CAST_POWER)

        pNames = pMenu->Get58((unsigned short)g_idMagicMenu_spell_names);
        pValues = pMenu->Get58((unsigned short)g_idMagicMenu_spell_costs);
        LIST_SPELLS(SPELL_CAST_SPELL)

        pMenu->PerformLayout(true);
        Element* pScrollPane = pMenu->Get58((unsigned short)g_idMenuStatReview_scroll_pane);
        UpdateStatsScrollPane(pScrollPane, UI_PROPERTY_NULL, 0, 0, pScrollPane);
    }
}
