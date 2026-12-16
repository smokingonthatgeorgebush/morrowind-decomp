// Stat menu: writes the player's bounty into its label.
#include <stdio.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <game/mobile.h>
#include <game/string_buffer.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuStat_Bounty_layout;        // 0x007d6d52
extern char g_szFormatInt775D8C[];              // 0x00775d8c

void UI_UpdateStatBounty() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (pMenu) {
        pMenu->TimingUpdate();
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, g_szFormatInt775D8C, g_pWorldController->GetMobilePlayer()->GetBounty());
        Element* pLabel = pMenu->Get58(g_idMenuStat_Bounty_layout);
        pLabel->SetText(pcBuffer);
        pMenu->PerformLayout(1);
    }
}
