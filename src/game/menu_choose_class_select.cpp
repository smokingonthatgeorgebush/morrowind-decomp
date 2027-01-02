// Selecting a class in the class list: shows its picture, specialization, attributes
// and skills, and gives the class to the player.
#include <stdio.h>
#include <string.h>
#include <game/class.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuChooseClass;                           // 0x007d2b58
extern UI_ID g_idMenuChooseClass_Class;                     // 0x007d2c4c
extern UI_ID g_idMenuChooseClass_Favorite;                  // 0x007d2b48
extern UI_ID g_idMenuChooseClass_FavoriteText;              // 0x007d2b6e
extern UI_ID g_idMenuChooseClass_Major;                     // 0x007d2bd4
extern UI_ID g_idMenuChooseClass_MajorText;                 // 0x007d2b9c
extern UI_ID g_idMenuChooseClass_Minor;                     // 0x007d2c04
extern UI_ID g_idMenuChooseClass_MinorText;                 // 0x007d2bc8
extern UI_ID g_idMenuChooseClass_SelectedText;              // 0x007d2c38
extern UI_ID g_idMenuChooseClass_Special;                   // 0x007d2bd0
extern UI_ID g_idMenuChooseClass_SpecialText;               // 0x007d2c3a
extern UI_ID g_idMenuChooseClass_description;               // 0x007d2b5a

void UI_SetPartSelectState1(Element* pElement, bool bUpdate);     // 0x0064caa0
void UI_SetPartSelectState4(Element* pElement, bool bUpdate);     // 0x0064cb20
void UpdateTextSelectColorForState(Element* pElement, Property eProperty, int iA, int iB, Element* pSource);   // 0x0064cb60
bool UI_ToggleYesNo(Element* pElement, int iEvent, int iA, int iB, Element* pSource);           // 0x005bae40
bool UI_ChooseClassSpecialA(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x005afba0
bool UI_ChooseClassFavorite(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x005afbd0
bool UI_ChooseClassSpecialB(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x005afc00

enum {
    GMST_sSpecializationCombat = 0x0D,   // and the two after it
    GMST_sChooseClassMenu1 = 0x1F3,
    GMST_sChooseClassMenu2 = 0x1F4,
    GMST_sChooseClassMenu3 = 0x1F5,
    GMST_sChooseClassMenu4 = 0x1F6
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline void SetInteger(Element* pElement, Property eProperty, int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    pElement->SetProperty(eProperty, kValue, 1);
}

static inline void SetState(Element* pElement, Property eProperty, Property eValue) {
    PropertyValue kValue;
    kValue.m_iInteger = eValue;
    pElement->SetProperty(eProperty, kValue, 0x10);
}

static inline PropertyKey KeyOf(UI_ID& id) {
    PropertyKey kKey = *(PropertyKey*)&id;
    return kKey;
}

bool UI_ChooseClassSelect(Element* pElement, int iEvent, int iA, int iB, Element* pSource) {   // 0x005aef40
    Element* pMenu = UI_FindMenu(g_idMenuChooseClass);
    if (!pMenu || !pSource) return true;
    pMenu->TimingUpdate();
    Element* pSelected = (Element*)pMenu->GetProperty(KeyOf(g_idMenuChooseClass_SelectedText), 8, 0, 0).m_pPointer;
    if (pSelected) {
        UI_SetPartSelectState1(pSelected, false);
        UpdateTextSelectColorForState(pSelected, UI_PROPERTY_IDLE, 0, 0, pSelected);
    }
    UI_SetPartSelectState4(pSource, false);
    UpdateTextSelectColorForState(pSource, (Property)0, 0, 0, pSource);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuChooseClass_SelectedText, (int)pSource, 8);
    Class* pClass = (Class*)pSource->GetProperty(KeyOf(g_idMenuChooseClass_Class), 8, 0, 0).m_pPointer;

    Element* pDescription = pMenu->Get58((unsigned short)g_idMenuChooseClass_description);
    pDescription->m_iPaddingAllSides = 4;
    pDescription->DestroyChildren();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, "%s\\levelup\\", "Textures");
    const char* pcID = pClass->m_szID;
    const char* pcPicture;   // the warrior's for a class without its own
    if (!strcmp(pcID, "Acrobat")) pcPicture = "acrobat.bmp";
    else if (!strcmp(pcID, "Agent")) pcPicture = "agent.bmp";
    else if (!strcmp(pcID, "Archer")) pcPicture = "archer.bmp";
    else if (!strcmp(pcID, "Assassin")) pcPicture = "assassin.bmp";
    else if (!strcmp(pcID, "Barbarian")) pcPicture = "barbarian.bmp";
    else if (!strcmp(pcID, "Bard")) pcPicture = "bard.bmp";
    else if (!strcmp(pcID, "Battlemage")) pcPicture = "battlemage.bmp";
    else if (!strcmp(pcID, "Crusader")) pcPicture = "crusader.bmp";
    else if (!strcmp(pcID, "Healer")) pcPicture = "healer.bmp";
    else if (!strcmp(pcID, "Knight")) pcPicture = "knight.bmp";
    else if (!strcmp(pcID, "Mage")) pcPicture = "mage.bmp";
    else if (!strcmp(pcID, "Monk")) pcPicture = "monk.bmp";
    else if (!strcmp(pcID, "Nightblade")) pcPicture = "nightblade.bmp";
    else if (!strcmp(pcID, "Pilgrim")) pcPicture = "pilgrim.bmp";
    else if (!strcmp(pcID, "Rogue")) pcPicture = "rogue.bmp";
    else if (!strcmp(pcID, "Scout")) pcPicture = "scout.bmp";
    else if (!strcmp(pcID, "Sorcerer")) pcPicture = "sorcerer.bmp";
    else if (!strcmp(pcID, "Spellsword")) pcPicture = "spellsword.bmp";
    else if (!strcmp(pcID, "Thief")) pcPicture = "thief.bmp";
    else if (!strcmp(pcID, "Warrior")) pcPicture = "warrior.bmp";
    else if (!strcmp(pcID, "Witchhunter")) pcPicture = "witchhunter.bmp";
    else pcPicture = "warrior.bmp";
    strcat(pcBuffer, pcPicture);
    Element* pPicture = pDescription->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
    SetInteger(pPicture, UI_PROPERTY_WIDTH, 256);
    SetInteger(pPicture, UI_PROPERTY_HEIGHT, 128);
    SetState(pPicture, UI_PROPERTY_SCALE, UI_PROPERTY_TRUE);

    Element* pList = pMenu->Get58((unsigned short)g_idMenuChooseClass_Favorite);
    pList->DestroyChildren();
    Element* pLabel = pList->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu1), false, false);
    pLabel->SetText(SETTING_TEXT(GMST_sChooseClassMenu1));
    pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ToggleYesNo, 0x20);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    sprintf(pcBuffer, "%s", SETTING_TEXT(GMST_sSpecializationCombat + pClass->m_iSpecialization));
    pLabel = pList->CreateLabel(g_idMenuChooseClass_SpecialText, pcBuffer, false, false);
    pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ChooseClassSpecialB, 0x20);
    SetInteger(pLabel, (Property)(unsigned short)g_idMenuChooseClass_Special, pClass->m_iSpecialization);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuChooseClass_SpecialText, (int)pLabel, 8);

    pLabel = pList->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu2), false, false);
    pLabel->SetText(SETTING_TEXT(GMST_sChooseClassMenu2));
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ToggleYesNo, 0x20);
    pLabel->m_iBorderTop = 5;
    sprintf(pcBuffer, SETTING_TEXT(GMST_sAttributeStrength + pClass->m_aiAttributes[0]));
    pLabel = pList->CreateLabel(g_idMenuChooseClass_FavoriteText, pcBuffer, false, false);
    SetInteger(pLabel, (Property)(unsigned short)g_idMenuChooseClass_Favorite, pClass->m_aiAttributes[0]);
    pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ChooseClassFavorite, 0x20);
    sprintf(pcBuffer, SETTING_TEXT(GMST_sAttributeStrength + pClass->m_aiAttributes[1]));
    pMenu->SetProperty((Property)(unsigned short)g_idMenuChooseClass_FavoriteText, (int)pLabel, 8);
    pLabel = pList->CreateLabel(UI_PROPERTY_NULL, pcBuffer, false, false);
    pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ChooseClassFavorite, 0x20);
    SetInteger(pLabel, (Property)(unsigned short)g_idMenuChooseClass_Favorite, pClass->m_aiAttributes[1]);

    pList = pMenu->Get58((unsigned short)g_idMenuChooseClass_Major);
    pList->DestroyChildren();
    pLabel = pList->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu3), false, false);
    pLabel->SetText(SETTING_TEXT(GMST_sChooseClassMenu3));
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    // A minor and a major skill in turn.
    int* piSkills = pClass->m_aiSkills;
    int i;
    for (i = 0; i < 5; i++) {
        sprintf(pcBuffer, SETTING_TEXT(GMST_sSkillBlock + piSkills[i * 2 + 1]));
        pLabel = pList->CreateLabel(g_idMenuChooseClass_MajorText, pcBuffer, false, false);
        SetInteger(pLabel, UI_PROPERTY_BORDER, 0);
        SetInteger(pLabel, (Property)(unsigned short)g_idMenuChooseClass_Special, piSkills[i * 2 + 1]);
        pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ChooseClassSpecialA, 0x20);
    }

    pList = pMenu->Get58((unsigned short)g_idMenuChooseClass_Minor);
    pList->DestroyChildren();
    pLabel = pList->CreateLabel(UI_PROPERTY_NULL, SETTING_TEXT(GMST_sChooseClassMenu4), false, false);
    pLabel->SetPaletteColour(UI_PROPERTY_HEADER_COLOR);
    for (i = 0; i < 5; i++) {
        sprintf(pcBuffer, SETTING_TEXT(GMST_sSkillBlock + piSkills[i * 2]));
        pLabel = pList->CreateLabel(g_idMenuChooseClass_MinorText, pcBuffer, false, false);
        SetInteger(pLabel, (Property)(unsigned short)g_idMenuChooseClass_Special, piSkills[i * 2]);
        pLabel->SetProperty(UI_PROPERTY_HELP, (int)UI_ChooseClassSpecialA, 0x20);
    }

    ((NPCInstance*)g_pWorldController->GetMobilePlayer()->GetNPCInstance())->m_pNPC->SetClassID(pcID);
    pMenu->PerformLayout(1);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    return true;
}
