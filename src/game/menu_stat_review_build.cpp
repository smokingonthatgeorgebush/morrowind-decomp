// Fills in the stat review menu: what the character generation shows before it ends.
#include <stdio.h>
#include <game/mobile.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStatReview_health_layout;              // 0x007d6fd0
extern UI_ID g_idMenuStatReview_magica_layout;              // 0x007d70dc
extern UI_ID g_idMenuStatReview_fatigue_layout;             // 0x007d7048
extern UI_ID g_idMenuStatReview_health_fillbar;             // 0x007d6f32
extern UI_ID g_idMenuStatReview_magic_fillbar;              // 0x007d7024
extern UI_ID g_idMenuStatReview_fatigue_fillbar;            // 0x007d6f0c
extern UI_ID g_idMenuStatReview_attribute_strength;         // 0x007d7082
extern UI_ID g_idMenuStatReview_attribute_intellegence;     // 0x007d6f52
extern UI_ID g_idMenuStatReview_attribute_willpower;        // 0x007d6f1c
extern UI_ID g_idMenuStatReview_attribute_agility;          // 0x007d6fe4
extern UI_ID g_idMenuStatReview_attribute_speed;            // 0x007d7072
extern UI_ID g_idMenuStatReview_attribute_endurance;        // 0x007d6f00
extern UI_ID g_idMenuStatReview_attribute_personality;      // 0x007d7114
extern UI_ID g_idMenuStatReview_attribute_luck;             // 0x007d6f30
extern UI_ID g_idPartFillbar_max;                           // 0x007d7ad6
extern UI_ID g_idPartFillbar_current;                       // 0x007d7ad8
extern UI_ID g_idPartFillbar_red;                           // 0x007d7b44
extern UI_ID g_idPartFillbar_green;                         // 0x007d7ad4
extern UI_ID g_idPartFillbar_blue;                          // 0x007d7a6c

bool UI_IsConsoleEvent(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x0058f790
bool UI_HudResized(Element* pElement);                       // 0x005f5c90
bool UI_StatReviewMessageClick(int iA, int iB, int iC, int iD, Element* pElement);   // 0x0062e260
void UI_BuildStatReviewMenuLayout(Element* pMenu);           // 0x0062ba10
void UI_ListStatReviewSkills();                              // 0x0062da50
void UI_ListStatReviewSpells();                              // 0x0062cf50

#define PLAYER (g_pWorldController->GetMobilePlayer())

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

void UI_BuildStatReviewMenu(Element* pMenu) {   // 0x0062af20
    UI_BuildStatReviewMenuLayout(pMenu);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_DOUBLE_CLICK, (int)UI_HudResized, 0x20);
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);

    // Not used.
    Element* pHealth = pMenu->Get58((unsigned short)g_idMenuStatReview_health_layout);
    Element* pMagicka = pMenu->Get58((unsigned short)g_idMenuStatReview_magica_layout);
    Element* pFatigue = pMenu->Get58((unsigned short)g_idMenuStatReview_fatigue_layout);

    Element* pBar = pMenu->Get58((unsigned short)g_idMenuStatReview_health_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatReviewMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetHealthStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetHealthStatistic()->GetCurrent());
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, FloatValue(UI_GetColorRed(UI_PROPERTY_HEALTH_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(UI_PROPERTY_HEALTH_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(UI_PROPERTY_HEALTH_COLOR)), 2);

    pBar = pMenu->Get58((unsigned short)g_idMenuStatReview_magic_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatReviewMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetMagickaStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetMagickaStatistic()->GetCurrent());
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, FloatValue(UI_GetColorRed(UI_PROPERTY_MAGIC_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(UI_PROPERTY_MAGIC_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(UI_PROPERTY_MAGIC_COLOR)), 2);

    pBar = pMenu->Get58((unsigned short)g_idMenuStatReview_fatigue_fillbar);
    pBar->SetProperty(UI_PROPERTY_HELP, (int)UI_StatReviewMessageClick, 0x20);
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, PLAYER->GetFatigueStatistic()->GetBase());
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, PLAYER->GetFatigueStatistic()->GetCurrent());
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, FloatValue(UI_GetColorRed(UI_PROPERTY_FATIGUE_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(UI_PROPERTY_FATIGUE_COLOR)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(UI_PROPERTY_FATIGUE_COLOR)), 2);

    char* pcAttribute = g_kThreadSafeStringBuffer.GetSecondary();

    // These two compare whole numbers.
    Element* pLabel = pMenu->Get58((unsigned short)g_idMenuStatReview_attribute_strength);
    sprintf(pcAttribute, "%d", (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent());
    int iStrength = (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent();
    if (iStrength > (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR);
    } else if ((int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetCurrent() < (int)PLAYER->GetAttribute(ATTRIBUTE_STRENGTH)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR);
    }
    pLabel->SetText(pcAttribute);

    pLabel = pMenu->Get58((unsigned short)g_idMenuStatReview_attribute_intellegence);
    sprintf(pcAttribute, "%d", (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent());
    if ((int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent() > (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR);
    } else if ((int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetCurrent() < (int)PLAYER->GetAttribute(ATTRIBUTE_INTELLIGENCE)->GetBase()) {
        pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR);
    }
    pLabel->SetText(pcAttribute);

    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_willpower, ATTRIBUTE_WILLPOWER);
    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_agility, ATTRIBUTE_AGILITY);
    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_speed, ATTRIBUTE_SPEED);
    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_endurance, ATTRIBUTE_ENDURANCE);
    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_personality, ATTRIBUTE_PERSONALITY);
    SHOW_ATTRIBUTE(g_idMenuStatReview_attribute_luck, ATTRIBUTE_LUCK);

    UI_ListStatReviewSkills();
    UI_ListStatReviewSpells();
}
