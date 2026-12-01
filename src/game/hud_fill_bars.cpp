// HUD health/magicka/fatigue bars.
#include <game/ui.h>

extern UI_ID g_idMenuStat_health_fillbar;
extern UI_ID g_idMenuStat_magic_fillbar;
extern UI_ID g_idMenuStat_fatigue_fillbar;

void UpdateHealthFillBar(float fCurrent, float fMax) { UI_UpdateFillBar(g_idMenuStat_health_fillbar, fCurrent, fMax); }
void UpdateMagickaFillBar(float fCurrent, float fMax) { UI_UpdateFillBar(g_idMenuStat_magic_fillbar, fCurrent, fMax); }
void UpdateFatigueFillBar(float fCurrent, float fMax) { UI_UpdateFillBar(g_idMenuStat_fatigue_fillbar, fCurrent, fMax); }
