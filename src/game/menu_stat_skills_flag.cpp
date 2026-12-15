// The stat menu's skills flag.
#include <game/ui.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuStat_skills_flag;          // 0x007d6d40

int UI_GetStatSkillsFlag() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    int iFlag = 0;
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuStat_skills_flag;
        iFlag = pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
    }
    return iFlag;
}
