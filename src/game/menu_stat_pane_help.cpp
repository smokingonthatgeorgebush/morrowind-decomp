// The tooltips of the stats menu's list: a skill, a faction, the birth sign, the
// reputation or the bounty. Function names are working names.
#include <stdio.h>
#include <string.h>
#include <game/asset_files.h>
#include <game/birthsign.h>
#include <game/data_handler.h>
#include <game/faction.h>
#include <game/game_setting_ids.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/skill.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuStat_skills_flag;           // 0x007d6d40: which kind of entry it is, a StatEntry
extern UI_ID g_idMenuStat_message;               // 0x007d6b82: the skill, faction or birth sign
extern UI_ID g_idPartHelpMenu_main;              // 0x007d7b60
extern const char* g_apcSkillIconNames[];        // 0x007bb158
extern char g_cSkillIconPath[];                  // 0x007d6dbc
extern char g_szDefaultIconFormat[];             // 0x00775a64: "%s\\Default Icon.tga"
extern char g_szIconsDir[];                      // 0x00775a80: "Icons"
extern char g_szTextures[];                      // 0x00775a58
extern char g_szEmptyString[];                   // 0x007c6180

Element* CreateTooltipMenu(UI_ID id);            // 0x00595a40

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
    GMST_sGoverningAttribute = 0x16,
    GMST_sExpelled = 0x4A,
    GMST_sFavoriteSkills = 0x4C,
    GMST_sBirthsignmenu1 = 0x1F1,
    GMST_sCrimeHelp = 0x305,
    GMST_sNextRank = 0x35F,
    GMST_sNeedOneSkill = 0x360,
    GMST_sNeedTwoSkills = 0x361,
    GMST_sand = 0x362,
    GMST_sSkillProgress = 0x3A5,
    GMST_sSkillMaxReached = 0x3A6,
    GMST_sSkillsMenuReputationHelp = 0x3AB,
    GMST_sTypePower = 0x59D
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetFixedWidth(Element* pElement, int iWidth) {
    if (pElement->m_iMaxWidth != iWidth) pElement->m_bFlagSizeChanged = true;
    pElement->m_iMaxWidth = iWidth;
    pElement->SetWidth(iWidth);
}

static inline const char* GetSkillIconPath(int iSkill) {
    char cPath[0x100];
    sprintf(cPath, "%s\\k\\%s", g_szIconsDir, g_apcSkillIconNames[iSkill]);
    if (!ResolveAssetPath(cPath, g_cSkillIconPath)) sprintf(g_cSkillIconPath, g_szDefaultIconFormat, g_szIconsDir);
    return g_cSkillIconPath;
}

static inline void SetBarColour(Element* pBar, int iColour) {
    PropertyValue kValue;
    kValue.m_fFloat = UI_GetColorRed(iColour);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kValue, 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(iColour)), 2);
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(iColour)), 2);
}

static inline int GetEntryKind(Element* pElement) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuStat_skills_flag;
    return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

static inline NonDynamicData* GetRecords() { return g_pDataHandler->m_pNonDynamicData; }

// The birth sign's spells and abilities are added to pHelp, below the block with their titles; only
// the powers are added to the block itself.
bool UI_StatPaneHelpEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x00627d70
    char* pcText = g_kThreadSafeStringBuffer.Get();
    Element* pMenu = CreateTooltipMenu(UI_ID_HELP_MENU);
    Element* pHelp = pMenu->Get58(g_idPartHelpMenu_main);
    pHelp->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
    if (GetEntryKind(pSource) == STAT_ENTRY_SKILL) {
        pHelp->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
        PropertyKey kKey;
        kKey.m_id = g_idMenuStat_message;
        int iSkill = pSource->GetProperty(kKey, 1, 0, 0).m_iInteger;
        Element* pTop = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        SetFixedWidth(pTop, 432);
        pTop->SetAutoHeight(true);
        pTop->m_iBorderAllSides = 6;
        pTop->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
        pTop->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
        pTop->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);
        if (ResolveAssetPath(GetSkillIconPath(iSkill), 0)) {
            Element* pIconBlock = pTop->CreateBlock(UI_PROPERTY_NULL, false);
            pIconBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
            pIconBlock->SetAutoWidth(true);
            pIconBlock->SetAutoHeight(true);
            pIconBlock->m_iBorderTop = 2;
            Element* pIcon = pIconBlock->CreateImage(UI_PROPERTY_NULL, GetSkillIconPath(iSkill), false);
            pIcon->SetHeight(32);
            pIcon->SetWidth(32);
        }
        Element* pTitle = pTop->CreateBlock(UI_PROPERTY_NULL, false);
        pTitle->m_iBorderAllSides = 0;
        pTitle->m_iPaddingAllSides = 0;
        pTitle->m_iBorderLeft = 10;
        SetFixedWidth(pTitle, 390);
        pTitle->SetAutoHeight(true);
        pTop->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
        pTitle->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        Element* pName = pTitle->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSkillBlock + iSkill), false, false);
        pName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        int iAttribute = GetRecords()->GetSkill(iSkill)->m_iGoverningAttribute;
        sprintf(pcText, "%s:  %s", SETTING_TEXT(GMST_sGoverningAttribute),
            SETTING_TEXT(GMST_sAttributeStrength + iAttribute));
        pTitle->CreateLabel(UI_RegisterID("attribute"), pcText, false, false);

        if (GetRecords()->GetSkill(iSkill)->LoadDescription()) {
            Element* pDescription = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
            pDescription->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
            SetFixedWidth(pDescription, 432);
            pDescription->m_iBorderAllSides = 6;
            pDescription->m_iBorderTop = 2;
            pDescription->m_iBorderBottom = 2;
            pDescription->SetAutoHeight(true);
            pDescription->CreateLabel(UI_PROPERTY_NULL, GetRecords()->GetSkill(iSkill)->LoadDescription(), false, false);
            GetRecords()->GetSkill(iSkill)->FreeDescription();
        }

        Element* pProgress = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        pProgress->m_fWidthProportional = 1.0f;
        pProgress->SetAutoWidth(false);
        pProgress->SetAutoHeight(true);
        pProgress->m_iBorderAllSides = 6;
        pProgress->m_iBorderTop = 2;
        pProgress->m_iBorderBottom = 10;
        pProgress->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
        pProgress->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
        pProgress->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        if (g_pWorldController->GetMobilePlayer()->GetSkillValue(iSkill) < 100.0f) {
            const char* pcCaption = SETTING_TEXT(GMST_sSkillProgress);
            Element* pCaption = pProgress->CreateLabel(UI_RegisterID("level"), pcCaption, false, false);
            pCaption->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
            pCaption->m_iBorderBottom = 3;
            Element* pBar = pProgress->CreateWidget(UI_RegisterID("progressbar"), UI_CreatePartFillbar, false);
            pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, FloatValue(100.0f), 2);
            SetBarColour(pBar, UI_PROPERTY_HEALTH_COLOR);
            float fNeeded = g_pWorldController->GetMobilePlayer()->GetSkillProgressRequirement(iSkill);
            float fProgress = g_pWorldController->GetMobilePlayer()->m_afSkillProgress[iSkill];
            float fPercent = fProgress / fNeeded * 100.0f;
            if (fProgress != 0.0f) {
                if (fPercent > 0.0f && fPercent < 100.0f) {
                    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(fPercent), 2);
                } else if (fPercent <= 0.0f) {
                    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(0.0f), 2);
                } else {
                    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(100.0f), 2);
                }
            } else {
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(0.0f), 2);
            }
        } else {
            pProgress->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSkillMaxReached), false, false);
        }
    } else if (GetEntryKind(pSource) == STAT_ENTRY_REPUTATION) {
        Element* pBlock = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        SetFixedWidth(pBlock, 432);
        pBlock->SetAutoHeight(true);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
        pBlock->m_iBorderAllSides = 6;
        pBlock->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSkillsMenuReputationHelp), false, false);
    } else if (GetEntryKind(pSource) == STAT_ENTRY_FACTION) {
        Element* pBlock = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        SetFixedWidth(pBlock, 432);
        pBlock->SetAutoHeight(true);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
        pBlock->m_iBorderAllSides = 6;
        pBlock->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        char* pcLine = g_kThreadSafeStringBuffer.Get();
        PropertyKey kKey;
        kKey.m_id = g_idMenuStat_message;
        Faction* pFaction = (Faction*)pSource->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pFaction->GetPlayerExpelled()) {
            pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sExpelled), false, false);
        } else {
            Element* pName = pBlock->CreateLabel(UI_PROPERTY_NULL, pFaction->GetObjectID(), false, false);
            pName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
            Element* pRank = pBlock->CreateLabel(UI_PROPERTY_NULL,
                pFaction->m_aacRankNames[pFaction->GetEffectivePlayerRank()], false, false);
            pRank->m_iBorderBottom = 10;
            if (pFaction->GetEffectivePlayerRank() < 9) {
                FactionRank kNext = pFaction->m_akRanks[pFaction->GetEffectivePlayerRank() + 1];
                sprintf(pcLine, "%s %s", SETTING_TEXT(GMST_sNextRank),
                    pFaction->m_aacRankNames[pFaction->GetEffectivePlayerRank() + 1]);
                Element* pNextRank = pBlock->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
                pNextRank->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
                sprintf(pcLine, "%s: %d, %s: %d",
                    SETTING_TEXT(GMST_sAttributeStrength + pFaction->m_aiAttributes[0]), kNext.m_aiReqAttributes[0],
                    SETTING_TEXT(GMST_sAttributeStrength + pFaction->m_aiAttributes[1]), kNext.m_aiReqAttributes[1]);
                Element* pAttributes = pBlock->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
                pAttributes->m_iBorderBottom = 10;
                Element* pFavorite = pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sFavoriteSkills), false, false);
                pFavorite->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
                sprintf(pcLine, g_szEmptyString);
                for (int i = 0; i < 7; i++) {
                    if (pFaction->m_aiSkills[i] != -1) {
                        if (i) sprintf(pcLine, "%s, ", pcLine);
                        sprintf(pcLine, "%s%s", pcLine, SETTING_TEXT(GMST_sSkillBlock + pFaction->m_aiSkills[i]));
                    }
                }
                pBlock->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
                int iFirst = kNext.m_aiReqSkills[0];
                int iSecond = kNext.m_aiReqSkills[1];
                if (iFirst) {
                    if (iSecond) {
                        sprintf(pcLine, "%s %d %s %s %d", SETTING_TEXT(GMST_sNeedOneSkill), iFirst, SETTING_TEXT(GMST_sand),
                            SETTING_TEXT(GMST_sNeedTwoSkills), iSecond);
                    } else {
                        sprintf(pcLine, "%s %d. ", SETTING_TEXT(GMST_sNeedOneSkill), iFirst);
                    }
                } else if (iSecond) {
                    sprintf(pcLine, "%s %d.", SETTING_TEXT(GMST_sNeedTwoSkills), iSecond);
                }
                Element* pSkills = pBlock->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
                pSkills->m_iBorderTop = 10;
            }
        }
    } else if (GetEntryKind(pSource) == STAT_ENTRY_BIRTH_SIGN) {
        Element* pBlock = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        SetFixedWidth(pBlock, 432);
        pBlock->SetAutoHeight(true);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
        pBlock->m_iBorderAllSides = 6;
        pBlock->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        pBlock->SetProperty(UI_PROPERTY_WRAP_TEXT, IntegerValue(UI_PROPERTY_TRUE), 0x10);
        PropertyKey kKey;
        kKey.m_id = g_idMenuStat_message;
        Birthsign* pSign = (Birthsign*)pSource->GetProperty(kKey, 8, 0, 0).m_pPointer;
        char* pcLine = g_kThreadSafeStringBuffer.Get();
        sprintf(pcLine, "%s\\", g_szTextures);
        strcat(pcLine, pSign->GetTexturePath());
        Element* pFrame = pBlock->CreateNif(UI_PROPERTY_NULL, "menu_thin_border.NIF", false);
        pFrame->SetAutoWidth(true);
        pFrame->SetAutoHeight(true);
        pFrame->m_iPaddingAllSides = 3;
        Element* pPicture = pFrame->CreateImage(UI_PROPERTY_NULL, pcLine, false);
        pPicture->SetHeight(128);
        pPicture->SetWidth(256);
        Element* pName = pBlock->CreateLabel(UI_PROPERTY_NULL, ((NamedRecord*)pSign)->GetName(), false, false);
        pName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
        if (pSign->GetDescription()) {
            pBlock->CreateLabel(UI_PROPERTY_NULL, pSign->GetDescription(), false, false);
            pSign->FreeDescription();
        }

        bool bFound = false;
        IteratedList* pSpells = &pSign->m_kSpells.m_kList;
        IteratedList::Node* p;
        sprintf(pcLine, g_szEmptyString);
        for (p = pSpells->GetFirst(); p; p = pSpells->GetNext()) {
            Spell* pSpell = (Spell*)p->m_pData;
            if (pSpell->m_cCastType == SPELL_CAST_SPELL) {
                sprintf(pcLine, "%s %s", pcLine, pSpell->GetName());
                bFound = true;
            }
        }
        if (bFound) {
            Element* pTitle = pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sSpells), false, false);
            pTitle->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
            pTitle->m_iBorderTop = 8;
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
        }
        bFound = false;
        sprintf(pcLine, g_szEmptyString);
        for (p = pSpells->GetFirst(); p; p = pSpells->GetNext()) {
            Spell* pSpell = (Spell*)p->m_pData;
            if (pSpell->m_cCastType == SPELL_CAST_ABILITY) {
                sprintf(pcLine, "%s %s", pcLine, pSpell->GetName());
                bFound = true;
            }
        }
        if (bFound) {
            Element* pTitle = pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sBirthsignmenu1), false, false);
            pTitle->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
            pTitle->m_iBorderTop = 8;
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
        }
        bFound = false;
        sprintf(pcLine, g_szEmptyString);
        for (p = pSpells->GetFirst(); p; p = pSpells->GetNext()) {
            Spell* pSpell = (Spell*)p->m_pData;
            if (pSpell->m_cCastType == SPELL_CAST_POWER) {
                sprintf(pcLine, "%s %s", pcLine, pSpell->GetName());
                bFound = true;
            }
        }
        if (bFound) {
            Element* pTitle = pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sTypePower), false, false);
            pTitle->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
            pTitle->m_iBorderTop = 8;
            pBlock->CreateLabel(UI_PROPERTY_NULL, pcLine, false, false);
        }
    } else if (GetEntryKind(pSource) == STAT_ENTRY_BOUNTY) {
        Element* pBlock = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        SetFixedWidth(pBlock, 432);
        pBlock->SetAutoHeight(true);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.0f), 2);
        pBlock->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.0f), 2);
        pBlock->m_iBorderAllSides = 6;
        pBlock->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        pBlock->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sCrimeHelp), false, false);
    }
    return true;
}
