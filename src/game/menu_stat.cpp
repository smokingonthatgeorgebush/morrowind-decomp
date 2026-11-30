// The stats menu (MenuStat).
#include <game/ui.h>

extern UI_ID g_idMenuStat;
extern UI_ID g_idMenuStat_skills_flag;

void UI_FlagSkillUpdated(int iSkill) {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (pMenu) pMenu->SetProperty(g_idMenuStat_skills_flag, iSkill, 1);
}
