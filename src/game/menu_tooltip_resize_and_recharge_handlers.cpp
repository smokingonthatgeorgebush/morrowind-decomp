// The effect help tooltips of the enchanting and spellmaking menus, the help
// menu's resize and the soul gem recharge roll. Function names are working names.
#include <stdlib.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/skill.h>
#include <game/ui.h>
#include <game/world_controller.h>

Element* __cdecl CreateTooltipMenu(short sID);  // 0x00595a40
struct TooltipElement {
    void SetText(short sID, const char* pcText, int iA, int iB);   // 0x00588be0
};

extern UI_ID g_idMenuEnchantment_helptag;       // 0x007d3600

bool UI_ShowEnchantCastTypeHelp(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x005c72e0
    Element* pHelp = CreateTooltipMenu((short)UI_ID_HELP_MENU);
    Element* pBlock = pHelp->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pBlock->SetWidth(0x10E);
    pBlock->SetAutoHeight(true);
    PropertyValue kWrap;
    kWrap.m_iInteger = UI_PROPERTY_TRUE;
    pBlock->SetProperty(UI_PROPERTY_WRAP_TEXT, kWrap, 0x10);
    if (pBlock) {
        PropertyKey kTag = *(PropertyKey*)&g_idMenuEnchantment_helptag;
        int iTag = pSource->GetProperty(kTag, 1, 0, 0).m_iInteger;
        if (iTag) switch (iTag) {
        case 1: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp1), 0, 0); break;
        case 2: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp2), 0, 0); break;
        case 3: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp3), 0, 0); break;
        case 4: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp4), 0, 0); break;
        case 5: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp5), 0, 0); break;
        case 6: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp6), 0, 0); break;
        case 7: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp7), 0, 0); break;
        case 8: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp8), 0, 0); break;
        case 9: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp9), 0, 0); break;
        case 10: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sEnchantmentHelp10), 0, 0); break;
        }
    }
    return true;
}

extern UI_ID g_idMenuSpellmaking_helptag;       // 0x007d68c6

bool UI_ShowSpellmakingHelp(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x00623350
    Element* pHelp = CreateTooltipMenu((short)UI_ID_HELP_MENU);
    Element* pBlock = pHelp->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
    pBlock->SetWidth(0x10E);
    pBlock->SetAutoHeight(true);
    PropertyValue kWrap;
    kWrap.m_iInteger = UI_PROPERTY_TRUE;
    pBlock->SetProperty(UI_PROPERTY_WRAP_TEXT, kWrap, 0x10);
    if (pBlock) {
        PropertyKey kTag;
        kTag.m_id = g_idMenuSpellmaking_helptag;
        int iTag = pSource->GetProperty(kTag, 1, 0, 0).m_iInteger;
        if (iTag) switch (iTag) {
        case 1: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp1), 0, 0); break;
        case 2: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp2), 0, 0); break;
        case 3: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp3), 0, 0); break;
        case 4: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp4), 0, 0); break;
        case 5: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp5), 0, 0); break;
        case 6: ((TooltipElement*)pBlock)->SetText((short)UI_PROPERTY_NULL,
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sSpellmakingHelp6), 0, 0); break;
        }
    }
    return true;
}

extern UI_ID g_idMenuMulti_help_box;            // 0x007d4a60
extern UI_ID g_idPartHelpMenu_main;             // 0x007d7b60

bool UI_SizeHelpToCorner(Element* pElement) {   // 0x0063f8b0
    Element* pTop = pElement->GetTopLevelParent();
    Element* pMain = pTop->Get58(g_idPartHelpMenu_main);
    pTop->SetAutoWidth(false);
    pTop->SetAutoHeight(false);
    pTop->m_fUnknown118 = -1.0f;
    pTop->m_fUnknown11C = -1.0f;
    pMain->SetAutoWidth(false);
    pMain->SetAutoHeight(false);
    pMain->m_fUnknown118 = -1.0f;
    pMain->m_fUnknown11C = -1.0f;
    int iWidth = (int)(g_pWorldController->m_iViewWidth * 0.6666f);
    int iHeight = (int)(g_pWorldController->m_iViewHeight * 0.6666f);
    Element* pMulti = UI_FindMenu(g_idMenuMulti);
    if (pMulti && pMulti->m_bVisibleAtLastUpdate) {
        Element* pBox = pMulti->Get58(g_idMenuMulti_help_box);
        if (pBox) {
            if (pBox->m_pParent && pBox->m_iWidth == (int)UI_PROPERTY_INHERIT) {
                iWidth = pBox->m_pParent->GetInheritedWidth();
            } else {
                iWidth = abs(pBox->m_iWidth);
            }
        }
    }
    pTop->SetWidth(iWidth);
    pTop->SetHeight(iHeight);
    pMain->SetWidth(iWidth);
    pMain->SetHeight(iHeight);
    return true;
}

int TES3_Rand(unsigned int uiSeed);         // 0x0047b3b0

// The roll for recharging an enchanted item with a soul gem: 0 if it fails,
// else the part of the soul's charge that goes into the item. Intelligence
// adds up to 20. Luck adds up to 10, but above 100 it adds only 1, as in the
// original.
float UI_RollSoulGemRecharge() {                // 0x0060ee80
    float fSkill = g_pWorldController->GetMobilePlayer()->GetSkillValue(SKILL_ENCHANT);
    float fLuck = g_pWorldController->GetMobilePlayer()->m_akAttributes[ATTRIBUTE_LUCK].GetCurrent() * 0.1f;
    if (fLuck > 10.0f || fLuck < 1.0f) fLuck = 1.0f;
    float fIntelligence = g_pWorldController->GetMobilePlayer()->m_akAttributes[ATTRIBUTE_INTELLIGENCE].GetCurrent() * 0.2f;
    if (fIntelligence > 20.0f) {
        fIntelligence = 20.0f;
    } else if (fIntelligence < 1.0f) {
        fIntelligence = 1.0f;
    }
    float fChance = (fIntelligence + fLuck + fSkill)
        * g_pWorldController->GetMobilePlayer()->GetFatigueTerm();
    int iRoll = TES3_Rand(0) % 100;
    float fRoll = (float)iRoll;
    if (fRoll <= fChance) return fRoll / fChance;
    return 0.0f;
}
