// The quick key menu's "what to assign" answer. Function names are working names.
#include <stdio.h>
#include <game/string_buffer.h>
#include <game/ui.h>

extern UI_ID g_idMenuQuick;                         // 0x007d55cc
extern UI_ID g_idMenuQuick_selectedquickkey;        // 0x007d55fa
extern UI_ID g_idMenuQuick_quickobject;             // 0x007d55ec
extern void (*g_pfnSelectFilter)();                 // 0x007d3ca0

struct SelectPlayer {
    char m_pad000[0x560];
    void* m_pInventory;                             // +0x560
};
struct SelectGame {
    SelectPlayer* GetPlayer();                      // 0x0040ff20
    const char* GetSettingText(int iID);            // 0x0040f930
};
extern SelectGame* g_pSelectGame;                   // 0x007c67dc

void QuickItemFilter();                             // 0x00608a90: working name
void QuickItemPicked();                             // 0x00608af0: working name
void __cdecl TES3_UI_showInventorySelectMenu(void* pInventory, void (*pfnPicked)(), const char* pcTitle);   // 0x005d35b0
int UI_GetMessageBoxButton();                       // 0x005f2160
void TES3_UI_showMagicSelectMenu();                 // 0x005e7580
void UI_RequestCloseMessageBox();                   // 0x00595450

// NOT MATCHING YET (0x00607540): ours reserves 8 bytes of stack, the original 4
// (the menu spill and the property key share a slot). Tried an inline getter.
// Retried with named PropertyKey locals: still differs.
bool UI_QuickKeyChoice() {   // 0x00607540
    Element* pMenu = UI_FindMenu(g_idMenuQuick);
    if (!pMenu) {
        UI_RequestCloseMessageBox();
        return false;
    }
    pMenu->TimingUpdate();
    if (UI_GetMessageBoxButton() == 0) {
        g_pfnSelectFilter = QuickItemFilter;
        void* pInventory = g_pSelectGame->GetPlayer()->m_pInventory;
        TES3_UI_showInventorySelectMenu(pInventory, QuickItemPicked, g_pSelectGame->GetSettingText(0x35D));
    } else if (UI_GetMessageBoxButton() == 1) {
        TES3_UI_showMagicSelectMenu();
    } else if (UI_GetMessageBoxButton() == 2) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuQuick_selectedquickkey;
        Element* pSlot = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pSlot) {
            int iKey = pSlot->GetProperty(*(PropertyKey*)&g_idMenuQuick_quickobject, 1, 0, 0).m_iInteger;
            g_akQuickKeys[iKey].m_pItemData = 0;
            g_akQuickKeys[iKey].m_pObject = 0;
            g_akQuickKeys[iKey].m_pSpell = 0;
            g_akQuickKeys[iKey].m_iType = 0;
            char* pcText = g_kThreadSafeStringBuffer.Get();
            pSlot->ReleaseContents(0);
            sprintf(pcText, "%d", iKey);
            Element* pLabel = pSlot->CreateLabel(0xFFFF80B4, pcText, 0, 0);
            pLabel->SetProperty((Property)0xFFFF800B, 4, 1);
            pLabel->m_iBorderLeft = 0x14;
            pLabel->m_bFlagConsumeMouseEvents = false;
        }
    }
    pMenu->PerformLayout(1);
    return true;
}
