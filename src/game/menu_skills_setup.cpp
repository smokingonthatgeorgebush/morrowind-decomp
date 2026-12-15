// Skills menu setup.
#include <game/ui.h>

extern UI_ID g_idMenuSkills;                    // 0x007d65bc
extern UI_ID g_idMenuSkills_Skills;             // 0x007d662c
extern UI_ID g_idMenuSkills_Type;               // 0x007d658c

void UI_SetSkillsMenuContents(int iSkills, int iType) {
    Element* pMenu = UI_FindMenu(g_idMenuSkills);
    if (pMenu) {
        pMenu->SetProperty(g_idMenuSkills_Skills, iSkills, 8);
        pMenu->SetProperty(g_idMenuSkills_Type, iType, 1);
    }
}
