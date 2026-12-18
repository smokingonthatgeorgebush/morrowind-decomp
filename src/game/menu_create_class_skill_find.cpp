// Finding the class creation menu's slot that already holds a skill.
// Function names are working names.
#include <game/ui.h>

extern UI_ID g_idMenuCreateClass;                   // 0x007d3288
extern UI_ID g_idMenuCreateClass_skill;             // 0x007d31a6
extern UI_ID g_idMenuCreateClass_MajorSkillOne;   // 0x007d328a
extern UI_ID g_idMenuCreateClass_MajorSkillTwo;   // 0x007d3198
extern UI_ID g_idMenuCreateClass_MajorSkillThree;   // 0x007d328c
extern UI_ID g_idMenuCreateClass_MajorSkillFour;   // 0x007d3220
extern UI_ID g_idMenuCreateClass_MajorSkillFive;   // 0x007d31a4
extern UI_ID g_idMenuCreateClass_MinorSkillOne;   // 0x007d3260
extern UI_ID g_idMenuCreateClass_MinorSkillTwo;   // 0x007d3222
extern UI_ID g_idMenuCreateClass_MinorSkillThree;   // 0x007d32a6
extern UI_ID g_idMenuCreateClass_MinorSkillFour;   // 0x007d31f0
extern UI_ID g_idMenuCreateClass_MinorSkillFive;   // 0x007d327c

static inline int GetSkill(Element* pElement) {
    PropertyKey kKey;
    kKey.m_id = g_idMenuCreateClass_skill;
    return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

Element* __cdecl UI_FindMajorSkillSlot(int iSkill) {   // 0x005bac80
    Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
    if (pMenu) {
        PropertyKey kOne;
        kOne.m_id = g_idMenuCreateClass_MajorSkillOne;
        Element* pOne = (Element*)pMenu->GetProperty(kOne, 8, 0, 0).m_pPointer;
        if (pOne && GetSkill(pOne) == iSkill) return pOne;
        PropertyKey kTwo = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillTwo;
        Element* pTwo = (Element*)pMenu->GetProperty(kTwo, 8, 0, 0).m_pPointer;
        if (pTwo && GetSkill(pTwo) == iSkill) return pTwo;
        PropertyKey kThree = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillThree;
        Element* pThree = (Element*)pMenu->GetProperty(kThree, 8, 0, 0).m_pPointer;
        if (pThree && GetSkill(pThree) == iSkill) return pThree;
        PropertyKey kFour = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillFour;
        Element* pFour = (Element*)pMenu->GetProperty(kFour, 8, 0, 0).m_pPointer;
        if (pFour && GetSkill(pFour) == iSkill) return pFour;
        PropertyKey kFive = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillFive;
        Element* pFive = (Element*)pMenu->GetProperty(kFive, 8, 0, 0).m_pPointer;
        if (pFive && GetSkill(pFive) == iSkill) return pFive;
    }
    return 0;
}

Element* __cdecl UI_FindMinorSkillSlot(int iSkill) {   // 0x005baac0
    Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
    if (pMenu) {
        PropertyKey kOne = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillOne;
        Element* pOne = (Element*)pMenu->GetProperty(kOne, 8, 0, 0).m_pPointer;
        if (pOne && GetSkill(pOne) == iSkill) return pOne;
        PropertyKey kTwo;
        kTwo.m_id = g_idMenuCreateClass_MinorSkillTwo;
        Element* pTwo = (Element*)pMenu->GetProperty(kTwo, 8, 0, 0).m_pPointer;
        if (pTwo && GetSkill(pTwo) == iSkill) return pTwo;
        PropertyKey kThree;
        kThree.m_id = g_idMenuCreateClass_MinorSkillThree;
        Element* pThree = (Element*)pMenu->GetProperty(kThree, 8, 0, 0).m_pPointer;
        if (pThree && GetSkill(pThree) == iSkill) return pThree;
        PropertyKey kFour = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillFour;
        Element* pFour = (Element*)pMenu->GetProperty(kFour, 8, 0, 0).m_pPointer;
        if (pFour && GetSkill(pFour) == iSkill) return pFour;
        PropertyKey kFive = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillFive;
        Element* pFive = (Element*)pMenu->GetProperty(kFive, 8, 0, 0).m_pPointer;
        if (pFive && GetSkill(pFive) == iSkill) return pFive;
    }
    return 0;
}

int __cdecl UI_CountSkillSlots(int iSkill) {   // 0x005ba7b0
    Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
    int iCount = 0;
    if (pMenu) {
        PropertyKey kMajorOne;
        kMajorOne.m_id = g_idMenuCreateClass_MajorSkillOne;
        Element* pOne = (Element*)pMenu->GetProperty(kMajorOne, 8, 0, 0).m_pPointer;
        if (pOne && GetSkill(pOne) == iSkill) iCount++;
        PropertyKey kMajorTwo = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillTwo;
        Element* pTwo = (Element*)pMenu->GetProperty(kMajorTwo, 8, 0, 0).m_pPointer;
        if (pTwo && GetSkill(pTwo) == iSkill) iCount++;
        PropertyKey kMajorThree = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillThree;
        Element* pThree = (Element*)pMenu->GetProperty(kMajorThree, 8, 0, 0).m_pPointer;
        if (pThree && GetSkill(pThree) == iSkill) iCount++;
        PropertyKey kMajorFour = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillFour;
        Element* pFour = (Element*)pMenu->GetProperty(kMajorFour, 8, 0, 0).m_pPointer;
        if (pFour && GetSkill(pFour) == iSkill) iCount++;
        PropertyKey kMajorFive = *(PropertyKey*)&g_idMenuCreateClass_MajorSkillFive;
        Element* pFive = (Element*)pMenu->GetProperty(kMajorFive, 8, 0, 0).m_pPointer;
        if (pFive && GetSkill(pFive) == iSkill) iCount++;
        PropertyKey kMinorOne = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillOne;
        Element* pMinorOne = (Element*)pMenu->GetProperty(kMinorOne, 8, 0, 0).m_pPointer;
        if (pMinorOne && GetSkill(pMinorOne) == iSkill) iCount++;
        PropertyKey kMinorTwo;
        kMinorTwo.m_id = g_idMenuCreateClass_MinorSkillTwo;
        Element* pMinorTwo = (Element*)pMenu->GetProperty(kMinorTwo, 8, 0, 0).m_pPointer;
        if (pMinorTwo && GetSkill(pMinorTwo) == iSkill) iCount++;
        PropertyKey kMinorThree;
        kMinorThree.m_id = g_idMenuCreateClass_MinorSkillThree;
        Element* pMinorThree = (Element*)pMenu->GetProperty(kMinorThree, 8, 0, 0).m_pPointer;
        if (pMinorThree && GetSkill(pMinorThree) == iSkill) iCount++;
        PropertyKey kMinorFour = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillFour;
        Element* pMinorFour = (Element*)pMenu->GetProperty(kMinorFour, 8, 0, 0).m_pPointer;
        if (pMinorFour && GetSkill(pMinorFour) == iSkill) iCount++;
        PropertyKey kMinorFive = *(PropertyKey*)&g_idMenuCreateClass_MinorSkillFive;
        Element* pMinorFive = (Element*)pMenu->GetProperty(kMinorFive, 8, 0, 0).m_pPointer;
        if (pMinorFive && GetSkill(pMinorFive) == iSkill) iCount++;
    }
    return iCount;
}
