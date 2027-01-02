// The stats menu: its bars, the level, race and class, and the attributes.
#include <stdio.h>
#include <game/class.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStat_health_layout;          // 0x007d6a4c
extern UI_ID g_idMenuStat_class;                  // 0x007d6a4e
extern UI_ID g_idMenuStat_attribute_agility;      // 0x007d6b58
extern UI_ID g_idMenuStat_level_layout;           // 0x007d6b5a
extern UI_ID g_idMenuStat_attribute_personality;  // 0x007d6b94
extern UI_ID g_idMenuStat_fatigue_fillbar;        // 0x007d6bf6
extern UI_ID g_idMenuStat_race_layout;            // 0x007d6bfc
extern UI_ID g_idMenuStat_level;                  // 0x007d6d30
extern UI_ID g_idMenuStat_magic_fillbar;          // 0x007d6d44
extern UI_ID g_idMenuStat_attribute_intellegence; // 0x007d6d46
extern UI_ID g_idMenuStat_attribute_strength;     // 0x007d6d60
extern UI_ID g_idMenuStat_health_fillbar;         // 0x007d6d74
extern UI_ID g_idMenuStat_attribute_willpower;    // 0x007d6d80
extern UI_ID g_idMenuStat_race;                   // 0x007d6d90
extern UI_ID g_idMenuStat_attribute_luck;         // 0x007d6da8
extern UI_ID g_idMenuStat_attribute_endurance;    // 0x007d6daa
extern UI_ID g_idMenuStat_attribute_speed;        // 0x007d6db4
extern UI_ID g_idMenuStat_magica_layout;          // 0x007d6ed2
extern UI_ID g_idMenuStat_class_layout;           // 0x007d6ed4
extern UI_ID g_idMenuStat_fatigue_layout;         // 0x007d6edc
extern UI_ID g_idMenuMulti_always_show_small_help; // 0x007d4ae4
extern UI_ID g_idPartFillbar_max;                 // 0x007d7ad6
extern UI_ID g_idPartFillbar_current;             // 0x007d7ad8

void UI_BuildStatMenuLayout(Element* pMenu);      // 0x00624dc0
bool UI_HudResized(Element* pElement);            // 0x005f5c90
bool UI_StatMessageClick(int iA, int iB, int iC, int iD, Element* pElement);   // 0x00627390

#define PLAYER (g_pWorldController->GetMobilePlayer())
#define PLAYER_INSTANCE ((NPCInstance*)PLAYER->GetNPCInstance())

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetFloat(Element* pElement, Property eProperty, float fValue) {
    pElement->SetProperty(eProperty, FloatValue(fValue), 2);
}

inline Statistic* MobileActor::GetHealthStatistic() { return &m_kHealth; }
inline Statistic* MobileActor::GetMagickaStatistic() { return &m_kMagicka; }
inline Statistic* MobileActor::GetFatigueStatistic() { return &m_kFatigue; }
inline Statistic* MobileActor::GetAttribute(int iAttribute) { return &m_akAttributes[iAttribute]; }

static inline void UpdateBar(UI_ID id, float fCurrent, float fMax) { UI_UpdateFillBar(id, fCurrent, fMax); }

// One attribute: in green when something raises it, in red when something lowers it.
#define SHOW_ATTRIBUTE(id, eAttribute) \
    do { \
        pLabel = pMenu->Get58((unsigned short)id); \
        sprintf(pcAttribute, "%d", (int)PLAYER->GetAttribute(eAttribute)->GetCurrent()); \
        if (PLAYER->GetAttribute(eAttribute)->GetCurrent() > PLAYER->GetAttribute(eAttribute)->GetBase()) { \
            pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR); \
        } else if (PLAYER->GetAttribute(eAttribute)->GetCurrent() < PLAYER->GetAttribute(eAttribute)->GetBase()) { \
            pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR); \
        } \
        pLabel->SetText(pcAttribute); \
    } while (0)

void UI_BuildStatMenu(Element* pMenu) {   // 0x006241c0
    if (!UI_RestoreSavedLayout(pMenu, g_idMenuStat, g_idMenuStat_health_layout, g_idMenuStat_magica_layout, g_idMenuStat_fatigue_layout,
            g_idMenuStat_health_fillbar, g_idMenuStat_magic_fillbar, g_idMenuStat_fatigue_fillbar,
            g_idMenuStat_level_layout, g_idMenuStat_race_layout, g_idMenuStat_class_layout,
            g_idMenuStat_level, g_idMenuStat_race, g_idMenuStat_class,
            g_idMenuStat_attribute_strength, g_idMenuStat_attribute_intellegence, g_idMenuStat_attribute_willpower, g_idMenuStat_attribute_agility,
            g_idMenuStat_attribute_speed, g_idMenuStat_attribute_endurance, g_idMenuStat_attribute_personality, g_idMenuStat_attribute_luck,
            UI_PROPERTY_NULL)) {
        UI_BuildStatMenuLayout(pMenu);
    }
    pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_DOUBLE_CLICK, (int)UI_HudResized, 0x20);
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_always_show_small_help, IntegerValue(UI_PROPERTY_TRUE), 0x10);

    // Not used.
    Element* pHealth = pMenu->Get58((unsigned short)g_idMenuStat_health_layout);
    Element* pMagicka = pMenu->Get58((unsigned short)g_idMenuStat_magica_layout);
    Element* pFatigue = pMenu->Get58((unsigned short)g_idMenuStat_fatigue_layout);

    Element* pBar = pMenu->Get58((unsigned short)g_idMenuStat_health_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetHealthStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetHealthStatistic()->GetCurrent());
    UpdateBar(g_idMenuStat_health_fillbar, PLAYER->GetHealthStatistic()->GetCurrent(), PLAYER->GetHealthStatistic()->GetBase());

    pBar = pMenu->Get58((unsigned short)g_idMenuStat_magic_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetMagickaStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetMagickaStatistic()->GetCurrent());
    UpdateBar(g_idMenuStat_magic_fillbar, PLAYER->GetMagickaStatistic()->GetCurrent(), PLAYER->GetMagickaStatistic()->GetBase());

    pBar = pMenu->Get58((unsigned short)g_idMenuStat_fatigue_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetFatigueStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetFatigueStatistic()->GetCurrent());
    UpdateBar(g_idMenuStat_fatigue_fillbar, PLAYER->GetFatigueStatistic()->GetCurrent(), PLAYER->GetFatigueStatistic()->GetBase());

    Element* pLabel = pMenu->Get58((unsigned short)g_idMenuStat_level);
    char* pcLevel = g_kThreadSafeStringBuffer.Get();
    char* pcAttribute = g_kThreadSafeStringBuffer.GetSecondary();
    sprintf(pcLevel, "%d", (unsigned short)PLAYER_INSTANCE->m_pNPC->m_sLevel);
    pLabel->SetText(pcLevel);
    pLabel = pMenu->Get58((unsigned short)g_idMenuStat_race);
    pLabel->SetText(PLAYER_INSTANCE->m_pNPC->GetRace()->GetObjectID());
    pLabel = pMenu->Get58((unsigned short)g_idMenuStat_class);
    pLabel->SetText(PLAYER_INSTANCE->GetClass()->GetObjectID());

    // These two compare whole numbers.
    pLabel = pMenu->Get58((unsigned short)g_idMenuStat_attribute_strength);
    sprintf(pcAttribute, "%d", (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent());
    int iStrength = (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent();
    if (iStrength > (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR);
    } else if ((int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent() < (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR);
    }
    pLabel->SetText(pcAttribute);

    pLabel = pMenu->Get58((unsigned short)g_idMenuStat_attribute_intellegence);
    sprintf(pcAttribute, "%d", (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent());
    if ((int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent() > (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR);
    } else if ((int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent() < (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR);
    }
    pLabel->SetText(pcAttribute);

    SHOW_ATTRIBUTE(g_idMenuStat_attribute_willpower, ATTRIBUTE_WILLPOWER);
    SHOW_ATTRIBUTE(g_idMenuStat_attribute_agility, ATTRIBUTE_AGILITY);
    SHOW_ATTRIBUTE(g_idMenuStat_attribute_speed, ATTRIBUTE_SPEED);
    SHOW_ATTRIBUTE(g_idMenuStat_attribute_endurance, ATTRIBUTE_ENDURANCE);
    SHOW_ATTRIBUTE(g_idMenuStat_attribute_personality, ATTRIBUTE_PERSONALITY);
    SHOW_ATTRIBUTE(g_idMenuStat_attribute_luck, ATTRIBUTE_LUCK);

    UI_UpdateStatsPane();
}
