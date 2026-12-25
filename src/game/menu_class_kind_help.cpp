// The help tooltip picked by a clicked label's text. Function names are working names.
#include <string.h>
#include <game/ui.h>

struct HelpGame {
    const char* GetSettingText(int iID);            // 0x0040f930
};
extern HelpGame* g_pHelpGame;                       // 0x007c67dc

Element* __cdecl TES3_ui_createTooltipMenu(UI_ID id);   // 0x00595a40

bool __cdecl UI_ShowClassKindHelp(int iA, int iB, int iC, int iD, Element* pSource) {   // 0x0061c900
    Element* pHelp = TES3_ui_createTooltipMenu(UI_ID_HELP_MENU);
    if (!strcmp(pSource->GetText(), g_pHelpGame->GetSettingText(0x2AC))) {
        pHelp->CreateLabel(UI_PROPERTY_NULL, g_pHelpGame->GetSettingText(0x304), 0, 0);
    } else if (!strcmp(pSource->GetText(), g_pHelpGame->GetSettingText(0x2AD))) {
        pHelp->CreateLabel(UI_PROPERTY_NULL, g_pHelpGame->GetSettingText(0x302), 0, 0);
    } else if (!strcmp(pSource->GetText(), g_pHelpGame->GetSettingText(0x2AE))) {
        pHelp->CreateLabel(UI_PROPERTY_NULL, g_pHelpGame->GetSettingText(0x301), 0, 0);
    } else if (!strcmp(pSource->GetText(), g_pHelpGame->GetSettingText(0x2AF))) {
        pHelp->CreateLabel(UI_PROPERTY_NULL, g_pHelpGame->GetSettingText(0x303), 0, 0);
    }
    return true;
}
