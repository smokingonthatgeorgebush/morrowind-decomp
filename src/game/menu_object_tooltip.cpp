// The tooltip of an object: what the help menu shows for a reference in the
// world and for an item in a menu.
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/armor.h>
#include <game/cell.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/faction.h>
#include <game/ingredient.h>
#include <game/item_data.h>
#include <game/light.h>
#include <game/lockpick.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/misc_item.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/probe.h>
#include <game/reference.h>
#include <game/repair_tool.h>
#include <game/statistic.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/weapon.h>
#include <game/world_controller.h>

extern UI_ID g_idPartHelpMenu_object;       // 0x007d7c50
extern UI_ID g_idPartHelpMenu_main;         // 0x007d7b60
extern UI_ID g_idPartHelpMenu_fillbar;      // 0x007d7c52
extern int g_aiItemCastTypeSettings[];      // 0x007947b8
extern int g_aiEffectRangeNameSettings[];   // 0x007947c8
extern int g_aiSkillNameSettings[];
extern int g_aiAttributeNameSettings[];

Element* CreateTooltipMenu(UI_ID id);
Element* __cdecl UI_FindHelpLayerElement(int iID);          // 0x00595a10
void UI_RequestClearHelpMenu();                             // 0x00595e20
void UI_SetObjectIconOrDefault(BaseObject* pObject);        // 0x005cb4b0: leaves the path in the thread's buffer
bool UI_IconExistsForName(char* pcRecord);                  // 0x005e2e00: and so does this
void UI_AddTravelMarkerHelp(Cell* pCell, Element* pMain);   // 0x005f0da0

enum {
    EFFECT_WEAKNESS_TO_FIRE = 28,
    EFFECT_WEAKNESS_TO_FROST = 29,
    EFFECT_WEAKNESS_TO_SHOCK = 30,
    EFFECT_WEAKNESS_TO_MAGICKA = 31,
    EFFECT_WEAKNESS_TO_COMMON_DISEASE = 32,
    EFFECT_WEAKNESS_TO_BLIGHT_DISEASE = 33,
    EFFECT_WEAKNESS_TO_CORPRUS = 34,
    EFFECT_WEAKNESS_TO_POISON = 35,
    EFFECT_WEAKNESS_TO_NORMAL_WEAPONS = 36,
    EFFECT_CHAMELEON = 40,
    EFFECT_BLIND = 47,
    EFFECT_DISPEL = 57,
    EFFECT_TELEKINESIS = 59,
    EFFECT_DETECT_ANIMAL = 64,
    EFFECT_DETECT_ENCHANTMENT = 65,
    EFFECT_DETECT_KEY = 66,
    EFFECT_REFLECT = 68,
    EFFECT_FORTIFY_MAGICKA_MULTIPLIER = 84,
    EFFECT_RESIST_FIRE = 90,
    EFFECT_RESIST_FROST = 91,
    EFFECT_RESIST_SHOCK = 92,
    EFFECT_RESIST_MAGICKA = 93,
    EFFECT_RESIST_COMMON_DISEASE = 94,
    EFFECT_RESIST_BLIGHT_DISEASE = 95,
    EFFECT_RESIST_CORPRUS = 96,
    EFFECT_RESIST_POISON = 97,
    EFFECT_RESIST_NORMAL_WEAPONS = 98,
    EFFECT_RESIST_PARALYSIS = 99,
    EFFECT_COMMAND_CREATURE = 118,
    EFFECT_COMMAND_HUMANOID = 119
};

enum {
    GMST_sAttack = 0x025,
    GMST_sUses = 0x026,
    GMST_sQuality = 0x027,
    GMST_sCharges = 0x028,
    GMST_sArmorRating = 0x029,
    GMST_sSlash = 0x02A,
    GMST_sThrust = 0x02B,
    GMST_sChop = 0x02C,
    GMST_sCondition = 0x02E,
    GMST_sWeight = 0x02F,
    GMST_sValue = 0x030,
    GMST_sLight = 0x031,           // then sMedium and sHeavy
    GMST_sTrapped = 0x1CC,
    GMST_sLockLevel = 0x1CD,
    GMST_sUnlocked = 0x1CF,
    GMST_sWerewolfPopup = 0x24F,
    GMST_sfeet = 0x2BD,
    GMST_sXTimes = 0x2BE,
    GMST_sXTimesINT = 0x2BF,
    GMST_sOneHanded = 0x363,
    GMST_sTwoHanded = 0x364,
    GMST_sType = 0x365,
    GMST_sLevel = 0x39D,
    GMST_sLevels = 0x39E,
    GMST_fWortChanceValue = 0x3B7
};

// The animation groups weapons are held in.
enum {
    WEAPON_GROUP_BOW = 0x8A,
    WEAPON_GROUP_CROSSBOW = 0x8B,
    WEAPON_GROUP_THROWN = 0x8C,
    WEAPON_GROUP_ONE_HAND = 0x8D,
    WEAPON_GROUP_TWO_CLOSE = 0x8E,
    WEAPON_GROUP_TWO_WIDE = 0x8F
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
}

// A werewolf's name stays hidden.
static inline bool WriteWerewolfName(BaseObject* pBase, MobileObject* pMobile, char* pcText) {
    if (pBase->m_kObjectType.Get() == OBJECT_TYPE_NPC && pMobile && pMobile->GetFlagWerewolf()) {
        strcpy(pcText, SETTING_TEXT(GMST_sWerewolfPopup));
        return true;
    }
    return false;
}

void MenuInputController::DisplayObjectTooltip(void* pFirst, void* pSecond, int iCount) {   // 0x00590d90
    BaseObject* pObject = (BaseObject*)pFirst;
    if (!pObject) return;

    BaseObject* pBase = pObject;
    MobileObject* pMobile = 0;
    ItemData* pData = (ItemData*)pSecond;
    TravelDestination* pDestination = 0;
    LockData* pLock = 0;

    Element* pMenu = CreateTooltipMenu(UI_ID_HELP_MENU);
    pMenu->SetProperty((Property)(unsigned short)g_idPartHelpMenu_object, (int)pObject, 8);
    Element* pHelp = pMenu->Get58(g_idPartHelpMenu_main);

    if (pObject->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
        Reference* pReference = (Reference*)pObject;
        pBase = pReference->m_pBaseObject;
        pData = pReference->GetAttachedItemData();
        pDestination = (TravelDestination*)pReference->GetAttachedTravelDestination();
        pLock = (LockData*)pReference->GetAttachedLockData();
        pMobile = pReference->GetAttachedMobileObject();
    }

    char* pcText = g_kThreadSafeStringBuffer.Get();
    char* pcExtra = g_kThreadSafeStringBuffer.GetSecondary();

    // What lies in the world and can be taken is shown with its icon.
    bool bNamed;
    Element* pTitle = 0;
    if (pObject->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
        if ((pBase->m_kObjectType.Get() == OBJECT_TYPE_AMMO || pBase->m_kObjectType.Get() == OBJECT_TYPE_WEAPON ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_ARMOR || pBase->m_kObjectType.Get() == OBJECT_TYPE_LOCKPICK ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_APPARATUS || pBase->m_kObjectType.Get() == OBJECT_TYPE_LIGHT ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_CLOTHING || pBase->m_kObjectType.Get() == OBJECT_TYPE_PROBE ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL || pBase->m_kObjectType.Get() == OBJECT_TYPE_MISC_ITEM ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_ALCHEMY || pBase->m_kObjectType.Get() == OBJECT_TYPE_BOOK ||
             pBase->m_kObjectType.Get() == OBJECT_TYPE_INGREDIENT) &&
            (pBase->m_kObjectType.Get() != OBJECT_TYPE_LIGHT || ((Light*)pBase)->m_uiFlags & 2)) {
            pTitle = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
            pTitle->SetAutoWidth(true);
            pTitle->SetAutoHeight(true);
            pTitle->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
            pTitle->SetProperty(UI_PROPERTY_ALIGN_Y, FloatValue(0.5f), 2);
            UI_SetObjectIconOrDefault(pBase);
            Element* pIcon = pTitle->CreateImage(UI_PROPERTY_NULL, pcText, false);
            pIcon->SetHeight(32);
            pIcon->SetWidth(32);
        }

        // Read through a reference, this compiles to the same code as the check in the other branch.
        BaseObject*& pWorldObject = pBase;
        bNamed = WriteWerewolfName(pWorldObject, pMobile, pcText);
    } else {
        bNamed = WriteWerewolfName(pBase, pMobile, pcText);
    }

    // What has no name shows its ID.
    if (!bNamed) {
        if (pBase->GetName() && strlen(pBase->GetName())) strcpy(pcText, pBase->GetName());
        else strcpy(pcText, pBase->GetObjectID());
    }
    if (iCount > 1) {
        sprintf(pcExtra, " (%d)", iCount);
        strcat(pcText, pcExtra);
    }

    if (pData) {
        switch (pBase->m_kObjectType.Get()) {
        case OBJECT_TYPE_LOCKPICK:
        case OBJECT_TYPE_PROBE:
        case OBJECT_TYPE_REPAIR_TOOL:
        case OBJECT_TYPE_ARMOR:
            if ((unsigned int)pData->m_iCount > 1) {
                sprintf(pcExtra, " (%d)", pData->m_iCount);
                strcat(pcText, pcExtra);
            }
            break;
        case OBJECT_TYPE_MISC_ITEM:
            if (IsSoulGem(pBase) && pData->m_fCharge != -1.0f) {
                if (((BaseObject*)pData->m_iSoul)->GetName() && strlen(((BaseObject*)pData->m_iSoul)->GetName())) {
                    sprintf(pcExtra, " (%s)", ((BaseObject*)pData->m_iSoul)->GetName());
                } else {
                    sprintf(pcExtra, " (%s)", ((BaseObject*)pData->m_iSoul)->GetObjectID());
                }
                strcat(pcText, pcExtra);
            } else if ((unsigned int)pData->m_iCount > 1) {
                sprintf(pcExtra, " (%d)", pData->m_iCount);
                strcat(pcText, pcExtra);
            }
            break;
        case OBJECT_TYPE_WEAPON:
            if (((Weapon*)pBase)->m_cWeaponType == WEAPON_TYPE_THROWN ||
                ((Weapon*)pBase)->m_cWeaponType == WEAPON_TYPE_ARROW ||
                ((Weapon*)pBase)->m_cWeaponType == WEAPON_TYPE_BOLT) {
                if ((unsigned int)pData->m_iCount > 1) {
                    sprintf(pcExtra, " (%d)", pData->m_iCount);
                    strcat(pcText, pcExtra);
                }
                break;
            }
        default:
            if ((unsigned int)pData->m_iCount > 1) {
                sprintf(pcExtra, " (%d)", pData->m_iCount);
                strcat(pcText, pcExtra);
            }
            break;
        }
    } else {
        for (int i = 1; i < 5; i++) {
            if (pBase == g_akGoldData[i].m_pObject) {
                sprintf(pcExtra, " (%d)", g_akGoldData[i].m_iValue);
                strcat(pcText, pcExtra);
                break;
            }
        }
    }

    if (pTitle) {
        Element* pName = pTitle->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        pName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    } else {
        Element* pName = pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        pName->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    }

    switch (pBase->m_kObjectType.Get()) {
    case OBJECT_TYPE_WEAPON: {
        Weapon* pWeapon = (Weapon*)pBase;
        int iSkill = g_aiWeaponTypeSkills[pWeapon->m_cWeaponType];
        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sType), SETTING_TEXT(GMST_sSkillBlock + iSkill));
        switch (g_aucWeaponTypeAnimationGroups[pWeapon->m_cWeaponType]) {
        case WEAPON_GROUP_BOW:
        case WEAPON_GROUP_CROSSBOW:
        case WEAPON_GROUP_THROWN:
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            sprintf(pcText, "%s: %d - %d", SETTING_TEXT(GMST_sAttack), pWeapon->m_ucChopMin, pWeapon->m_ucChopMax);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            break;
        case WEAPON_GROUP_ONE_HAND:
            sprintf(pcText, "%s, %s", pcText, SETTING_TEXT(GMST_sOneHanded));
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            goto melee;
        case WEAPON_GROUP_TWO_CLOSE:
        case WEAPON_GROUP_TWO_WIDE:
            sprintf(pcText, "%s, %s", pcText, SETTING_TEXT(GMST_sTwoHanded));
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        default:
        melee:
            sprintf(pcText, "%s: %d - %d", SETTING_TEXT(GMST_sChop), pWeapon->m_ucChopMin, pWeapon->m_ucChopMax);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            sprintf(pcText, "%s: %d - %d", SETTING_TEXT(GMST_sSlash), pWeapon->m_ucSlashMin, pWeapon->m_ucSlashMax);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            sprintf(pcText, "%s: %d - %d", SETTING_TEXT(GMST_sThrust), pWeapon->m_ucThrustMin, pWeapon->m_ucThrustMax);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            break;
        }
        if (pWeapon->m_cWeaponType < WEAPON_TYPE_THROWN) {
            if (pData) sprintf(pcText, "%s: %d/%d", SETTING_TEXT(GMST_sCondition), pData->m_iCondition, pBase->GetDurability());
            else sprintf(pcText, "%s: %d/%d", SETTING_TEXT(GMST_sCondition), pBase->GetDurability(), pBase->GetDurability());
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        }
        break;
    }

    case OBJECT_TYPE_ARMOR:
        sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sArmorRating),
            (int)((Armor*)pBase)->CalculateArmorRating(g_pWorldController->GetMobilePlayer()));
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        if (pData) sprintf(pcText, "%s: %d/%d", SETTING_TEXT(GMST_sCondition), pData->m_iCondition, pBase->GetDurability());
        else sprintf(pcText, "%s: %d/%d", SETTING_TEXT(GMST_sCondition), pBase->GetDurability(), pBase->GetDurability());
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        break;

    case OBJECT_TYPE_LOCKPICK:
    case OBJECT_TYPE_PROBE:
    case OBJECT_TYPE_REPAIR_TOOL:
        if (pData) sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sUses), pData->m_iCondition);
        else sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sUses), pBase->GetUses());
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
    case OBJECT_TYPE_APPARATUS:
        sprintf(pcText, "%s: %0.2f", SETTING_TEXT(GMST_sQuality), pBase->GetQuality());
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        break;

    case OBJECT_TYPE_DOOR:
        if (pDestination) {
            pHelp->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sTo), false, false);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pDestination->m_pCell->GetObjectID(), false, false);
            static signed char s_cShowDoorNotes = -1;
            if (s_cShowDoorNotes == -1) {
                s_cShowDoorNotes = GetPrivateProfileIntA("General", "Show Door Notes", 0, ".\\Morrowind.ini");
            }
            if (s_cShowDoorNotes) UI_AddTravelMarkerHelp(pDestination->m_pCell, pHelp);
        }
    case OBJECT_TYPE_CONTAINER:
        if (pLock) {
            if (pLock->m_iLevel) {
                if (pLock->m_iLocked & 1) {
                    sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sLockLevel), pLock->m_iLevel);
                } else {
                    sprintf(pcText, "%s: %s", SETTING_TEXT(GMST_sLockLevel), SETTING_TEXT(GMST_sUnlocked));
                }
                pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            }
            if (pLock->m_pTrap) pHelp->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sTrapped), false, false);
        }
        goto ownership;

    case OBJECT_TYPE_CREATURE:
    case OBJECT_TYPE_NPC:
        goto ownership;
    }

    if (pBase->m_kObjectType.Get() == OBJECT_TYPE_ALCHEMY) {
        sprintf(pcText, "%s: %0.1f", SETTING_TEXT(GMST_sWeight), ((Alchemy*)pBase)->m_fWeight);
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sValue), ((Alchemy*)pBase)->m_usValue);
        pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
    } else {
        if (pBase->GetWeight() > 0.0f) {
            sprintf(pcText, "%s: %0.1f", SETTING_TEXT(GMST_sWeight), pBase->GetWeight());
            if (pBase->m_kObjectType.Get() == OBJECT_TYPE_ARMOR) {
                sprintf(pcExtra, " (%s)", SETTING_TEXT(GMST_sLight + ((Armor*)pBase)->GetWeightClass()));
                strcat(pcText, pcExtra);
            }
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        }
        if (IsSoulGem(pBase) && pData && pData->m_fCharge != -1.0f) {
            sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sValue),
                pBase->GetValue() * ((Creature*)pData->m_iSoul)->m_kData.m_iSoul);
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            goto ownership;
        }
        if (pBase->GetValue() > 0 && pBase->GetWeight() > 0.0f) {
            sprintf(pcText, "%s: %d", SETTING_TEXT(GMST_sValue), pBase->GetValue());
            pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        }
    }

    // How many effects of a potion the player knows depends on the alchemy skill.
    if (pBase->m_kObjectType.Get() == OBJECT_TYPE_ALCHEMY) {
        Alchemy* pPotion = (Alchemy*)pBase;
        float fSkill = g_pWorldController->GetMobilePlayer()->GetSkillValue(SKILL_ALCHEMY);
        int iKnown;
        if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) > fSkill) {
            iKnown = 0;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 2.0f > fSkill) {
            iKnown = 2;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 2.0f <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 3.0f > fSkill) {
            iKnown = 4;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 3.0f <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 4.0f > fSkill) {
            iKnown = 6;
        } else {
            iKnown = 8;
        }

        int i = 0;
        for (Effect* pEffect = pPotion->m_akEffects; i < 8; i++, pEffect++) {
            if (pEffect->m_sEffectID == -1) continue;
            MagicEffect* pMagic = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(pEffect->m_sEffectID);
            Element* pRow = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
            pRow->SetAutoWidth(true);
            pRow->SetAutoHeight(true);
            pRow->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
            if (i < iKnown) {
                if (UI_IconExistsForName((char*)pMagic)) {
                    Element* pIcon = pRow->CreateImage(UI_PROPERTY_NULL, pcText, false);
                    pIcon->SetWidth(16);
                    pIcon->SetHeight(16);
                    pIcon->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(10), 1);
                }

                if (g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_TARGET_SKILL) {
                    int iName = g_aiMagicEffectNameSettings[pEffect->m_sEffectID];
                    if (iName == GMST_sEffectFortifySkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                            SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                    } else if (iName == GMST_sEffectDrainSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                            SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                    } else if (iName == GMST_sEffectDamageSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                            SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                    } else if (iName == GMST_sEffectRestoreSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                            SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                    } else if (iName == GMST_sEffectAbsorbSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                            SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                    }
                } else if (g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_TARGET_ATTRIBUTE) {
                    int iName = g_aiMagicEffectNameSettings[pEffect->m_sEffectID];
                    if (iName == GMST_sEffectDrainAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                            SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                    } else if (iName == GMST_sEffectDamageAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                            SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                    } else if (iName == GMST_sEffectRestoreAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                            SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                    } else if (iName == GMST_sEffectFortifyAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                            SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                    } else if (iName == GMST_sEffectAbsorbAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                            SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                    }
                } else {
                    sprintf(pcText, "%s", SETTING_TEXT(g_aiMagicEffectNameSettings[pEffect->m_sEffectID]));
                }

                if (pMagic->m_iID == EFFECT_FORTIFY_MAGICKA_MULTIPLIER) {
                    float fMin = 0.0f;
                    float fMax = 0.0f;
                    if (pEffect->m_iMagnitudeMin) fMin = pEffect->m_iMagnitudeMin * 0.1f;
                    if (pEffect->m_iMagnitudeMax) fMax = pEffect->m_iMagnitudeMax * 0.1f;
                    if (fMax != 0.0f && !(fMin > fMax ? fMin - fMax < 0.001f : fMax - fMin < 0.001f)) {
                        sprintf(pcText, "%s %.1f%s %s %.1f%s", pcText, fMin, SETTING_TEXT(GMST_sXTimes),
                            SETTING_TEXT(GMST_sTo), fMax, SETTING_TEXT(GMST_sXTimesINT));
                    } else if (fMin != 0.0f) {
                        sprintf(pcText, "%s %.1f%s", pcText, fMin, SETTING_TEXT(GMST_sXTimesINT));
                    }
                } else if (!(g_auiEffectFlags[pMagic->m_iID] & EFFECT_FLAG_NO_MAGNITUDE)) {
                    if (pEffect->m_iMagnitudeMax && pEffect->m_iMagnitudeMin != pEffect->m_iMagnitudeMax) {
                        sprintf(pcText, "%s %d %s %d", pcText, pEffect->m_iMagnitudeMin,
                            SETTING_TEXT(GMST_sTo), pEffect->m_iMagnitudeMax);
                    } else if (pEffect->m_iMagnitudeMin) {
                        sprintf(pcText, "%s %d", pcText, pEffect->m_iMagnitudeMin);
                    }
                    switch (pMagic->m_iID) {
                    case EFFECT_WEAKNESS_TO_FIRE:
                    case EFFECT_WEAKNESS_TO_FROST:
                    case EFFECT_WEAKNESS_TO_SHOCK:
                    case EFFECT_WEAKNESS_TO_MAGICKA:
                    case EFFECT_WEAKNESS_TO_COMMON_DISEASE:
                    case EFFECT_WEAKNESS_TO_BLIGHT_DISEASE:
                    case EFFECT_WEAKNESS_TO_CORPRUS:
                    case EFFECT_WEAKNESS_TO_POISON:
                    case EFFECT_WEAKNESS_TO_NORMAL_WEAPONS:
                    case EFFECT_CHAMELEON:
                    case EFFECT_BLIND:
                    case EFFECT_DISPEL:
                    case EFFECT_REFLECT:
                    case EFFECT_RESIST_FIRE:
                    case EFFECT_RESIST_FROST:
                    case EFFECT_RESIST_SHOCK:
                    case EFFECT_RESIST_MAGICKA:
                    case EFFECT_RESIST_COMMON_DISEASE:
                    case EFFECT_RESIST_BLIGHT_DISEASE:
                    case EFFECT_RESIST_CORPRUS:
                    case EFFECT_RESIST_POISON:
                    case EFFECT_RESIST_NORMAL_WEAPONS:
                    case EFFECT_RESIST_PARALYSIS:
                        sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spercent));
                        break;
                    case EFFECT_TELEKINESIS:
                    case EFFECT_DETECT_ANIMAL:
                    case EFFECT_DETECT_ENCHANTMENT:
                    case EFFECT_DETECT_KEY:
                        if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sfootarea));
                        else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sfeet));
                        break;
                    case EFFECT_COMMAND_CREATURE:
                    case EFFECT_COMMAND_HUMANOID:
                        if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sLevel));
                        else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sLevels));
                        break;
                    default:
                        if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spoint));
                        else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spoints));
                        break;
                    }
                }

                if (!(g_auiEffectFlags[pMagic->m_iID] & EFFECT_FLAG_NO_DURATION) && pEffect->m_iDuration && pEffect->m_iDuration > 1)
                    sprintf(pcText, "%s %s %d %s", pcText, SETTING_TEXT(GMST_sfor), pEffect->m_iDuration, SETTING_TEXT(GMST_sseconds));
                if (pEffect->m_iRadius)
                    sprintf(pcText, "%s %s %d %s", pcText, SETTING_TEXT(GMST_sin), pEffect->m_iRadius, SETTING_TEXT(GMST_sfootarea));
                pRow->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            } else {
                pRow->CreateLabel(UI_PROPERTY_NULL, "?", false, false);
            }
        }
    }

    // An ingredient shows one effect for every step of the skill.
    if (pBase->m_kObjectType.Get() == OBJECT_TYPE_INGREDIENT) {
        Ingredient* pIngredient = (Ingredient*)pBase;
        float fSkill = g_pWorldController->GetMobilePlayer()->GetSkillValue(SKILL_ALCHEMY);
        int iKnown;
        if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) > fSkill) {
            iKnown = 0;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 2.0f > fSkill) {
            iKnown = 1;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 2.0f <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 3.0f > fSkill) {
            iKnown = 2;
        } else if (g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 3.0f <= fSkill &&
                   g_pWorldController->GetFloatGameSetting(GMST_fWortChanceValue) * 4.0f > fSkill) {
            iKnown = 3;
        } else {
            iKnown = 4;
        }

        for (int i = 0; i < 4; i++) {
            int& iEffect = pIngredient->m_aiEffects[i];
            if (iEffect == -1) continue;
            MagicEffect* pMagic = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(iEffect);
            Element* pRow = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
            pRow->SetAutoWidth(true);
            pRow->SetAutoHeight(true);
            pRow->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
            if (i < iKnown) {
                if (UI_IconExistsForName((char*)pMagic)) {
                    Element* pIcon = pRow->CreateImage(UI_PROPERTY_NULL, pcText, false);
                    pIcon->SetWidth(16);
                    pIcon->SetHeight(16);
                    pIcon->SetProperty(UI_PROPERTY_BORDER_RIGHT, IntegerValue(10), 1);
                }

                if (g_auiEffectFlags[iEffect] & EFFECT_FLAG_TARGET_SKILL) {
                    int iName = g_aiMagicEffectNameSettings[iEffect];
                    if (iName == GMST_sEffectFortifySkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                            SETTING_TEXT(g_aiSkillNameSettings[pIngredient->m_aiEffectSkillIDs[i]]));
                    } else if (iName == GMST_sEffectDrainSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                            SETTING_TEXT(g_aiSkillNameSettings[pIngredient->m_aiEffectSkillIDs[i]]));
                    } else if (iName == GMST_sEffectDamageSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                            SETTING_TEXT(g_aiSkillNameSettings[pIngredient->m_aiEffectSkillIDs[i]]));
                    } else if (iName == GMST_sEffectRestoreSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                            SETTING_TEXT(g_aiSkillNameSettings[pIngredient->m_aiEffectSkillIDs[i]]));
                    } else if (iName == GMST_sEffectAbsorbSkill) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                            SETTING_TEXT(g_aiSkillNameSettings[pIngredient->m_aiEffectSkillIDs[i]]));
                    }
                } else if (g_auiEffectFlags[iEffect] & EFFECT_FLAG_TARGET_ATTRIBUTE) {
                    int iName = g_aiMagicEffectNameSettings[iEffect];
                    if (iName == GMST_sEffectDrainAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                            SETTING_TEXT(g_aiAttributeNameSettings[pIngredient->m_aiEffectAttributeIDs[i]]));
                    } else if (iName == GMST_sEffectDamageAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                            SETTING_TEXT(g_aiAttributeNameSettings[pIngredient->m_aiEffectAttributeIDs[i]]));
                    } else if (iName == GMST_sEffectRestoreAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                            SETTING_TEXT(g_aiAttributeNameSettings[pIngredient->m_aiEffectAttributeIDs[i]]));
                    } else if (iName == GMST_sEffectFortifyAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                            SETTING_TEXT(g_aiAttributeNameSettings[pIngredient->m_aiEffectAttributeIDs[i]]));
                    } else if (iName == GMST_sEffectAbsorbAttribute) {
                        sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                            SETTING_TEXT(g_aiAttributeNameSettings[pIngredient->m_aiEffectAttributeIDs[i]]));
                    }
                } else {
                    sprintf(pcText, "%s", SETTING_TEXT(g_aiMagicEffectNameSettings[iEffect]));
                }
                pRow->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            } else {
                pRow->CreateLabel(UI_PROPERTY_NULL, "?", false, false);
            }
        }
    }

    if (Enchantment* pEnchantment = pBase->GetEnchantment()) {
        pHelp->CreateLabel(UI_PROPERTY_NULL,
            SETTING_TEXT(g_aiItemCastTypeSettings[(signed char)pEnchantment->m_ucCastType]), false, false);
        Element* pList = pHelp->CreateBlock(UI_PROPERTY_NULL, false);
        pList->SetProperty(UI_PROPERTY_JUSTIFY, IntegerValue(UI_PROPERTY_LEFT), 0x10);
        pList->SetAutoWidth(true);
        pList->SetAutoHeight(true);
        pList->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
        pList->SetProperty(UI_PROPERTY_BORDER, IntegerValue(6), 1);

        Effect* pEffect = pEnchantment->m_akEffects;
        for (int i = 8; i; i--, pEffect++) {
            if (pEffect->m_sEffectID == -1) continue;
            MagicEffect* pMagic = g_pDataHandler->GetNonDynamicData()->GetMagicEffect(pEffect->m_sEffectID);
            Element* pRow = pList->CreateBlock(UI_PROPERTY_NULL, false);
            SetFixedWidth(pRow, 432);
            pRow->SetWidth(432);
            pRow->SetAutoHeight(true);
            pRow->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_LEFT_TO_RIGHT), 0x10);

            if (UI_IconExistsForName((char*)pMagic)) {
                Element* pIconBlock = pRow->CreateBlock(UI_PROPERTY_NULL, false);
                SetFixedWidth(pIconBlock, 20);
                pIconBlock->SetWidth(20);
                pIconBlock->m_iBorderRight = 10;
                pIconBlock->SetAutoHeight(true);
                Element* pIcon = pIconBlock->CreateImage(UI_RegisterID("image"), pcText, false);
                pIcon->SetWidth(16);
                pIcon->SetHeight(16);
            }

            if (g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_TARGET_SKILL) {
                int iName = g_aiMagicEffectNameSettings[pEffect->m_sEffectID];
                if (iName == GMST_sEffectFortifySkill) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                        SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                } else if (iName == GMST_sEffectDrainSkill) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                        SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                } else if (iName == GMST_sEffectDamageSkill) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                        SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                } else if (iName == GMST_sEffectRestoreSkill) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                        SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                } else if (iName == GMST_sEffectAbsorbSkill) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                        SETTING_TEXT(g_aiSkillNameSettings[pEffect->m_cSkillID]));
                }
            } else if (g_auiEffectFlags[pEffect->m_sEffectID] & EFFECT_FLAG_TARGET_ATTRIBUTE) {
                int iName = g_aiMagicEffectNameSettings[pEffect->m_sEffectID];
                if (iName == GMST_sEffectDrainAttribute) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDrain),
                        SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                } else if (iName == GMST_sEffectDamageAttribute) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sDamage),
                        SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                } else if (iName == GMST_sEffectRestoreAttribute) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sRestore),
                        SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                } else if (iName == GMST_sEffectFortifyAttribute) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sFortify),
                        SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                } else if (iName == GMST_sEffectAbsorbAttribute) {
                    sprintf(pcText, "%s %s", SETTING_TEXT(GMST_sAbsorb),
                        SETTING_TEXT(g_aiAttributeNameSettings[pEffect->m_cAttributeID]));
                }
            } else {
                sprintf(pcText, "%s", SETTING_TEXT(g_aiMagicEffectNameSettings[pEffect->m_sEffectID]));
            }

            if (pMagic->m_iID == EFFECT_FORTIFY_MAGICKA_MULTIPLIER) {
                float fMin = 0.0f;
                float fMax = 0.0f;
                if (pEffect->m_iMagnitudeMin) fMin = pEffect->m_iMagnitudeMin * 0.1f;
                if (pEffect->m_iMagnitudeMax) fMax = pEffect->m_iMagnitudeMax * 0.1f;
                if (fMax != 0.0f && !(fMin > fMax ? fMin - fMax < 0.001f : fMax - fMin < 0.001f)) {
                    sprintf(pcText, "%s %.1f%s %s %.1f%s", pcText, fMin, SETTING_TEXT(GMST_sXTimes),
                        SETTING_TEXT(GMST_sTo), fMax, SETTING_TEXT(GMST_sXTimesINT));
                } else if (fMin != 0.0f) {
                    sprintf(pcText, "%s %.1f%s", pcText, fMin, SETTING_TEXT(GMST_sXTimesINT));
                }
            } else if (!(g_auiEffectFlags[pMagic->m_iID] & EFFECT_FLAG_NO_MAGNITUDE)) {
                if (pEffect->m_iMagnitudeMax && pEffect->m_iMagnitudeMin != pEffect->m_iMagnitudeMax) {
                    sprintf(pcText, "%s %d %s %d", pcText, pEffect->m_iMagnitudeMin,
                        SETTING_TEXT(GMST_sTo), pEffect->m_iMagnitudeMax);
                } else if (pEffect->m_iMagnitudeMin) {
                    sprintf(pcText, "%s %d", pcText, pEffect->m_iMagnitudeMin);
                }
                switch (pMagic->m_iID) {
                case EFFECT_WEAKNESS_TO_FIRE:
                case EFFECT_WEAKNESS_TO_FROST:
                case EFFECT_WEAKNESS_TO_SHOCK:
                case EFFECT_WEAKNESS_TO_MAGICKA:
                case EFFECT_WEAKNESS_TO_COMMON_DISEASE:
                case EFFECT_WEAKNESS_TO_BLIGHT_DISEASE:
                case EFFECT_WEAKNESS_TO_CORPRUS:
                case EFFECT_WEAKNESS_TO_POISON:
                case EFFECT_WEAKNESS_TO_NORMAL_WEAPONS:
                case EFFECT_CHAMELEON:
                case EFFECT_BLIND:
                case EFFECT_DISPEL:
                case EFFECT_REFLECT:
                case EFFECT_RESIST_FIRE:
                case EFFECT_RESIST_FROST:
                case EFFECT_RESIST_SHOCK:
                case EFFECT_RESIST_MAGICKA:
                case EFFECT_RESIST_COMMON_DISEASE:
                case EFFECT_RESIST_BLIGHT_DISEASE:
                case EFFECT_RESIST_CORPRUS:
                case EFFECT_RESIST_POISON:
                case EFFECT_RESIST_NORMAL_WEAPONS:
                case EFFECT_RESIST_PARALYSIS:
                    sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spercent));
                    break;
                case EFFECT_TELEKINESIS:
                case EFFECT_DETECT_ANIMAL:
                case EFFECT_DETECT_ENCHANTMENT:
                case EFFECT_DETECT_KEY:
                    if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sfootarea));
                    else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sfeet));
                    break;
                case EFFECT_COMMAND_CREATURE:
                case EFFECT_COMMAND_HUMANOID:
                    if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sLevel));
                    else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_sLevels));
                    break;
                default:
                    if (pEffect->m_iMagnitudeMax == 1) sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spoint));
                    else sprintf(pcText, "%s %s", pcText, SETTING_TEXT(GMST_spoints));
                    break;
                }
            }

            if (!(g_auiEffectFlags[pMagic->m_iID] & EFFECT_FLAG_NO_DURATION) && pEffect->m_iDuration && pEffect->m_iDuration > 1)
                sprintf(pcText, "%s %s %d %s", pcText, SETTING_TEXT(GMST_sfor), pEffect->m_iDuration, SETTING_TEXT(GMST_sseconds));
            if (pEffect->m_iRadius)
                sprintf(pcText, "%s %s %d %s", pcText, SETTING_TEXT(GMST_sin), pEffect->m_iRadius, SETTING_TEXT(GMST_sfootarea));
            if (pEnchantment->m_ucCastType != ENCHANTMENT_CAST_ON_STRIKE)
                sprintf(pcText, "%s %s %s", pcText, SETTING_TEXT(GMST_sonword), SETTING_TEXT(g_aiEffectRangeNameSettings[pEffect->m_cRangeType]));

            Element* pText = pRow->CreateBlock(UI_PROPERTY_NULL, false);
            SetFixedWidth(pText, 402);
            pText->SetWidth(402);
            pText->SetAutoHeight(true);
            pText->m_iBorderTop = 2;
            pText->SetProperty(UI_PROPERTY_FLOW, IntegerValue(UI_PROPERTY_TOP_TO_BOTTOM), 0x10);
            pText->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
        }

        if (pEnchantment->m_ucCastType != ENCHANTMENT_CAST_ONCE) {
            Element* pCharge = pList->CreateBlock(UI_PROPERTY_NULL, false);
            pCharge->m_fWidthProportional = 1.0f;
            pCharge->SetAutoWidth(true);
            pCharge->SetAutoHeight(true);
            pCharge->SetProperty(UI_PROPERTY_BORDER, IntegerValue(0), 1);
            pCharge->m_iBorderTop = 4;
            pCharge->SetProperty(UI_PROPERTY_ALIGN_X, FloatValue(0.5f), 2);
            if (pEnchantment->m_ucCastType != ENCHANTMENT_CAST_CONSTANT) {
                pCharge->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sCharges), false, false)->m_iBorderRight = 8;
                Element* pBar = pCharge->CreateWidget(g_idPartHelpMenu_fillbar, UI_CreatePartFillbar, false);
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, FloatValue(pEnchantment->m_usMaxCharge), 2);
                if (pData) pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(pData->m_fCharge), 2);
                else pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, FloatValue(pEnchantment->m_usMaxCharge), 2);
            }
        }
    }

ownership:
    if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_FULL_HELP) {
        pcText[0] = 0;
        pcExtra[0] = 0;
        if (pObject->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE) {
            IteratedList* pOwners = pObject->GetStolenList();
            for (IteratedList::Node* pNode = pOwners->GetFirst(); pNode; pNode = pOwners->GetNext()) {
                BaseObject* pOwner = (BaseObject*)pNode->m_pData;
                switch (pOwner->m_kObjectType.Get()) {
                case OBJECT_TYPE_NPC:
                    sprintf(pcText, "Owner %s", pOwner->GetObjectID());
                    break;
                case OBJECT_TYPE_FACTION:
                    sprintf(pcText, "Owner Faction %s", pOwner->GetObjectID());
                    break;
                }
                if (pcText[0]) pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
                if (pcExtra[0]) pHelp->CreateLabel(UI_PROPERTY_NULL, pcExtra, false, false);
            }
        }

        if (pData) {
            if (pData->m_pOwner) {
                pcText[0] = 0;
                pcExtra[0] = 0;
                switch (((BaseObject*)pData->m_pOwner)->m_kObjectType.Get()) {
                case OBJECT_TYPE_NPC:
                    sprintf(pcText, "Owner %s", ((BaseObject*)pData->m_pOwner)->GetObjectID());
                    if (pData->m_pRequirement) sprintf(pcExtra, "Global %s", ((BaseObject*)pData->m_pRequirement)->GetObjectID());
                    break;
                case OBJECT_TYPE_FACTION:
                    sprintf(pcText, "Owner Faction %s", ((BaseObject*)pData->m_pOwner)->GetObjectID());
                    if ((int)pData->m_pRequirement >= 0 && (int)pData->m_pRequirement < 10) {
                        sprintf(pcExtra, "Rank %s", ((Faction*)pData->m_pOwner)->m_aacRankNames[(int)pData->m_pRequirement]);
                    }
                    break;
                }
                if (pcText[0]) pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
                if (pcExtra[0]) pHelp->CreateLabel(UI_PROPERTY_NULL, pcExtra, false, false);
            }
            if (pData->m_pScript) {
                sprintf(pcText, "Script %s", ((BaseObject*)pData->m_pScript)->GetObjectID());
                pHelp->CreateLabel(UI_PROPERTY_NULL, pcText, false, false);
            }
        }
    }

    if (pHelp->m_vChildren.begin() == pHelp->m_vChildren.end()) {
        UI_RequestClearHelpMenu();
    } else if (g_pWorldController->m_bFlagMenuMode) {
        Element* pShown = UI_FindHelpLayerElement(UI_ID_HELP_MENU);
        if (pShown) {
            pShown->SetVisible(true);
            pShown->SetProperty((Property)(unsigned short)g_idPartHelpMenu_lifespan, IntegerValue(0), 1);
        }
    }
}
