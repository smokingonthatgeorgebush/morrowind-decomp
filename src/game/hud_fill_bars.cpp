// HUD health/magicka/fatigue bars.
#include <game/ui_id.h>

extern UI_ID g_idMenuStat_health_fillbar;
extern UI_ID g_idMenuStat_magic_fillbar;
extern UI_ID g_idMenuStat_fatigue_fillbar;

void FUN_006262d0(UI_ID id, int iCurrent, int iMax);   // set a fill bar

void UpdateHealthFillBar(int iCurrent, int iMax) { FUN_006262d0(g_idMenuStat_health_fillbar, iCurrent, iMax); }
void UpdateMagickaFillBar(int iCurrent, int iMax) { FUN_006262d0(g_idMenuStat_magic_fillbar, iCurrent, iMax); }
void UpdateFatigueFillBar(int iCurrent, int iMax) { FUN_006262d0(g_idMenuStat_fatigue_fillbar, iCurrent, iMax); }
