// The list of the stats menu: the major, minor and other skills, the factions,
// the birth sign, the reputation and the bounty.
#include <stdio.h>
#include <game/class.h>
#include <game/data_handler.h>
#include <game/faction.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStat_message;               // 0x007d6b82: the skill, faction or birth sign
extern UI_ID g_idMenuStat_faction_layout;        // 0x007d6c20
extern UI_ID g_idMenuStat_minor_layout;          // 0x007d6d28
extern UI_ID g_idMenuStat_skills_flag;           // 0x007d6d40: which kind of entry it is, a StatEntry
extern UI_ID g_idMenuStat_misc_layout;           // 0x007d6d42
extern UI_ID g_idMenuStat_birth_layout;          // 0x007d6d50
extern UI_ID g_idMenuStat_Bounty_layout;         // 0x007d6d52
extern UI_ID g_idMenuStat_scroll_pane;           // 0x007d6d88
extern UI_ID g_idMenuStat_major_layout;          // 0x007d6ee8
extern UI_ID g_idPartScrollPane_pane;            // 0x007d821c

extern int g_aiMiscSkills[27];                   // 0x007d6a08
extern int g_aiMiscSkillValues[27];              // 0x007d6bac: working name

void UI_CollectMiscSkills();                     // 0x006265c0
void UI_UpdateArmorRating();                     // 0x005cdc30
void UI_UpdateMagicItemCosts();                  // 0x005e1f40
bool UI_StatPaneHelpEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x00627d70
void UpdateStatsScrollPane(Element*, int, int, int, Element*);   // 0x00649870

class NamedRecord {
public:
    const char* GetName();                       // 0x00474d00: a birth sign's name
};

enum StatEntry {
    STAT_ENTRY_SKILL = 1,
    STAT_ENTRY_FACTION = 2,
    STAT_ENTRY_BIRTH_SIGN = 3,
    STAT_ENTRY_REPUTATION = 4,
    STAT_ENTRY_BOUNTY = 5
};

enum {
    GMST_sSkillClassMajor = 0x10,
    GMST_sSkillClassMinor = 0x11,
    GMST_sSkillClassMisc = 0x12,
    GMST_sFaction = 0x39F,
    GMST_sBirthSign = 0x3A0,
    GMST_sBounty = 0x3A1,
    GMST_sReputation = 0x3A2,
    FIRST_SKILL_NAME = 0x380
};

const int MISC_SKILL_COUNT = 27 - 2 * 5;

struct SkillPair {
    int m_iMinor;
    int m_iMajor;
};

#define PLAYER (g_pWorldController->GetMobilePlayer())
#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void AddHeading(Element* pList, int iSetting) {
    Element* pHeading = pList->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(iSetting), false, false);
    pHeading->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
}

static inline void AddDivider(Element* pList) {
    Element* pDivider = pList->CreateImage(UI_PROPERTY_NULL, "Textures\\menu_divider.tga", false);
    pDivider->m_bFlagExtendImageToBounds = true;
    pDivider->m_fWidthProportional = 1.0f;
    pDivider->SetProperty(UI_PROPERTY_BORDER, IntegerValue(8), 1);
}

static inline void SetHelp(Element* pElement, StatEntry eEntry) {
    pElement->SetProperty(UI_PROPERTY_HELP, (int)UI_StatPaneHelpEvent, 0x20);
    pElement->SetProperty((Property)(unsigned short)g_idMenuStat_skills_flag, IntegerValue(eEntry), 1);
}

// One skill: its name, and its value in green when something raises it or in red when
// something lowers it.
#define ADD_SKILL(id, iSkill, iValue) \
    do { \
        Element* pRow = pPane->CreateBlock((unsigned short)id, false); \
        pRow->m_fWidthProportional = 1.0f; \
        pRow->SetAutoHeight(true); \
        pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2); \
        SetHelp(pRow, STAT_ENTRY_SKILL); \
        pRow->SetProperty((Property)(unsigned short)g_idMenuStat_message, IntegerValue(iSkill), 1); \
        Element* pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(FIRST_SKILL_NAME + iSkill), false, false); \
        SetHelp(pLabel, STAT_ENTRY_SKILL); \
        pLabel->SetProperty((Property)(unsigned short)g_idMenuStat_message, IntegerValue(iSkill), 1); \
        pLabel->m_iBorderLeft = 10; \
        sprintf(pcBuffer, "%i", iValue); \
        pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, pcBuffer, false, false); \
        if (PLAYER->GetSkillValue(iSkill) > PLAYER->GetSkillStatistic(iSkill)->GetBase()) { \
            pLabel->SetPaletteColour(UI_PROPERTY_POSITIVE_COLOR); \
        } else if (PLAYER->GetSkillValue(iSkill) < PLAYER->GetSkillStatistic(iSkill)->GetBase()) { \
            pLabel->SetPaletteColour(UI_PROPERTY_NEGATIVE_COLOR); \
        } \
        pLabel->m_iBorderRight = 5; \
    } while (0)

void UI_UpdateStatsPane() {   // 0x006266d0
    Element* pMenu = UI_FindMenu((unsigned short)g_idMenuStat);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pPane = pMenu->Get58((unsigned short)g_idPartScrollPane_pane);
        Class* pClass = ((NPCInstance*)PLAYER->m_pNPCInstance)->m_pNPC->GetClass();
        SkillPair* pSkills = (SkillPair*)pClass->m_aiSkills;
        pPane->DestroyChildren();

        AddHeading(pPane, GMST_sSkillClassMajor);
        int i;
        for (i = 0; i < 5; i++) {
            ADD_SKILL(g_idMenuStat_major_layout, pSkills[i].m_iMajor, (int)PLAYER->GetSkillValue(pSkills[i].m_iMajor));
        }

        AddDivider(pPane);
        AddHeading(pPane, GMST_sSkillClassMinor);
        for (i = 0; i < 5; i++) {
            ADD_SKILL(g_idMenuStat_minor_layout, pSkills[i].m_iMinor, (int)PLAYER->GetSkillValue(pSkills[i].m_iMinor));
        }

        AddDivider(pPane);
        AddHeading(pPane, GMST_sSkillClassMisc);
        UI_CollectMiscSkills();
        for (i = 0; i < MISC_SKILL_COUNT; i++) {
            g_aiMiscSkillValues[i] = (int)PLAYER->GetSkillValue(g_aiMiscSkills[i]);
            ADD_SKILL(g_idMenuStat_misc_layout, g_aiMiscSkills[i], g_aiMiscSkillValues[i]);
        }

        AddDivider(pPane);
        AddHeading(pPane, GMST_sFaction);
        IteratedList* pFactions = g_pDataHandler->m_pNonDynamicData->m_pFactions;
        if (pFactions->GetCount()) {
            for (IteratedList::Node* pNode = pFactions->GetFirst(); pNode; pNode = pFactions->GetNext()) {
                Faction* pFaction = (Faction*)pNode->m_pData;
                // The first test is for a hidden faction.
                if (!(pFaction->m_iUnknown27C & 1) && pFaction && pFaction->GetPlayerJoined()) {
                    sprintf(pcBuffer, "%s", pFaction->GetObjectID());
                    Element* pLabel = pPane->CreateLabel((unsigned short)g_idMenuStat_faction_layout, pcBuffer, false, false);
                    pLabel->m_iBorderLeft = 10;
                    SetHelp(pLabel, STAT_ENTRY_FACTION);
                    pLabel->SetProperty((Property)(unsigned short)g_idMenuStat_message, (int)pFaction, 8);
                }
            }
        }

        NamedRecord* pBirthsign = (NamedRecord*)PLAYER->m_pBirthsign;
        AddDivider(pPane);
        Element* pHeading = pPane->CreateLabel((unsigned short)g_idMenuStat_birth_layout, SETTING_TEXT(GMST_sBirthSign), false, false);
        pHeading->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        if (pBirthsign) {
            const char* pcName = pBirthsign->GetName();
            Element* pLabel = pPane->CreateLabel(UI_RegisterID("birth"), pcName, false, false);
            pLabel->m_iBorderLeft = 10;
            SetHelp(pLabel, STAT_ENTRY_BIRTH_SIGN);
            pLabel->SetProperty((Property)(unsigned short)g_idMenuStat_message, (int)pBirthsign, 8);
        }

        AddDivider(pPane);
        Element* pRow = pPane->CreateBlock((unsigned short)g_idMenuStat_misc_layout, false);
        pRow->m_fWidthProportional = 1.0f;
        pRow->SetAutoHeight(true);
        pRow->m_iBorderRight = 4;
        pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        sprintf(pcBuffer, "%s", SETTING_TEXT(GMST_sReputation));
        Element* pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, pcBuffer, false, false);
        pLabel->m_iBorderLeft = 10;
        sprintf(pcBuffer, "%d ", PLAYER->GetInstanceReputation());
        SetHelp(pLabel, STAT_ENTRY_REPUTATION);
        pRow->CreateLabel(UI_PROPERTY_NULL, pcBuffer, false, false);

        pRow = pPane->CreateBlock((unsigned short)g_idMenuStat_misc_layout, false);
        pRow->m_fWidthProportional = 1.0f;
        pRow->SetAutoHeight(true);
        pRow->m_iBorderRight = 4;
        pRow->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(-1.0f), 2);
        pLabel = pRow->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sBounty), false, false);
        pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_StatPaneHelpEvent, 0x20);
        pLabel->m_iBorderLeft = 10;
        pLabel->SetProperty((Property)(unsigned short)g_idMenuStat_skills_flag, IntegerValue(STAT_ENTRY_BOUNTY), 1);
        char* pcBounty = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBounty, "%d ", PLAYER->GetBounty());
        pRow->CreateLabel((unsigned short)g_idMenuStat_Bounty_layout, pcBounty, false, false);

        pMenu->PerformLayout(true);
        Element* pScrollPane = pMenu->Get58((unsigned short)g_idMenuStat_scroll_pane);
        UpdateStatsScrollPane(pScrollPane, UI_PROPERTY_NULL, 0, 0, pScrollPane);
    }
    UI_UpdateArmorRating();
    UI_UpdateMagicItemCosts();
}
