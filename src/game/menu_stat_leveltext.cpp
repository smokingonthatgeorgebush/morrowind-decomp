// Stat menu: writes a float value into the level text label.
#include <stdio.h>
#include <game/ui.h>
#include <game/string_buffer.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuStat_leveltext;            // 0x007d6ed0
extern char g_szFormatFloat775D84[];            // 0x00775d84

void UI_SetStatLevelText(float fValue) {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (pMenu) {
        Element* pLabel = pMenu->Get58(g_idMenuStat_leveltext);
        if (pLabel) {
            pMenu->TimingUpdate();
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            sprintf(pcBuffer, g_szFormatFloat775D84, fValue);
            pLabel->SetText(pcBuffer);
            pMenu->PerformLayout(1);
        }
    }
}
