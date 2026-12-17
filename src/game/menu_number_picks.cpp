// Menu handlers that read a number property from the clicked element and pass
// it on.
#include <game/ui.h>

extern UI_ID g_idMenuServiceTraining_ListNumber;    // 0x007d6258
extern UI_ID g_idMenuSkills_skillnumber;            // 0x007d6618
extern UI_ID g_idMenuSpecialization_Number;         // 0x007d67f0
extern UI_ID g_idMenuStatReview_message;            // 0x007d705e
extern UI_ID g_idMenuAttributes_Attributes;         // 0x007d23ba

void BuildSkillTooltip(int iValue);
void UI_ShowSkillHelp(int iValue);
void UI_ShowSpecializationHelp(int iValue);

bool UI_ServiceTrainingPick(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuServiceTraining_ListNumber;
    int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
    BuildSkillTooltip(iValue);
    UI_ExpireHelpMenu();
    return true;
}

bool UI_SkillsMenuPick(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuSkills_skillnumber;
    int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
    BuildSkillTooltip(iValue);
    UI_ExpireHelpMenu();
    return true;
}

bool UI_SpecializationPick(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kKey = *(PropertyKey*)&g_idMenuSpecialization_Number;
    int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSpecializationHelp(iValue);
    return true;
}

bool UI_StatReviewMessagePick(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kKey;
    kKey.m_id = g_idMenuStatReview_message;
    int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
    BuildSkillTooltip(iValue);
    return true;
}

bool UI_AttributesPick(int iA, int iB, int iC, int iD, Element* pElement) {
    PropertyKey kKey;
    kKey.m_id = g_idMenuAttributes_Attributes;
    int iValue = pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
    UI_ShowSkillHelp(iValue);
    UI_ExpireHelpMenu();
    return true;
}

