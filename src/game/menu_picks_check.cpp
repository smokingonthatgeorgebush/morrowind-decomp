// Character generation: checks that the picked skills/attributes in the pick list are
// valid before moving on; otherwise shows the matching message.
#include <game/ui.h>
#include <game/world_controller.h>

struct ChargenPicks {
    char m_pad00[0x50];
    int m_iBegin;                               // +0x50
    int m_iEnd;                                 // +0x54
    char m_pad58[4];
    struct Pair { int m_iFirst; int m_iSecond; } m_aPairs[5];   // +0x5C
};

extern ChargenPicks* g_pUnknown7D32D0;          // 0x007d32d0

int __cdecl UI_CountSkillSlots(int);   // 0x005ba7b0

bool UI_CheckChargenPicks() {
    if (g_pUnknown7D32D0->m_iBegin == g_pUnknown7D32D0->m_iEnd) {
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage25), 0, true);
        return false;
    }
    for (int i = 0; i < 5; ++i) {
        if (UI_CountSkillSlots(g_pUnknown7D32D0->m_aPairs[i].m_iSecond) > 1 || UI_CountSkillSlots(g_pUnknown7D32D0->m_aPairs[i].m_iFirst) > 1) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sNotifyMessage24), 0, true);
            return false;
        }
    }
    return true;
}
